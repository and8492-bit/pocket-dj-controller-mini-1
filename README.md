# PDC mini 1

**Open Source Pocket DJ Controller**

<img src="docs/images/pdc-mini-1.jpg" width="500" alt="PDC mini 1の実機写真。白いパネルに左右のジョグ、オレンジのCUEボタン、緑のPLAYボタン、クロスフェーダーが並ぶ。">

手のひらサイズのUSB MIDIコントローラー。MacやiPhoneのdjayで、選曲、頭出し、拍合わせ、2デッキのミックスを操作できます。

**[djayで使う](docs/djay.md)** · **[マッピングv3をダウンロード](mappings/PDC%20mini%201%20-%20Jog%20Playback%20v3.djayMidiMapping?raw=true)**  
**[自分で作る](docs/build.md)** · **[1台分の部品表](docs/parts.md)**

**動作確認済み**　Mac・iPhone 17 Proのdjayで、マッピングv3による全操作と曲終わりLEDの点滅を製作者が確認しました。音声はMac・iPhoneで選んだ出力先から再生します。

## プロジェクト概要

UIAPduino Pro Micro CH32V003 V1.4を使ったDJコントローラーの自作プロジェクトです。左右のジョグ、選曲用エンコーダー、クロスフェーダーを備え、部品表と製作ガイドを使って自作・改造できます。

- **オープンソースソフトウェア**　USB MIDIファームウェアのソースコードと自作のdjayマッピングをMITで公開しています。[ファームウェアとビルド手順](firmware/README.md)
- **オープンソースハードウェア**　基板とパネルのKiCadデータ、ケースのOpenSCADデータ、製造用のGerberとSTLをCC BY-SA 4.0で公開しています。[設計データと製作ガイド](docs/build.md)

## English

PDC mini 1 is a pocket-sized, two-deck USB MIDI controller for djay. Browse and load tracks, cue with the jogs, nudge a playing deck, and crossfade. The blue LED flashes near the end of a playing track. The maker tested all controls and the LED on Mac and iPhone 17 Pro. The guides are in Japanese.

The project uses a UIAPduino Pro Micro CH32V003. Its firmware and custom djay mapping are available under MIT, and its editable hardware designs and manufacturing files under CC BY-SA 4.0.

- **Play** — [Get the djay mapping](mappings/PDC%20mini%201%20-%20Jog%20Playback%20v3.djayMidiMapping?raw=true) · [Quick start and control layout](docs/djay.md)
- **Build** — [Parts and assembly](docs/build.md) · [Main PCB and panel Gerbers](hardware/fabrication/) · [Printable STLs](case/stl/) · [Firmware](firmware/README.md)

[採用版と検証結果](docs/verification.md) · [ライセンス / License](LICENSE.md)
