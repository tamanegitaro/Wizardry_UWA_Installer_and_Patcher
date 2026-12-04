# UWA Tools — The Ultimate Wizardry Archives インストーラー & パッチマネージャー

**English → [README.md](README.md)**

**The Ultimate Wizardry Archives（UWA）** を Windows 10/11 で遊ぶための、非公式のファン製ツールです。

| ツール | 版 | 内容 |
|---|---|---|
| **UWA Installer** | 1.0.6 | **ご自身の** UWA CD-ROM から、Wizardry I〜VII と Wizardry Gold を今の Windows にインストールします（DOSBox-X とランチャー付き）。 |
| **UWA Patch Manager** | 1.0.4 | インストールしたゲームに、不具合修正・CRT 表示フィルター・CGA モードを適用します。 |

どちらも英語版（`.exe`）と日本語版（`_JP.exe`）があります。動作は同じで、画面の文字だけが違います。

［画像貼り付け箇所:UWA Installer のメイン画面（日本語版）］

## ⚠️ 必ずお読みください

- **ゲーム本体（The Ultimate Wizardry Archives の CD-ROM）は、ご自身で正規品を用意してください。**
- **作者はゲーム本体を配布しません。** このリポジトリとリリースには、ゲームのプログラム・データ・画像・音楽・マニュアルなど、UWA CD の内容は一切含まれていません。ゲームファイルの提供依頼にはお応えできません。
- 著作権のあるもの（再配布が認められた第三者のソフトウェア・シェーダーを除く）は入れていないことを確認済みです。
  - パッチは「このプロジェクトが変更するバイト」だけを持ち、適用前に元のバイトを照合します。
  - インストーラーのメイン画面は、お手元の CD の `SETUP.EXE` から実行時に読み込みます。
  - Gold 1.1b 更新プログラム `wgup.exe` と *Where Are We?* は同梱していません。

## ダウンロード

[Releases](../../releases) から ZIP を入手し、**すべて**展開してください。

- `UWA_Tools_Installer_v1.0.6_Patch_Manager_v1.0.4.zip` … インストーラーとパッチマネージャー（それぞれのフォルダーに入っています）
- `dosbox-x-dosbox-x-v2026_07_02.zip` … 同梱 DOSBox-X のソースコード（GPL。ツールを使うだけなら不要）

## 使い方（概要）

### UWA Installer
1. UWA の CD を入れる（または自分の CD から作ったイメージをマウントする）。
2. `UWA_Installer_v1.0.6_JP.exe` を起動し、ゲームとインストール先（既定 `C:\Games\UWA`）を選んで「インストール」。
3. ランチャーまたはショートカットから起動。

**Wizardry Gold** に必要な Microsoft の WinG ランタイム（`WING32.DLL`、再配布可能なもの）は配布用 ZIP の `Files\` に同梱しています。Gold のインストール時は管理者権限を求め、Windows のシステムフォルダーに入れます。1.1b 更新を使う場合は、ご自身で入手した `wgup.exe` を `Files\` に置いてください。

［画像貼り付け箇所:「Wizardry のインストール」ダイアログ（日本語版）］

### UWA Patch Manager
ゲームのインストール後に `UWA_Patch_Manager_v1.0.4_JP.exe` を起動し、タブごとに「適用」「解除」「詳細」を使います。

- **バグ修正**：Wizardry I〜III の「乱数の偏り修正（レベルアップ時の能力値低下）」など。DOS 版で長年の悩みだった、レベルアップで能力値が下がりやすい問題を直します。ほかに Wizardry I〜V の各種修正、Wizardry Gold のフルスクリーン／拡大表示
- **表示**：CRT フィルター（I〜VII）、CGA モード（I〜V、「適用」「解除」で切り替え）

［画像貼り付け箇所:UWA Patch Manager（日本語版）の「バグ修正」タブ］

［画像貼り付け箇所:「表示」タブ（CRT フィルターと CGA モード）］

ゲームを遊ぶ前に、セーブファイル（`SAVE*.DSK` など）を必ずバックアップしてください。

## ビルド・ライセンス

- ビルド方法、フォルダー構成、詳しい説明は [README.md](README.md)（英語）をご覧ください。
- このプロジェクトで作成したもの（インストーラー、パッチマネージャー、ランチャー、パッチデータ）は、DOSBox-X と同じ **GPL バージョン 2 以降（GPL-2.0-or-later）** です。
- DOSBox-X、WinG ランタイム（Microsoft）、CRT シェーダー（MIT／Unlicense／GPL）、ランチャーとプログラムのアイコンの文字に使った Pirata One フォント（SIL OFL 1.1）などはこのプロジェクトの作品ではなく、それぞれのライセンスに従います。一覧は [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) にあります。
- Wizardry は株式会社ドリコムの登録商標です。ゲームの内容はそれぞれの権利者に帰属します。本プロジェクトは非公式であり、権利者とは関係ありません。
- 無保証です。不具合は [Issues](../../issues) へお知らせください。
