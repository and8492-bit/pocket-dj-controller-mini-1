# 採用版と検証結果

| 対象 | 公開候補に収録した版 | 確認した内容 |
|---|---|---|
| [メイン基板](../hardware/main/)・[トップパネル](../hardware/panel/) | v1.2 ROUTING-2 / PANEL-4 | KiCad 10.0.6でメインのERC・DRC・未配線・回路図との差分、パネルDRCはいずれも0件。両方のCADから再出力したGerber・ドリル計14ファイルを発注済みZIPと照合し、出力日時を除く全行が一致。パネル中央目盛りは発注位置を採用 |
| [ケースとボタン](../case/stl/) | CASE-2 / USB-2 / BUTTON-2 | OpenSCAD 2026.10.13のManifoldで裸ケース、ボタン1個、6個配置を再出力。元の書き出しと同じ頂点・面の整理を行った後、3つのSTLすべてが配布ファイルとバイト単位で一致 |
| [ファームウェア](../firmware/) | 2026-11-21、ソース `bc2fa7b`、v1.1系GPIO | xPack GCC 14.2.0-3で再ビルド。5,272バイトのバイナリが実機読み戻しと一致。ホストテスト7件が通過し、15信号のピン割り当てをv1.2のU1パッドと照合 |
| [djayマッピング](../mappings/) | Jog Playback v3 | 配布ファイルと使用中のマッピングのSHA-256が一致。製作者が現行実機をMac・iPhone 17 Proのdjayに接続し、左右の各操作、クロスフェーダー、曲終わりLEDまで確認 |

ファームウェアのCソースとv3マッピングは上記の版を収録。公開用に、テストが読む基板・ピン表の場所、配布バイナリの書き込み先指定、スクリプトの機種表示をv1.2の構成に合わせています。

部品表で採用したBROWSE用の秋月105770は、メーカー図面で現行基板との端子配置を照合しました。105770を使う場合の仮組み項目は部品表を参照してください。[1台分の部品表](parts.md)

## 受け取ったファイルの照合

配布のマッピング、BIN、基板ZIP、印刷用STLをまとめて照合するには、Macのターミナルで展開したリポジトリのルートから次を実行します。[配布ファイルのSHA-256一覧](../SHA256SUMS)

```sh
shasum -a 256 -c SHA256SUMS
```

ファームウェアBINのSHA-256は `8af1d913ba15bdc11f034c4072bac2489276e4be73f77e5ee68b74985c9b26b0`、マッピングv3は `99b407e3996b4fd180915d10f24c080c7d734151ce3d93eb876f04f0d1445367` です。

## 設計を変更して再出力する場合

- **KiCad**　発注ZIPに合わせる設定は、メインがF.Cu、B.Cu、F.Mask、B.Mask、Edge.Cuts。パネルはこれにF.Silkscreenを追加します。両方ともGerber X2とネットリスト属性をオフ、シルクからマスク開口を除外。ドリルはExcellon・絶対原点・mm・小数形式、PTHとNPTHを分けます。パネルのドリルはNPTHだけです。
- **OpenSCAD**　ManifoldでバイナリSTLを書き出します。ケースモデルは `part="base"`、ボタン専用モデルは `part="single"` または `part="six"` を選びます。配布版と同じ頂点丸め・面整理を施す場合は、`case` ディレクトリで次の例のように新しく書き出したファイルを指定します。処理は指定したSTLを上書きします。[面整理スクリプト](../case/clean_stl.py)

```sh
python3 -c 'from clean_stl import clean; from pathlib import Path; import sys; clean(Path(sys.argv[1]))' exported-base.stl
```
