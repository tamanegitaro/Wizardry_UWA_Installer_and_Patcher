Wizardry 1〜7 / GOLD ランチャー v2.2（終了時ダイアログ抑止版）
===================================

フォルダー配置
  Wizardry #1 Proving Grounds of the Mad Overlord.exe
  Wizardry #2 Knight of Diamonds.exe
  Wizardry #3 Legacy of Llylgamyn.exe
  Wizardry #4 Return of Werdna.exe
  Wizardry #5 Heart of the Maelstrom.exe
  Wizardry #6 Bane of the Cosmicforge.exe
  Wizardry #7 Crusaders of the Dark Savant.exe
  Wizardry GOLD.exe
  Config\  … 各EXEと完全に同名の.conf
  Source\  … ソースコード、ビルドスクリプト、埋め込み用アイコン

変更の目的
  v1は外部CONFの任意コマンドを一時バッチへ変換し、非表示のcmd.exeで実行していました。
  正規用途でも、この動作はマルウェアのコマンド実行器に似ており、セキュリティ製品の
  機械学習判定で誤検知される可能性があります。

  v2では、一時ファイル、cmd.exe、PowerShell、スクリプト、出力の横取り、隠し起動を廃止。
  CONFはコマンドではなく、厳密な「名前=値」形式の設定として読み取ります。
  v2.2ではファイル名の許可リストを撤去し、存在する任意の.exeを直接起動できます。

初期設定
  Wizardry #1〜#7は、提供された旧CONFを変換済みです。
  .\DOSBox-X\dosbox-x.exeを直接起動し、各WizardryN_dosbox-x.confを渡します。
  Wizardry GOLDには実ゲーム用設定を追加せず、安全な[Message]設定のままです。

DOSBox-X用の設定例
  CONFをUTF-8（BOMあり・なし両対応）で、次のように書き換えます。

  [Launch]
  Executable=C:\Program Files\DOSBox-X\dosbox-x.exe
  Arguments=-conf ".\DOSBoxProfiles\Wizardry 1.conf"
  WorkingDirectory=.

  Executableは必須です。絶対パスと、EXEのフォルダーを基準にした相対パスに対応します。
  ファイル名は安全のためdosbox-x.exeに限定されます。
  Argumentsは省略可能です。引用符を含む引数もそのままDOSBox-Xへ渡します。
  WorkingDirectoryは省略可能で、省略時はランチャーEXEのフォルダーになります。
  3項目では%USERPROFILE%などのWindows環境変数も使用できます。

DOSBox-XとWhere Are Weの同時起動
  DOSBox-X側をWait=falseにすると、終了を待たずに次のセクションへ進みます。
  WhereAreWe.exeに引数は付けていません。次の例では両方を起動したあと、
  Where Are Weが終了するまでランチャーが待機します。

  [Launch 1]
  Executable=.\DOSBox-X\dosbox-x.exe
  Arguments=-conf ".\Config\Wizardry1_dosbox-x.conf"
  WorkingDirectory=.
  Wait=false

  [Launch 2]
  Executable=.\WhereAreWe.exe
  WorkingDirectory=.
  Wait=true

  WhereAreWe.exeを別フォルダーへ置く場合はExecutableの相対パスを変更してください。
  ランチャー自体もすぐ終了させたい場合は、2つ目もWait=falseにできます。
  Waitを省略した場合の既定値はtrueです。

順次起動
  Wait=trueの[Launch N]を複数並べると、各プログラムの終了を待って順番に実行します。

設定書式
  使用できるセクション:
    [Message]、[Launch]、[Launch 1]、[Launch 2] …

  [Message]の設定:
    Text（必須）、Title、Icon
    IconはInformation、Warning、Error、Noneのいずれか。

  [Launch]の設定:
    Executable（必須）、Arguments、WorkingDirectory、Wait
    Waitはtrueまたはfalse。省略時はtrue。
    ファイル名の制限はありません。存在する.exeファイルを指定できます。

  空行、#または;で始まる行はコメントです。
  1ファイル64KB以下、1行8,000文字以下にしてください。
  未対応のセクション、設定名、重複設定、不正UTF-8はエラーになります。
  セクションは記載された順番で処理されます。

v1との非互換点
  任意のコマンド、.bat/.cmd、PowerShell、パイプ、リダイレクト、set、cd、&&などの
  シェル構文は実行できません。誤検知リスクと設定ファイル悪用の余地を減らすための
  意図的な制限です。DOSBox-X内の処理はDOSBox-X自身の設定ファイルへ記述してください。

任意EXE起動に関する注意
  v2.2ではExecutableに任意の.exeを指定できます。CONFを書き換えられる利用者は、
  そのユーザー権限で任意のEXEを起動できます。自分で用意し、内容を確認したCONFだけを
  使用してください。.bat/.cmd/.ps1などのスクリプトは直接指定できません。

エラー処理
  CONFがない、書式が不正、対象EXEがない、.exe以外を指定した、
  Wait=trueのプログラムが非ゼロで終了しても、ダイアログは表示しません。
  その場合、ランチャーは元の終了コードを返して終了し、後続の[Launch N]には進みません。
  Wait=falseの場合は終了を待たないため、そのプロセスの終了コードは確認しません。
  管理者権限は要求しません。レジストリ変更、常駐登録、ネットワーク接続も行いません。

動作環境
  Windows 10/11、.NET Framework 4.x（通常はOSに含まれます）。
  各EXEに16/24/32/48/64/128/256pxのアイコンを埋め込んでいます。
  EXEはWindows GUIサブシステム、asInvoker指定です。

セキュリティ製品について
  v2は疑わしい動作を設計から撤去していますが、未署名で利用実績の少ない自作EXEに対する
  機械学習型の誤検知を完全には保証できません。配布用途では、信頼された証明書による
  Authenticodeコード署名と、誤検知時のMicrosoftへのファイル提出が最も確実です。

再ビルド
  Source\Build.ps1をPowerShellで実行してください。
  .NET Frameworkの標準C#コンパイラーを使い、8個のEXEを再作成します。

確認済みの動作
  分離テストデスクトップで、フルタイトル名の8個のEXEをすべて起動しました。
  安全な内蔵メッセージ、UTF-8、日本語・空白パス、引用符付き引数、作業フォルダー、
  複数[Launch N]の順次実行、DOSBox-XとWhereAreWeの同時起動、引数なし起動、
  環境変数、任意名EXEの起動、非EXEの拒否、各種不正設定、終了コード引き継ぎを含む
  全21件の結合テストを通過しています。
  テスト中にコンソールウィンドウは検出されませんでした。
  埋め込みアイコン全56フレームは、元のICOとのバイト一致を検査します。

補足
  Config\Wizardry N.confはこのランチャー用です。
  Argumentsで指定するDOSBox-X自身の設定ファイルとは別物です。
  本パッケージにDOSBox-X本体やゲームデータは含まれません。

今回の変更（2026-11-16）
  ゲームなど起動先プロセスの終了コードが非ゼロでも、ランチャーは警告を出しません。
  設定不備・起動失敗などのランチャー自身のエラー表示は従来どおりです。
  添付EXEは既存の.NET ILの対象箇所のみを5バイト差し替えたものです。
  同梱Launcher.csは上記と同じ挙動となるよう修正済みです。
  ソースをWindowsで再ビルドする場合はSource\Build.ps1を使用できます。
  修正済みEXEは静的な差分チェックを実施。Windows上での実機動作は未確認です。

  注意：付属のConfig\Wizardry GOLD.confはゲーム起動用ではなく、[Message]のみの
  動作確認用サンプルです。現用の設定ファイルを上書きしないでください。
  既存インストール環境では、同名のEXEだけ置き換えるのが安全です。
