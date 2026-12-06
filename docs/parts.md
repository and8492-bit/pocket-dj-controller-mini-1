# 1台分の部品表

メイン基板のリビジョンは **v1.2 / ROUTING-2**。位置は基板を部品面から見て、USB端子が右を向く状態を基準にします。[組立手順](build.md)

| 基板番号・用途 | 型番・仕様 | 個数 | 購入先 |
|---|---|---:|---|
| U1 マイコン | UIAPduino Pro Micro **CH32V003 V1.4** | 1 | [秋葉原・ロボスタディオン](https://robostadion.com/jihankichan/) · [共立電子](https://eleshop.jp/shop/g/gQ4H312/) |
| ENC1・ENC3 左右ジョグ | Alps Alpine EC12E24104A6、クリックなし | 2 | [秋月 129599](https://akizukidenshi.com/catalog/g/g129599/) |
| ジョグノブ | サトーパーツ K-230-LU、φ32 mm、φ6 mm軸用 | 2 | [千石 EEHD-56LU](https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-56LU) |
| ENC2 BROWSE | Top-Up EC12PLBGSDVF-D-25K-24-24C-31/0、24クリック・24パルス、押し込み・青／緑LED付き。軸を直接回して操作 | 1セット | [秋月 105770](https://akizukidenshi.com/catalog/g/g105770/) |
| R1 青LED用抵抗 | RPS2512F499R、499 Ω、2512、±1%、2 W | 1 | [秋月 109460](https://akizukidenshi.com/catalog/g/g109460/) |
| SW1・SW2 LOAD | Cosland DTS-63-N-V-BLK、黒 | 2 | [秋月 103647](https://akizukidenshi.com/catalog/g/g103647/) |
| SW3・SW5 CUE | Cosland DTS-63-N-V-ORG、オレンジ | 2 | [秋月 103652](https://akizukidenshi.com/catalog/g/g103652/) |
| SW4・SW6 PLAY | Cosland DTS-63-N-V-GRN、緑 | 2 | [秋月 103651](https://akizukidenshi.com/catalog/g/g103651/) |
| RV1 フェーダー | Alps Alpine RS30111-OC10-CO-PO-B203、30 mm、B20 kΩ | 1 | [千石 5AGI-76JR](https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=5AGI-76JR) |

| 機構部品 | 1台分 | 入手・製作方法 |
|---|---:|---|
| メイン基板・トップパネル | 各1枚 | [個別発注用のGerber・ドリルZIP](../hardware/fabrication/) |
| 底ケース・延長ボタン | 1個・6個 | [印刷用STL](../case/stl/) |
| クロスフェーダーノブ | 1個 | 製作者の実機で使用している市販品。[Amazon.co.jp B0G58PX3N7](https://www.amazon.co.jp/dp/B0G58PX3N7?th=1) |
| パネル支持 | 4個 | 廣杉計器 ASB-308E、M3両メネジ、長さ8 mm。[千石 EEHD-0RYU](https://www.sengoku.co.jp/mod/sgk_cart/detail.php?code=EEHD-0RYU) |
| ケース底・パネル用ねじ | 各4本、計8本 | M3×6 mmなべ小ねじ。ワッシャーなし。[秋月 110245](https://akizukidenshi.com/catalog/g/g110245/) |
| マイコン固定 H5 | 1か所 | φ1.7 mm穴。M1.6ねじ・ナット・絶縁支持材を使う場合は、はんだ端子の位置とケース底の空間に合わせて長さを選ぶ |
| USBデータケーブル | 1本 | 本体側はUSB-C。使用端末に合うデータ通信対応品 |

**BROWSEの取り付け。** 105770は、メーカー図面上で回転・押し込み・青LEDの端子が現行基板と一致します。1番がLEDとスイッチの共通端子、2番が青LED、3番が緑LED、4番が押し込みです。PDCでは青LEDを使い、3番は未接続です。回路図の `RED_A_(unused)` は旧採用品の表記です。固定爪はメーカー推奨の角穴に対して現行基板が丸穴なので、はんだ付け前に固定爪の着座、端子の突き出し、軸を押したときのパネルとの隙間を確認してください。[Top-Upの105770寸法図](https://akizukidenshi.com/goodsaffix/EC12PLBGSDVF-D-25K-24-24C-31%EF%BC%8F07-6H.pdf)
