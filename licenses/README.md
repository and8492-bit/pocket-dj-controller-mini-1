# 第三者素材の出典とライセンス

PDC mini 1の設計・文書はCC BY-SA 4.0、自作のコードとマッピングはMITで提供します。[適用範囲 / Project licensing](../LICENSE.md)

## 同梱している第三者素材

| 素材・著作者 | PDC mini 1での利用と条件 |
|---|---|
| UIAPduino Pro Micro CH32V003 V1.4、Yuuki Umeta / UIAP-Devices | メイン基板のKiCadデータにU1のシンボルとフットプリントを使用。パッドの形状を保ち、基板上の向き・配置とシルクをPDCに合わせて調整しました。ケースの機構参照では外形・USB周辺・パッド位置を抽出し、ケース座標へ変換・簡略化しました。著作者表示とCC BY-SA 4.0を継承します。[公式ライブラリの参照版](https://github.com/YuukiUmeta-UIAP/UIAP-Devices/tree/f319ddf6bf458363efc5a5a0706315b88ca13a37/lib) · [ライセンス全文](UIAP-CC-BY-SA-4.0.txt) |
| KiCad Libraries、KiCad Library Team / contributors | 抵抗R1の2512手はんだ用パッドとM3取付穴をもとに、プロジェクト用の名称・表示・層を調整。元ライブラリの条件はCC BY-SA 4.0と電子設計・生成ファイル向けの追加許諾。[KiCad公式のライセンスと追加許諾](https://www.kicad.org/libraries/license/) · [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) |
| rv003usb、CNLohr | ファームウェアのUSB実装。ビルドが依存ソースを取得し、配布バイナリにコードを含む。[使用コミット](https://github.com/cnlohr/rv003usb/tree/5524a833c656a6007fca9f6c947fd49ddcc16eb6) · [MIT全文・著作権表示](rv003usb-MIT.txt) |
| TinyUSB、Ha Thach | rv003usb内のUSB型・定数ヘッダーを使用。[参照したヘッダー](https://github.com/cnlohr/rv003usb/tree/5524a833c656a6007fca9f6c947fd49ddcc16eb6/lib) · [MIT全文・著作権表示](TinyUSB-MIT.txt) |
| ch32fun、CNLohrほか | CH32V003の初期化・開発ライブラリ。rv003usbが指定する版を使用。[使用コミット](https://github.com/cnlohr/ch32fun/tree/1e4887e11d4bfa739ed5604524b69f5be9f9275b) · [MIT全文・著作権表示](ch32fun-MIT.txt) |

回路・基板・筐体の編集元はそれぞれKiCad・OpenSCAD形式です。Coslandのスイッチ寸法は同社の図面を参照しました。部品資料は販売元・製造元の掲載ページから参照できます。[Cosland DTS-6寸法図](https://akizukidenshi.com/goodsaffix/ts-0606_20200714.pdf) · [部品表](../docs/parts.md)

ファームウェアのRESET操作は、UIAPduinoのシームレススイッチの手順を参照し、ch32fun上で同じ切り替えを行うように実装しています。書き込み時はモジュールに搭載済みのブートローダを使います。[UIAPduino V1.4公式資料](https://www.uiap.jp/uiapduino/pro-micro/ch32v003/v1dot4)
