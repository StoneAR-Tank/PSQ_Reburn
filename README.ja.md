# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

PSQ Reburn は『The Elder Scrolls V: Skyrim Special Edition』向けのサキュバスシステム MOD です。PSQ PlayerSuccubusQuest と、既存の中国語翻訳・統合版を基に制作しています。

サキュバスとなり、通常の姿とサキュバスの姿を切り替え、エネルギーを吸収して成長しながら、好みの外見や衣装を組み合わせられます。

**現在のバージョン：v0.47**

[PSQ Reburn をダウンロード](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)

ダウンロードページには完全版 ZIP と FOMOD インストーラーがあります。通常は FOMOD を使い、必要な構成要素を選択してください。完全版には手動で選べる構成要素が含まれます。独立した衣装、飛行などのオプションには、それぞれの MOD を別途インストールする必要があります。

**ゲーム内の言語**：インストール時に簡体字中国語、英語、日本語、繁体字中国語、韓国語から選べます。変更する場合は MO2 で再インストールし、ゲームを再起動してください。

## v0.47 の主な変更

今回の更新ではサキュバスパネル、タトゥー、能力設定を調整し、変身からの復帰処理を改善しました。インストーラーでは SexLab 1.63、SexLab P+、OStim Standalone を別々に選択できます。

## 機能紹介

- **サキュバスの成長。** エネルギーを吸収してレベル10まで成長し、能力を解放できます。パネルでは成長やエネルギーのほか、破壊・幻惑・変性・回復の呪文の習得条件も確認できます。
- **変身の見た目。** 上衣、ブーツ、手袋、角、尻尾、翼を個別に選べます。身長・胸・腰回りの比率を調整し、PSQのタトゥーを変身中だけ表示できます。Body Change NGを使うと、形態ごとに体型や肌を設定できます。
- **パネルでできること。** 暗視、変身・解除、FHUの消化にキーを割り当てられます。薬の受け取りや自動受け取り、体液や毒液の調合にも対応します。その他の設定はMCMで変更できます。
- **必要な機能を追加。** 眷属、使い魔、商人、満腹モードがあります。飛行、TRXの外見、呪文の追加エフェクトは対応MODを導入して使います。

📖 [サキュバスのランクと能力一覧](docs/succubus-ranks.ja.md)（v0.29）

📖 [サキュバス魔法ガイド](docs/succubus-spells.ja.md)（v0.32 時点の内容です。一部の能力と魔法の習得方法は後のバージョンで変更されています）

## 必要なもの

Skyrim Special Edition、ゲームに合う SKSE64 と Address Library、SkyUI、PapyrusUtil、Heels Sound が必要です。SexLab SE 1.63、P+ 2.19.0、または OStim Standalone 7.5.2a（互換版を含む）から一つを選び、必要なアニメーションと前提 MOD を別途導入してください。

欲情関連の機能には、SLO Aroused NG や OSL Aroused などの対応 MOD と、その前提 MOD も必要です。

### 必要に応じてインストール

- **体型と衣装**：RaceMenu、CBBE 3BA、XPMSSE、BodySlide、および衣装が要求する CBPC または FSMP。UBE を使用する場合は UBE 対応の衣装とパッチを選んでください。
- **アニメーション**：Open Animation Replacer（OAR）。一部の独立したアニメーションは別途必要です。
- **体型・肌の切り替え**：Body Change NG 1.3.8 とその前提 MOD。PSQ には互換ファイルが含まれますが、Body Change NG 本体は別途必要です。
- **ふたなり外見**：SOS - TRX - Futanari Addon とその前提 MOD。未導入の場合、この機能は利用できません。
- **飛行**：Wingflight または OSYRN とその前提 MOD。別途インストールし、それぞれのメニューとキーを使用します。
- **魔法の外見互換**：必要に応じて Mysticism 2.4.2 または Strange Runes 3.7.3。一部のエフェクトにはゲームバージョンに合った Address Library も必要です。
- **エネルギー感知、眷属の目など**：powerofthree's Papyrus Extender とその前提 MOD。
- **TDF 連携**：SexLab / P+ で TDF Enhanced Prostitution を使う場合、互換項目を選べます。TDF 本体は別途必要です。
- **その他の連携**：FHU、SLSO、EFF／NFF、iNeed、Mannaz などを必要に応じて導入できます。

すべての前提 MOD はゲームバージョンに合ったものを選び、各ページの導入条件を確認してください。

SexLab / P+ と Apropos 2 を使用する場合は、原版用か Patch 1.0023 用のどちらかを選びます。

## インストールと更新

1. 既存セーブから更新する場合は、進行中のやり取りを終え、変身を解除して着地します。セーブし、対応する .ess と .skse をバックアップしてからゲームを終了します。
2. 前提 MOD と v0.47 を MO2 で導入し、旧 PSQ と旧累積パッチを無効にします。FOMOD で言語と使用中の SexLab 1.63、SexLab P+ または OStim を選び、パネルと衣装データを選択します。同梱の PSQ External Resume.esp を有効にしてください。手動導入は完全版 ZIP の説明を参照してください。
3. 使いたい衣装の元MODを入れ、体型に合わせてBodySlideで出力します。体型切り替えを使う場合はBuild Morphsを有効にし、起動後にPSQのMCMで互換状況を確認します。

アンインストール前には変身とシーンを終了し、個人収納の中身を回収してから、MCM のスイッチページでアンインストール準備を実行してください。整理前のセーブを残すことを推奨します。

## 衣装のダウンロード

好みの衣装だけを選んでください。すべてを導入する必要はありません。ページによってはログインまたは成人向けコンテンツの表示設定が必要です。

| 衣装 | ダウンロードページ | 導入時の注意 |
| --- | --- | --- |
| DX Succubus | [SE 原版](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 原版は基本リソースを提供します。CBBE または UBE を使う場合は、各ページの条件に従って対応版を導入してください。 |
| Helena Succubus | [衣装ページ](https://rektas.wixsite.com/website/post/helena-succubus) | 体型に合う SE 版を選択。 |
| SucubusSister Shinano | [lilyrim の配布ページ](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | ページに記載された体型・物理演算の前提を導入してください。 |
| TERA Succubus Armor（Harry TERA） | [作者ページ](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植版](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | ページの導入条件に従ってインストールしてください。 |

Hiroshi／X サキュバスの変身リソースは PSQ 本体に含まれています。

衣装導入後、PSQ の MCM 互換ページで認識状態を確認できます。BodySlide では使用する体型のプリセットを選び、対応する PSQ 衣装を **Build Morphs** を有効にして構築してください。

## MO2 の推奨順序

**左ペイン**を上から下へ並べます。同名ファイルは通常、下にあるMODが優先されます。

1. 前提MOD、体型、骨格、物理。
2. 選択した SexLab、P+ または OStim、アニメーション、必要な興奮度 MOD。
3. 使用するBody Change NG、TRX、独立衣装。
4. **PSQ Reburn**。対応ファイルをPSQ側で上書きします。
5. 現行版用のパッチと新しいBodySlide出力。
6. 使用する場合はWingflightまたはOSYRN。飛行MODのWingflight.dllを優先します。

**右ペイン**では導入した項目のプラグインを有効にし、不足しているマスターがないか確認します。ファイルの優先関係はMO2の競合表示で確認できます。

## 詳細情報

v0.47 の C++ ネイティブコンポーネントは本体と共に導入され、サキュバスパネル、変身、独立衣装の連携に使用されます。ゲームに合った SKSE64 と Address Library を導入してください。

## クレジット

- **ojanen** — [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/) 原作。
- **PSQ 中国語翻訳・統合版の作者と貢献者** — 翻訳・統合作業に感謝します。
- **零式** — 以前の PSQ 中国語翻訳。
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) の作者と貢献者** — 体型・肌の管理。
- **TRX Futanari SOS Addon の作者と貢献者** — ふたなり装備とテクスチャ。
- **衣装、アニメーション、モデル、テクスチャ、音声、フレームワーク、その他の互換 MOD の作者と貢献者** — 制作に感謝します。
- **[yuboge](https://github.com/yuboge) と [DouerGan](https://github.com/DouerGan)** — 不具合の報告、分析、修正案をありがとうございます。問題を報告し、MOD の改善に協力してくださる皆さんにも感謝します。
- **StoneAR-Tank** — PSQ Reburn の改変、統合、公開。進化紋様には AI を補助的に使用しています。

各リソースの権利とライセンスはそれぞれの作者に帰属します。

## プロジェクトを支援

PSQ Reburn は無料で公開しています。気に入っていただけたら、[Patreon](https://www.patreon.com/c/StoneAS) または [愛発電（Afdian）](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) でのご支援を歓迎します。ありがとうございます！
