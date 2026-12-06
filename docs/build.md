# 自分で作る

PDC mini 1を1台作るには、メイン基板と操作面のパネルを各1枚発注し、底ケース1個と延長ボタン6個を印刷します。ファームウェアを書き込む前に、マイコン上のRESETボタンを押せるようにしておきます。

## 1. 部品を揃える

[1台分の部品表](parts.md)で型番と数量を確認します。作業には、はんだごて、テスター、M3ねじ用ドライバー、ジョグノブ用の1.5 mm六角レンチ、データ通信対応USBケーブルを使います。

## 2. 基板とパネルを発注する

| 別々にアップロードするZIP | 仕様と発注プレビューの確認点 |
|---|---|
| [メイン基板 ROUTING-2](../hardware/fabrication/pdc-mini-v1.2-routing-2-jlcpcb-20261104.zip) | 100×70 mm、FR-4、1.6 mm厚、2層、外層1 oz、白レジスト。部品番号は実装図で確認。PTHとNPTHのドリルが別々に入る |
| [トップパネル PANEL-4](../hardware/fabrication/pdc-mini-v1.2-panel-4-jlcpcb-20261104.zip) | 100×70 mm、FR-4、1.6 mm厚、白レジスト、表に黒シルク。両面の銅箔は空。四隅のねじ穴とは別に、操作用の丸穴9個とフェーダースリット1個が貫通することを確認 |

JLCPCBではそれぞれ単板・部品実装なしで見積もります。特にパネルは、空の銅箔層と10か所の内部切り抜きをCAM担当者に伝えてください。発注プレビューでは、図と見比べて文字の向きと穴の位置を確認します。太いフェーダー目盛りはスリット中央です。

<a href="images/panel-layout.png"><img src="images/panel-layout.png" width="540" alt="パネル表面の加工確認図。四隅のねじ穴、操作用の丸穴9個、下中央のフェーダースリットが見える。"></a>

設計を編集する場合はKiCad 10で各プロジェクトを開きます。両方に専用のフットプリントを同梱しています。[メインと回路図](../hardware/main/pocket-dj-mini-v1.2.kicad_pro) · [パネル](../hardware/panel/pocket-dj-mini-v1.2-top-panel.kicad_pro)

## 3. ケースとボタンを印刷する

ケースをスライスしたときの参考設定はBambu Lab A1 mini、0.4 mmノズル、PLA Matte、積層0.08 mmです。

- **底ケースを1個**、mm・100%で外底面を下にして印刷します。USB開口の天井を支える箇所をスライサーで確認し、造形後にサポートを除きます。[底ケースSTL](../case/stl/base.stl)
- **ボタンは合計6個**。まず1個を受け穴が下の姿勢で試し、パネルを留めても押して戻るか確かめます。6個配置済みのSTLはそれだけで1台分です。[1個のSTL](../case/stl/extension-button.stl) · [6個のSTL](../case/stl/extension-buttons-six.stl)
- 寸法調整にはOpenSCADを使います。ケースのプリセット「印刷用 裸ケース」と、ボタン専用モデルの `single`・`six` が印刷用の形状です。[ケースの編集元](../case/pocket_dj_v1_2_case_r02.scad) · [ボタンの編集元](../case/button_models.scad) · [ボタンの寸法](../case/extension_buttons.scad)

<a href="images/case.png"><img src="images/case.png" width="350" alt="底面を下にしたケース単体。内側の四隅に基板の支持部がある。"></a>
<a href="images/buttons.png"><img src="images/buttons.png" width="350" alt="受け穴を下にして、押す面を上に向けた延長ボタン6個の印刷配置。"></a>

## 4. はんだ付けして組み立てる

### 仮挿し

USBが右になる向きで基板を置きます。R1は裏面、U1と操作部品は表面です。U1は基板に面実装します。上段のジョグは左からENC1・ENC3、中央のBROWSEはENC2（秋月105770）です。固定爪が基板に収まり、軸を回して押せることをパネルと仮組みして確認します。LOADは左からSW1・SW2、左のCUE／PLAYがSW3／SW4、右がSW5／SW6です。[回路図](../hardware/main/pocket-dj-mini-v1.2.kicad_sch)

各図は、その面を正面から見た向きです。画像を開くと、穴とパッドの配置を拡大できます。

<a href="images/pcb-front.png"><img src="images/pcb-front.png" width="350" alt="メイン基板の表面図。右側にUSBを向けたマイコンの実装位置がある。"></a>
<a href="images/pcb-back.png"><img src="images/pcb-back.png" width="350" alt="メイン基板の裏面図。裏側から見たパッドと配線の配置。"></a>

### 実装と導通確認

U1はJP1を5 V、JP2・JP3を開放、CUT3を接続した状態で使います。裏面のR1を取り付け、各部品を基板に着座させてはんだ付けします。RV1は無通電で抵抗値を測り、摺動端子がパッド2（FADER）、抵抗両端がパッド1・3に対応することを確認します。USB給電前に5 VとGNDの短絡、U1の隣接端子のはんだブリッジを確認します。[マイコンのピンとジャンパー](https://www.uiap.jp/uiapduino/pro-micro/ch32v003/v1dot4)

### ケースへ挿入

ノブ・ボタン・パネル・スペーサーを外した状態で、基板左端を約8°上げてケース内へ入れます。USB端子を右壁の開口へ寄せながら左端を下ろし、四隅の支持面に載せます。底からM3×6 mmねじ4本を通し、基板の上で8 mmスペーサーを締めます。

<a href="images/inside.png"><img src="images/inside.png" width="350" alt="ケース内部の組立図。実装済み基板が四隅に載り、USB端子が右側の開口に向く。"></a>
<a href="images/fastener-section.png"><img src="images/fastener-section.png" width="350" alt="四隅の固定部の断面。基板とパネルの間に8 mmスペーサーが入り、上下からM3×6 mmねじで留める。"></a>

### 書き込みとパネル固定

初回はこの時点で[ファームウェアの書き込み](#5-ファームウェアを書き込む)を済ませるとRESETボタンに手が届きます。USBを抜き、延長ボタンをパネルの裏から通し、フランジを裏側にして各受け穴をスイッチ軸に載せます。

<a href="images/button-section.png"><img src="images/button-section.png" width="540" alt="延長ボタンの断面。パネルの下にフランジがあり、ボタンの受け穴がスイッチ軸にかぶさる。"></a>

上からM3×6 mmねじ4本で固定し、全ボタンの復帰を確認します。左右のジョグノブとクロスフェーダーノブを取り付け、フェーダーがパネルに擦れず両端まで動くことを確認します。

<a href="images/assembly.png"><img src="images/assembly.png" width="480" alt="組み上げたPDC mini 1の設計図。パネルに左右のジョグ、延長ボタン、クロスフェーダーが並ぶ。"></a>

## 5. ファームウェアを書き込む

Macでは、UIAPの書き込みツールを用意して同梱バイナリを書き込めます。基板v1.2はv1.1系とGPIOが共通で、バイナリ名の `v1.1` はファームウェア系統を表します。[書き込み・再ビルドの手順](../firmware/README.md)

## 6. 動作を確かめる

[djayで使う](djay.md)に従ってマッピングv3を選びます。左右のデッキへ曲をロードし、PLAY・CUE、BROWSE回転／押し込み、クロスフェーダーの両端を確認します。片側だけを再生し、停止側のジョグで頭出し、再生側で拍合わせができるか試します。再生位置を曲の終盤へ進め、青LEDが点滅して停止時に点灯へ戻れば完了です。
