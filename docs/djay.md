# djayで使う

**用意するもの**　ファームウェア書き込み済みのPDC mini 1、USBデータケーブル、MacまたはiPhone 17 Pro、djayの有効なPRO契約。スピーカーやヘッドホンは再生する端末側で選びます。PDCはUSBで操作信号を送受信します。[djayのMIDIマッピング利用条件](https://help.algoriddim.com/topic/hardware/how-to-map-a-controller)

## 最初の接続

1. PDCをUSBで端末につなぎ、djayを開きます。**[マッピングv3をダウンロード](../mappings/PDC%20mini%201%20-%20Jog%20Playback%20v3.djayMidiMapping?raw=true)** してください。リポジトリ一式を展開した場合は `mappings` フォルダに同じファイルがあります。
2. 下の表に沿って、使う端末にマッピングを取り込みます。ファイルの中身がブラウザに表示されたら、ダウンロードリンクを右クリックまたは長押ししてリンク先のファイルを保存します。

   | 端末 | マッピングの取り込みと選択 |
   |---|---|
   | Mac | Finderでファイルをダブルクリックします。djayの「MIDI」から `PDC mini 1` の設定を開き、`PDC mini 1 - Jog Playback v3` を選びます。「ピッチベンド機能をジョグ」が表示される場合はオフにします。[Macでマッピングを追加する手順](https://help.algoriddim.com/user-manual/djay-pro-mac/midi/sharing) |
   | iPhone | 「ファイル」でダウンロードしたファイルをタップし、djayでインストールを確定します。djayの設定から「MIDIデバイス」→ `PDC mini 1` を開き、MIDI構成で同じv3を選びます。[iPhoneへの取り込み](https://community.algoriddim.com/t/load-midi-mapping-on-iphone-ios/20037) · [iOSのMIDI設定](https://help.algoriddim.com/user-manual/djay-ios/midi/mapping) |

3. 中央の **BROWSE** を回して曲を選び、左の **LOAD** を押します。クロスフェーダーを左へ動かし、左の **PLAY** を押すと再生します。右デッキにも曲を読み込めば、フェーダーで2曲を切り替えられます。

## 操作図

<a href="images/controls.svg"><img src="images/controls.svg" width="350" alt="操作図。上段の左右がジョグ、中央がBROWSE。その下に左右のLOAD、下段の両側にCUEとPLAY、中央にクロスフェーダー。"></a>
<a href="images/pdc-mini-1.jpg"><img src="images/pdc-mini-1.jpg" width="350" alt="実機の操作面。左右の黒いジョグ、オレンジのCUE、緑のPLAY、下中央の白いクロスフェーダーノブ。"></a>

| 操作子 | djayでできること |
|---|---|
| 左右のジョグ | 停止中は曲を前後に動かして頭出し。再生中は回している間だけ速度を微調整し、拍を合わせる |
| BROWSE | 回して選曲。押すとCrossfader FXのオン／オフを切り替える |
| 左右のLOAD | 選んだ曲を押した側のデッキに読み込む |
| 左右のCUE・PLAY | CUEでキューポイントを設定・呼び出し。PLAYで再生・一時停止 |
| クロスフェーダー | 左右デッキのミックス比を調整する |
| 中央の青LED | 通常は点灯。再生中のどちらかのデッキがdjayの曲終わり判定に入ると毎秒2回点滅し、該当するデッキがなくなると点灯に戻る |

## 接続時に確認する箇所

- **デバイス名が出ない**場合は、データ通信対応のケーブルでつなぎ直し、右側面でUSBプラグが奥まで入っているか確認します。

  <a href="images/usb-front.png"><img src="images/usb-front.png" width="410" alt="ケース右側面を正面から見た設計図。USB-C端子は開口の中央にある。"></a>

- **画面は動くのに音が出ない**場合は、再生中のデッキ側へフェーダーを寄せ、djayの音声出力先と音量を確認します。
- **再生中もジョグが頭出しになる、または終盤でLEDが点滅しない**場合は、マッピング名の末尾が `v3` か確認します。新しいファームウェアとv3の組み合わせで、djayから各デッキの再生状態と曲終わりが本体に返ります。[ファームウェアの確認・書き込み](../firmware/README.md)
