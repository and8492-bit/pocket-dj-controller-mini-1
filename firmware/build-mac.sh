#!/usr/bin/env bash
set -euo pipefail
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
work="$here/.build"
src="$work/rv003usb"
sha="5524a833c656a6007fca9f6c947fd49ddcc16eb6"
mode="${1:-pcb-v1.1}"
if [[ $# -gt 1 || "$mode" != pcb-v1.1 ]]; then
  echo "Usage: bash build-mac.sh [pcb-v1.1]" >&2
  echo "対象は PDC mini 1 PCB v1.2（v1.1系GPIO）です。" >&2
  exit 2
fi
gcc_path="${UIAP_GCC:-$work/toolchains/xpack-riscv-none-elf-gcc-14.2.0-3/bin/riscv-none-elf-gcc}"
if [[ ! -x "$gcc_path" ]]; then
  echo "コンパイラがありません: $gcc_path (UIAP_GCCで明示指定可能)" >&2
  exit 1
fi
mkdir -p "$work" "$here/build"
rm -f "$here/build/BUILD_INFO.json"
if [[ ! -d "$src/.git" ]]; then
  git clone --recurse-submodules https://github.com/cnlohr/rv003usb.git "$src"
fi
git -C "$src" checkout --detach "$sha"
git -C "$src" submodule update --init --recursive
cp "$here/pdc_mini_1_midi.c" "$src/testing/demo_midi/demo_midi.c"
for file in button_midi.c board_pins.h full_layout.h jog_decoder.h jog_touch.h midi_tx.h button_debounce.h crossfader.h fader_filter.h uiap_boot.h activity_pulse.h midi_activity_led.h usb_config.h; do
  cp "$here/$file" "$src/testing/demo_midi/$file"
done
"$gcc_path" --version | head -n 1
make -C "$src/testing/demo_midi" clean PREFIX="${gcc_path%-gcc}"
rm -f "$src/testing/demo_midi/"*.su
make -C "$src/testing/demo_midi" demo_midi.bin PREFIX="${gcc_path%-gcc}" \
  EXTRA_CFLAGS="-I../../lib -I../../rv003usb -fstack-usage"
mkdir -p "$here/build"
for ext in bin elf lst map; do
  cp "$src/testing/demo_midi/demo_midi.$ext" "$here/build/pdc-mini-1-v1.1.$ext"
done
python3 "$here/report_build.py" "$gcc_path"
echo "ビルド完了: $here/build/pdc-mini-1-v1.1.bin"
