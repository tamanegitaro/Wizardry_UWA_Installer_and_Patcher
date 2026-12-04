# UWA Patch Manager — タブ・CRT フィルター・CGA モード

対象: v1.0.4（RC8〜v1.0.2 の設計をまとめたもの）

## 1. CRT フィルター（Wizardry 1〜7、3 種とも）

| 設定 | 結果（DOSBox-X 2026.07.02、windowresolution=original、crt-geom.tweaked） |
|---|---|
| scaler = hardware_none（RC7） | 画像が窓より小さく描かれる。Linux 版では窓自体が 533×417 に縮む |
| scaler = hardware2x | hardware_none と同じ |
| scaler = normal2x | 640×480 の窓いっぱい |
| scaler = none | normal2x と同じ（UWA は doublescan=true で入力が 640×400 になるため、シェーダーへの入力も同じ） |

- `scaler = normal2x` を書く（UWA の既定値）。変えるのは `[sdl] output` と `[render] scaler`・`glshader` の 3 行だけで、解除すると元の 3 値に戻す。
- シェーダーは `Patches\Shaders` から `<UWA>\Config\glshaders` にコピーする（サイズと CRC を照合）。
- 走査線は 400 ライン相当。200 ライン相当の太い走査線は `none`＋`doublescan=false` でないと出ないが、窓の大きさと両立しない。
- RC7 の `hardware_none` は「適用済み（更新あり）」として認識し、適用すると normal2x に書き換える。
- 確認は Linux 版の DOSBox-X 2026.07.02 を Xvfb＋Mesa OpenGL で実行して窓を撮影した。Windows では未確認。

## 2. スクロールのちらつき

スクロールのたびに表示領域を白で消してから子コントロールを描くと、白が一瞬見える（RC7）。そこで表示領域を `WS_EX_COMPOSITED` にした。領域と中のコントロールを 1 枚の裏画面に描き、まとめて表示する。表示領域と中身の窓からは `WS_CLIPCHILDREN` を外した（合成描画とは併用しない）。

## 3. タブ

- タブはタブコントロール（SysTabControl32、`InitCommonControlsEx`）。「バグ修正」「表示」の 2 つ。
- タブごとに中身の窓を 1 つ持ち、表示中のものだけを見せる。スクロール位置はタブごとに覚える。
- 一括適用・一括解除はタブのページ内の 2 つのボタン。対象は表示中のタブだけで、ラベルもタブに合わせて変わる。バグ修正タブでは、修正が 2 つ以上ある作品（#1〜#3）に作品ごとの一括ボタンがある。
- 行の並び：バグ修正 13 行（#1 が 4、#2 が 3、#3 が 3、#4 が 1、#5 の双方向転送、Gold）、CRT 7 行、CGA 5 行。
- 見た目：
  - 埋め込みマニフェスト（Common Controls 6 の視覚スタイル、PerMonitorV2、バージョン情報）：`src/app.manifest`、`src/app.rc`（llvm-rc）
  - フォントは Segoe UI 9pt（日本語版は Yu Gothic UI）。作品名は太字。
  - ボタンの高さは 25px。

## 4. 日本語 UI 版
- `_JP.exe` は英語版と同じソースを `-DUPM_JP` でビルドしたもの。
- 画面・ダイアログ・状態・エラーの文字列は、すべて `TR(L"英語",L"日本語")` で書く。
- 一括操作の確認文だけは語順が違うため、`#ifdef UPM_JP` で別に組み立てる。
- 作品名と CRT フィルター名は英語のまま。

## 5. CGA モード（Wizardry 1〜5、表示タブ）
- 適用：`Config\WizardryN_dosbox-x.conf` の `[dosbox] machine` を `cga` にする。元の値は `PatchManager\Backups\WIZn_CGA.meta`（`UPM_CGA_ORIGINAL_V1`＋値）に記録する。
- 解除：記録した値に戻す。記録がなければ UWA の既定値 `svga_s3` にする。値の部分だけを置き換え、ほかのバイトは変えない。
- ほかの行と同じく「適用／解除」ボタンで操作し、確認ダイアログを出す。「すべて適用／解除」には含めない。
- 状態は「適用済み／未適用 (machine = 値)」と表示する。

## 6. 乱数の偏り修正の表示名（v1.0.2）
- 英語版は「RNG Bias Fix (Stat Loss on Level-Up)」、日本語版は「乱数の偏り修正（レベルアップ時の能力値低下）」。
- 詳細には、DOS 版 Wizardry 1〜3 で長年の問題だった「レベルアップで能力値が下がりやすい」原因であることを書いている。

## 7. 検証（tests/verify.py）
- 配布物の中身を確認する（EXE、UI の訳、ゲームのファイルが入っていないこと）。
- 本物のエンジンのコードを Linux で動かす（CRT フィルター、CGA モード。ASan と UBSan 付き）。英語版と日本語版の両方。
- バイトパッチの中核をテストする（DSK、WIZ5、Gold）。
