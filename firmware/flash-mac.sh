#!/usr/bin/env bash
set -euo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
binary="${1:-$here/prebuilt/pdc-mini-1-v1.1.bin}"
flasher="${UIAP_MINICHLINK:-$HOME/Library/Arduino15/packages/UIAP/tools/minichlink-2982dfd/1.0.0/minichlink}"

if [[ ! -f "$binary" ]]; then
  echo "書き込み用バイナリがありません: $binary" >&2
  exit 1
fi
# Require the checked PCB build record, so a failed/stale build is not flashed.
python3 - "$binary" <<'CHECK_BINARY'
from pathlib import Path
import hashlib,json,sys
p=Path(sys.argv[1]);record=p.parent/'BUILD_INFO.json'
if not record.is_file():
    sys.exit("PCB用BUILD_INFO.jsonがありません。バイナリと同じフォルダにビルド記録を用意してください。")
v=json.loads(record.read_text())
if v.get('target')!='PDC mini 1 / PCB v1.2 (v1.1 GPIO)' or hashlib.sha256(p.read_bytes()).hexdigest()!=v.get('artifact_sha256',{}).get(p.name):
    sys.exit("バイナリがPCB用ビルド記録と一致しません。書き込みを中止します。")
CHECK_BINARY
if [[ ! -x "$flasher" ]]; then
  echo "Mac用 minichlink が見つからないか実行できません: $flasher" >&2
  exit 1
fi

echo "対象は PDC mini 1 PCB v1.2（v1.1系GPIO）です。"
echo "シームレス対応版が書き込み済みなら、USB接続のまま基板のRESETを押して離してください。"
echo "初回・非対応版ではUSBを抜き、RESETを押しながらUSB接続し、すぐに離してください。"
echo "Macで32V003（書き込み待機）として認識されたら Enter を押してください。"
read -r
"$flasher" -c 0x1209b803 -w "$binary" flash -b
