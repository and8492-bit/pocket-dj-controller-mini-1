"""Host-only regression checks. No USB device access or firmware flashing."""
from pathlib import Path
import argparse, csv, hashlib, io, json, os, re, subprocess, tempfile
here = Path(__file__).resolve().parent
parser = argparse.ArgumentParser()
parser.add_argument("--hardware-root", type=Path, default=here.parent / "hardware/main")
args = parser.parse_args()

def run(command):
    p = subprocess.run(command, text=True, capture_output=True)
    if p.returncode:
        raise RuntimeError(" ".join(map(str, command)) + "\n" + p.stdout + p.stderr)
    return p.stdout

def parse_sexpr(text):
    stack = [[]]
    for token in re.findall(r'"(?:\\.|[^"\\])*"|[()]|[^\s()]+', text):
        if token == "(":
            new = []; stack[-1].append(new); stack.append(new)
        elif token == ")":
            stack.pop()
        else:
            stack[-1].append(token[1:-1] if token.startswith('"') else token)
    assert len(stack) == 1
    return stack[0][0]

def children(node, key):
    return [x for x in node if isinstance(x, list) and x and x[0] == key]

def check_pins(binary):
    pins = list(csv.DictReader(io.StringIO(run([str(binary), "--pins"]))))
    expected = {x["net"]: x for x in csv.DictReader((args.hardware_root / "pin-map.csv").open())}
    assert {x["net"] for x in pins} == set(expected)
    assert len({x["MCU"] for x in pins}) == len(pins) == 15
    pcb = args.hardware_root / "pocket-dj-mini-v1.2.kicad_pcb"
    tree = parse_sexpr(pcb.read_text())
    module = [fp for fp in children(tree, "footprint")
              if any(p[1:3] == ["Reference", "U1"] for p in children(fp, "property"))]
    assert len(module) == 1
    nets = {int(pad[1]): children(pad, "net")[0][-1].lstrip("/")
            for pad in children(module[0], "pad") if children(pad, "net")}
    for x in pins:
        gold = expected[x["net"]]
        assert x["MCU"] == gold["MCU"], (x, gold)
        assert x["routing_U1_pad"] == gold["routing_U1_pad"], (x, gold)
        assert nets[int(x["routing_U1_pad"])] == x["net"], x
    assert all(x["MCU"] not in ["PD3", "PD4", "PD7"] for x in pins)
    return {"status": "PASS", "GPIO_count": 15, "PCB_sha256": hashlib.sha256(pcb.read_bytes()).hexdigest(),
            "comparison": "compiled firmware pin table vs independent PCB routing CSV and actual U1 pad nets"}

results = {"status": "RUNNING", "hardware_accessed": False, "flashed": False, "tests": []}
out = here / "build/TEST_RESULTS.json"
out.parent.mkdir(exist_ok=True)
try:
    with tempfile.TemporaryDirectory(prefix="pdc-v11-tests-") as tmp:
        pcb_binary = None
        for name in ["test_debounce", "test_fader", "test_jog_decoder", "test_activity_pulse",
                     "test_midi_tx", "test_pcb_firmware", "test_usb_descriptors"]:
            target = Path(tmp) / name
            cmd = [os.environ.get("CC", "cc"), "-std=c11", "-Wall", "-Wextra", "-Werror",
                   "-fsanitize=address,undefined", "-I", str(here / "tests/stubs"),
                   "-I", str(here / ".build/rv003usb/lib"), str(here / (name + ".c")), "-o", str(target)]
            run(cmd)
            stdout = run([str(target)])
            print(stdout, end="")
            results["tests"].append({"name": name, "status": "PASS", "output": stdout.strip()})
            if name == "test_pcb_firmware":
                pcb_binary = target
        results["PCB_pin_comparison"] = check_pins(pcb_binary)
    for script in ["build-mac.sh", "flash-mac.sh"]:
        run(["bash", "-n", str(here / script)])
    invalid = subprocess.run(["bash", str(here / "build-mac.sh"), "jog-boost"], capture_output=True, text=True)
    assert invalid.returncode == 2 and "PCB" in invalid.stderr
    results["legacy_build_rejected"] = True
    results["status"] = "PASS"
    print("PASS: firmware GPIO equals PCB nets/CSV; shell syntax; legacy build mode rejected")
except Exception as error:
    results["status"] = "FAIL"; results["error"] = str(error)
    raise
finally:
    out.write_text(json.dumps(results, ensure_ascii=False, indent=2) + "\n")
