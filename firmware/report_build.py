"""Record the exact build inputs and memory bounds; never flash hardware."""
from pathlib import Path
import datetime, hashlib, json, re, subprocess, sys
here = Path(__file__).resolve().parent
compiler = Path(sys.argv[1]).resolve()
prefix = str(compiler)[:-4]
out = here / "build"
dep = here / ".build/rv003usb"
def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
def run(*args):
    return subprocess.check_output(args, text=True, stderr=subprocess.PIPE).strip()
sections = {}
for line in run(prefix + "-size", "-A", str(out / "pdc-mini-1-v1.1.elf")).splitlines():
    fields = line.split()
    if len(fields) == 3 and fields[0].startswith("."):
        sections[fields[0]] = int(fields[1])
ram = sections.get(".data", 0) + sections.get(".bss", 0)
flash = (out / "pdc-mini-1-v1.1.bin").stat().st_size
assert flash <= 16384 and ram + 256 <= 2048, (flash, ram)
stack_files = sorted((dep / "testing/demo_midi").glob("*.su"))
stack_rows = []
for path in stack_files:
    for line in path.read_text().splitlines():
        fields = line.split("\t")
        if len(fields) >= 3:
            stack_rows.append({"function": fields[0].split(":")[-1],
                               "bytes": int(fields[1]), "kind": fields[2]})
assert stack_rows, "Compiler stack usage report missing"
linked_symbols = {line.split()[-1] for line in run(prefix + "-nm", "--defined-only", str(out / "pdc-mini-1-v1.1.elf")).splitlines() if line.split()}
# GCC's LTO report also lists functions discarded by --gc-sections.
stack_rows = [x for x in stack_rows if any(name == x["function"] or name.startswith(x["function"] + ".") for name in linked_symbols)]
assert stack_rows
# Pinned USB assembly: IRQ saves 80 bytes; usb_send_data saves another 16.
# Sum all linked static C frames (conservative for this non-recursive build).
stack_bound = sum(x["bytes"] for x in stack_rows) + 80 + 16
assert stack_bound + 256 <= 2048 - ram, (stack_bound, ram)
blob = (out / "pdc-mini-1-v1.1.bin").read_bytes()
symbols = {}
for line in run(prefix + "-nm", "-S", "--defined-only", str(out / "pdc-mini-1-v1.1.elf")).splitlines():
    fields = line.split()
    if len(fields) == 4:
        symbols[fields[3]] = (int(fields[0], 16), int(fields[1], 16))
for symbol, text in [("string1", "and8492-bit"), ("string2", "PDC mini 1"), ("string3", "000")]:
    encoded = text.encode("utf-16le")
    expected = bytes([2 + len(encoded), 3]) + encoded
    addr, size = symbols[symbol]
    assert blob[addr:addr+len(expected)] == expected and size == len(expected) + 2, symbol
    assert blob[addr+len(expected):addr+size] == b"\0\0", symbol # C terminator is not transferred.
assert all(x["kind"] == "static" for x in stack_rows), stack_rows
try:
    commit = run("git", "-C", str(here), "rev-parse", "HEAD")
    dirty = bool(run("git", "-C", str(here), "status", "--porcelain", "--", "."))
except subprocess.CalledProcessError:
    commit, dirty = None, True
inputs = {}
for p in here.rglob("*"):
    rel = p.relative_to(here)
    if p.is_file() and not any(x in rel.parts for x in [".build", "build", "baseline", "__pycache__"]) and p.suffix in [".c", ".h", ".sh", ".py"]:
        inputs[str(rel)] = sha(p)
info = {"version": "1.1", "target": "PDC mini 1 / PCB v1.2 (v1.1 GPIO)",
        "build_time_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "source_commit": commit, "source_has_uncommitted_changes": dirty,
        "compiler": run(str(compiler), "--version").splitlines()[0],
        "rv003usb_commit": run("git", "-C", str(dep), "rev-parse", "HEAD"),
        "ch32fun_commit": run("git", "-C", str(dep / "ch32fun"), "rev-parse", "HEAD"),
        "source_sha256": dict(sorted(inputs.items())),
        "artifact_sha256": {p.name: sha(p) for p in sorted(out.glob("pdc-mini-1-v1.1.*"))},
        "flash_bytes": flash, "flash_limit_bytes": 16384, "static_RAM_bytes": ram,
        "RAM_limit_bytes": 2048, "RAM_available_for_stack_bytes": 2048 - ram,
        "compiler_stack_frames": stack_rows,
        "USB_assembly_stack_bytes": 96, "conservative_static_stack_bound_bytes": stack_bound,
        "stack_margin_beyond_bound_bytes": 2048 - ram - stack_bound,
        "binary_USB_strings_verified": True,
        "stack_note": "Sum of all linked static C frames + pinned assembly IRQ 80B + sender 16B; no recursion or heap allocation. Runtime watermark/nested-fault stack not measured.",
        "hardware_validation": "pending", "flashed": False}
(out / "BUILD_INFO.json").write_text(json.dumps(info, ensure_ascii=False, indent=2) + "\n")
print(f"FLASH {flash}/16384 B, static RAM {ram}/2048 B, stack/headroom {2048-ram} B")
print("SHA-256: " + info["artifact_sha256"]["pdc-mini-1-v1.1.bin"])
