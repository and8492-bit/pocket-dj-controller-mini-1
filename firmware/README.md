# PDC mini 1の書き込みと再ビルド

対象はv1.2基板のUIAPduino Pro Micro CH32V003 V1.4です。配布バイナリは2026年11月21日版で、実機からの読み戻しとSHA-256が一致しています。完成済みの本体でDJを始める場合は[マッピングの導入](../docs/djay.md)へ進んでください。

## 配布バイナリを書き込む（Mac）

1. リポジトリ一式を展開します。UIAPのボードマネージャーの手順に従ってMacにminichlinkを用意します。パネルを載せる前にU1のRESETボタンの位置を確認してください。[UIAPduino V1.4公式手順](https://www.uiap.jp/uiapduino/pro-micro/ch32v003/v1dot4)
2. ターミナルで展開したリポジトリのルートに移動し、次を実行します。スクリプトは配布バイナリと隣の検証記録を照合した後、Enter入力を待ちます。

   ```sh
   bash firmware/flash-mac.sh
   ```

3. 初回はUSBを抜き、RESETを押したままUSBを接続してすぐに離します。対応ファームウェアを書き込み済みなら、接続したままRESETを押して離す方法も使えます。Macが書き込み待機の `32V003` を認識したらEnterを押します。
4. 書き込みが終わって再起動したら、Macの「Audio MIDI設定」またはdjayで `PDC mini 1` が見えることを確認します。[配布バイナリ](prebuilt/pdc-mini-1-v1.1.bin) · [照合記録](prebuilt/BUILD_INFO.json)

minichlinkを別の場所にインストールした場合は、実行ファイルのパスを環境変数 `UIAP_MINICHLINK` に指定します。スクリプトの既定はArduinoのUIAPパッケージに含まれるMac版です。

## ソースを変更する場合

macOS用のGit・make・Cコンパイラ（Xcode Command Line Tools）、Python 3、xPack GNU RISC-V Embedded GCC 14.2.0-3を用意します。xPackを展開し、`bin/riscv-none-elf-gcc` までの実際のパスを次の1行目に指定してください。初回はGitを使ってrv003usbとch32funを取得します。[xPackの対応版](https://github.com/xpack-dev-tools/riscv-none-elf-gcc-xpack/releases/tag/v14.2.0-3)

```sh
export UIAP_GCC="/path/to/xpack-riscv-none-elf-gcc-14.2.0-3/bin/riscv-none-elf-gcc"
bash firmware/build-mac.sh
python3 firmware/check.py
```

生成先は `firmware/build/`。ホストテストは7件の操作・通信テストと、v1.2基板のU1パッド・15信号のGPIO照合を実行します。自分でビルドした版を書き込むときだけ、次のように生成物を指定します。

```sh
bash firmware/flash-mac.sh firmware/build/pdc-mini-1-v1.1.bin
```

[ファームウェアの入口](pdc_mini_1_midi.c) · [ピン定義](board_pins.h) · [基板との対応表](../hardware/main/pin-map.csv)

[自作コードのMITライセンス](../licenses/PDC-MIT.txt) · [配布バイナリに含まれる依存コードの出典](../licenses/README.md)
