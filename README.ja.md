# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.51-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**スカイリムの闇夜へ踏み出し、血脈に眠るサキュバスの力を呼び覚まそう。**

**PSQ Reburn** は『The Elder Scrolls V: Skyrim Special Edition』向けのサキュバスシステム全面リワーク MOD です。名作 *PSQ PlayerSuccubusQuest* と歴代の翻訳・統合版の系譜を受け継ぎつつ、ネイティブ基盤、変身体験、マルチフレームワーク対応を一新しました。

人の姿とサキュバスの真の姿を自在に切り替え、エネルギーを吸収して成長し、あなた好みの夜の装いを組み合わせてスカイリムを謳歌できます。

---

## ダウンロードとバージョン

**最新バージョン：`v0.51`** · 👉 **[Releases ページから PSQ Reburn をダウンロード](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.51)**

- **FOMOD インストーラー（推奨）**：ほとんどのプレイヤーにおすすめです。MO2 のウィザードから言語、フレームワーク、サキュバスパネル解像度、各種互換パッチを選択できます。
- **完全版 ZIP**：全ルートの基本ファイルと任意コンポーネントを収録。手動でファイル構成を管理したい上級者向けです。

> [!NOTE]
> **多言語対応**：インストール時に **简体中文・繁體中文・English・日本語・한국어** から選択できます。後から言語を切り替える場合は、MO2 で再インストール（置換）し、ゲームを再起動してください。

### v0.51 の主な更新点

- 音声と形態復元は本体に統合済みです。人間の姿で別途保存してください。旧セーブではプラグイン3件の不足が表示される場合があります。旧版の独立した R1、R2、パネル、効果音のパッチを無効にし、更新時は「置換」を選んでください。
- 呪文の習得、薬の濃縮、タトゥーの強化、ドラゴンソウルの吸収にそれぞれ専用の効果音を追加しました。
- 使用可能な BODYTRI がない場合は、変身時に中間段階を省略し、選択した体型プリセットを直接適用します。

---

## 主な特徴

- **吸収と覚醒：10 段階のサキュバス成長システム**  
  インタラクションを通じてエネルギーを吸収し、最大ランク 10「サキュバス女神」まで成長。シーン吸収効果もランクとともに伸び、パネルから効率調整や恋人・配偶者・眷属の保護を設定できます。専用の**サキュバスパネル**から成長状況やエネルギー残量、破壊・幻惑・変性・回復の 4 学派魔法の習得条件を確認・習得できます。
- **変幻自在の装い：高自由度の変身カスタマイズ**  
  トップス、ブーツ、グローブ、角、尻尾、翼を部位ごとに個別選択して自由にコーディネート可能。パネル内で身長・バスト・ヒップ比率も調整でき、PSQ 管理のタトゥーを「変身時のみ表示」にすることもできます。**Body Change NG** を併用すれば、通常形態と変身形態で別々の体型・スキンを設定可能です。
- **手元の魔導書：直感的なサキュバスパネル**  
  煩雑なメニュー操作を減らし、暗視・変身／解除・FHU 消化のホットキーをパネルから直接登録可能。ポーションの手動／自動受け取りやサキュバスジュース・毒液の調合にも対応します（その他の細かな設定は MCM で調整可能）。
- **好みの夜を拡張：多彩なオプション連携**  
  眷属化、使い魔契約、サキュバス商人、任意の満腹モードを本体に収録。飛行 MOD、TRX ふたなり外見、変身時の髪型・ハート目、魔法エフェクト強化などもプレイスタイルに合わせて自由に追加できます。

📖 **[サキュバスのランクと能力一覧（v0.48）](docs/succubus-ranks.ja.md)**  
📖 **[サキュバス魔法・能力ガイド（v0.48）](docs/succubus-spells.ja.md)**

---

## 前提 MOD と拡張連携

### 必須環境

ご使用の *Skyrim Special Edition*（SE / AE ランタイム）に厳密に一致するバージョンを導入してください：

| カテゴリ | 必須 MOD | 役割と補足 |
| --- | --- | --- |
| **ゲームとネイティブ基盤** | **[SKSE64](https://skse.silverlock.org/)** + **[Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)** | `v0.51` 同梱の C++ ネイティブ DLL（サキュバスパネル・変身処理・独立衣装連携）に必須。 |
| **メニュー・スクリプト基盤** | **[SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604)** + **[PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048)** | MCM、パネル連携、セーブデータ管理に使用（アンインストール準備にも PapyrusUtil が必要）。 |
| **ハイヒール効果音** | **[Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502)** | 変身ブーツやヒール系装備のサウンド前提。 |
| **インタラクションフレームワーク（択一）** | **[SexLab SE 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/)** / **[SexLab P+ 2.19.0](https://www.loverslab.com/files/file/25318-sexlab-p/)** / **[OStim Standalone 7.5.2a](https://www.nexusmods.com/skyrimspecialedition/mods/98163)**（および互換版） | 吸収インタラクションの基盤。FOMOD で **1 つ選択** し、選択フレームワークのアニメーションと前提も別途導入してください。 |
| **欲情システム** | **[SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502)** または **[OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454)**（と各前提） | 欲情ボーナス、欲望の毒など欲情関連機能を使う場合に必須。 |

### 必要に応じて導入（任意拡張・連携）

独立衣装や飛行などの拡張機能は各 MOD 本体を別途導入する必要があり、対応プラグイン・インターフェース検出時に自動で連携します（各配布ページの要件もご確認ください）：

| カテゴリ | 対応 MOD | 詳細な説明と設定ポイント |
| --- | --- | --- |
| **体型・骨格・物理** | **[RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080)**、**[CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174)**（または **[UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989)**）、**[XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988)**、**[BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201)**、**[CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224)** / **[FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339)** | 変身衣装、タトゥーオーバーレイ、揺れ物理の基盤。**UBE** 使用時は UBE 本体・対応スキン／プリセットを導入し、FOMOD で UBE 衣装オプションを選択してください。 |
| **アニメーション・ビヘイビア** | **[Open Animation Replacer（OAR）](https://www.nexusmods.com/skyrimspecialedition/mods/92109)**、**[Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033)** / **[Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232)** | 変身・フレームワーク動作に必要。一部独立アニメーション（キス等）は別途導入してビヘイビアを生成してください。 |
| **形態別体型・スキン切替** | **[Body Change NG 1.3.8](https://github.com/compilecraftworks/Body-Change-NG)**（と前提） | 通常／変身形態で別々の体型プリセットとスキンを指定。PSQ に `1.3.8.1 / API4` 互換ファイルを同梱（本体を別途導入し PSQ で上書き）。対応する RaceMenu・Address Library・`iBodyMorphMode = 0`、BodySlide で `Zeroed Sliders`＋**Build Morphs** が必要です。 |
| **変身時の髪型・瞳** | **[BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749)**、**[Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007)** | 変身時の髪型切替とハート目マテリアルを提供（プレイヤー変身・眷属の瞳共通。眷属の瞳には Papyrus Extender も必要）。 |
| **翼・角の拡張** | **[Animated Wings Ultimate（AWU）](https://www.nexusmods.com/skyrimspecialedition/mods/34571)**、**[Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/)**（`DPstylehorn.esp`） | AWU は 80 種以上の動く翼を追加。Pei Style Horns は追加の悪魔角（完全／折れ角）を提供。 |
| **飛行** | **[Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587)** または **[OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155)**（と前提） | 別途導入し、各 MOD のメニューと操作を使用。MO2 左ペインで **PSQ Reburn より下** に置き、`Wingflight.dll` で PSQ 互換ブリッジを上書きしてください。 |
| **ふたなり外見** | **[SOS - TRX - Futanari Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455)**（と前提） | 女性キャラクター専用（未導入時は無効）。UBE キャラは UBE 自身のパーツを使用します。 |
| **魔法エフェクト互換** | **[Mysticism 2.4.2](https://www.nexusmods.com/skyrimspecialedition/mods/27839)**、**[Strange Runes 3.7.3](https://www.nexusmods.com/skyrimspecialedition/mods/19456)** | 必要に応じて導入し、FOMOD で互換パッチを選択すると元素エフェクトやルーン演出に対応（一部エフェクトも対応 Address Library が必要）。 |
| **感知・UI 補助** | **[powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854)**、**[UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561)** | Papyrus Extender は「エネルギー感知」「眷属の瞳」に必須。UIExtensions は従来のポップアップ系メニューで必要。 |
| **Apropos 2 損傷修復** | **[Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/)**（オリジナル / Patch 1.0023） | SexLab / P+ 専用。導入版に合わせて FOMOD で**択一**。`Patch 1.0023` では損傷修復時に損傷由来の体型モーフも解除されます。 |
| **TDF 連携** | **[TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/)** | SexLab / P+ 専用。TDF 導入済みの場合、FOMOD の互換コンポーネントでバックグラウンド走査を最適化できます。 |
| **膨張・妊娠連携** | **[FHU（Fill Her Up）](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/)**、**[SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/)**、**[Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569)** | FHU は貯蔵量の PSQ 転送と自動／ホットキー消化に対応。SLIF は腹部モーフ統合、Fertility Mode は公開状態の読み取り専用連携に対応。 |
| **その他エコシステム** | **[SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/)**、**[EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003)** / **[NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653)**、**[iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645)**、**[Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219)**、**[GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103)**、**[Alternate Start（LAL）](https://www.nexusmods.com/skyrimspecialedition/mods/272)** | Mannaz は種族特性吸収に対応。GT Softbody は 59/60 番スロット補助装備を保護。LAL はキャラメイク・初期監獄中の自動消費と変身を保留します。 |

---

## インストール・アップグレード・アンインストール

> [!WARNING]
> **既存セーブからの更新前に必ずバックアップ**：ゲーム内でシーンを終了し、変身を解除して着地 → 新規セーブ作成 → 該当セーブの `.ess` と対になる `.skse` をバックアップ → ゲーム終了の順で行ってください。

### インストール・更新手順

1. **前提を準備**：必須環境と使いたい独立衣装・拡張 MOD を導入します。
2. **MO2 で導入**：`v0.51` をインストールし、**旧版 PSQ と旧累積パッチを無効化**してください。FOMOD で言語、フレームワーク（SexLab 1.63 / SexLab P+ / OStim）、パネル解像度、衣装プロジェクトを選択します。
3. **プラグイン有効化**：同梱の `PSQ PlayerSuccubusQuest.esm` を有効化してください（完全版 ZIP による手動導入はアーカイブ内の手順を参照）。
4. **BodySlide ビルドと確認**：導入した独立衣装に対応する PSQ 衣装を BodySlide で自身の体型プリセットに合わせてビルドします。**体型切替を使う場合は必ず `Build Morphs` にチェック**を入れてください。起動後、PSQ の MCM 互換ページで認識状況を確認します。

### 安全なアンインストール

アンインストール前に変身とシーンを終了し、個人収納からアイテムを取り出した上で、MCM の「スイッチ」ページから**アンインストール準備**を実行してください。念のためクリーンアップ前のセーブを残しておくことをおすすめします。

---

## 変身衣装のダウンロード

PSQ 本体には **[Hiroshi／X サキュバス](https://arca.live/b/tullius/90058800)** の変身リソースが最初から含まれています（別途ダウンロード不要）。以下の外部衣装はお好みで選んで導入してください（一部ページはログインや成人向け表示設定が必要です）：

### 公開配布元のある対応衣装

| 衣装名 | 配布ページ | 導入メモ |
| --- | --- | --- |
| **DX Succubus** | [SE オリジナル](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | オリジナルが基礎リソースを提供。CBBE / UBE ユーザーは各ページの案内に沿って体型版を導入してください。 |
| **Helena Succubus** | [配布ページ](https://rektas.wixsite.com/website/post/helena-succubus) | 使用体型に合う SE 版を選択してください。 |
| **SucubusSister Shinano** | [lilyrim 配布ページ](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | ページの体型・物理前提に従って導入してください。 |
| **TERA Succubus Armor（Harry TERA）** | [作者ページ](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植ページ](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | ページの導入手順と前提に従ってください。 |

### その他の対応衣装

以下の衣装も PSQ 変身セットとして対応しています：

- **[Dragon Princess（龍之公主）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L47)** · [検索](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) `BBP_Dragon_Princess.esp`
- **[Ageha Abyss（鳳蝶深淵）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L70)** · [検索](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) `C5Kev's Ageha Abyss Armor.esp`
- **[TERA Succubus 2（TERA 9DM）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L93)** · [検索](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) `TR9DmRxSS_HR.esp`
- **[SW Vampire（吸血鬼）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L138)** · [検索](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) `(SSE) SW vampire.esp`
- **[WeiLong（為龍）](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/WeiLong.inc#L6)** · [検索](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22) `WeiLong.esp`

導入後は PSQ の MCM 互換ページで認識を確認し、BodySlide で体型プリセットに合わせて **Build Morphs** 付きでビルドしてください。

---

## MO2 推奨ロードオーダー

**左ペイン（MOD リスト）**は上から以下の順に並べてください（ファイル競合時は下側の MOD が優先されます）：

1. 基礎前提、体型、スケルトン、物理エンジン
2. 選択したフレームワーク（SexLab / P+ / OStim）、アニメーション、欲情 MOD
3. Body Change NG、TRX、使用する独立衣装のオリジナル
4. **PSQ Reburn**（PSQ の互換ファイルが各オリジナルを上書きするように配置）
5. 現行版の専用パッチ、新しく生成した BodySlide 出力
6. **Wingflight または OSYRN**（飛行 MOD を使う場合は PSQ より下に置き、`Wingflight.dll` が PSQ 側の互換ブリッジを上書きするようにします）

**右ペイン（プラグインリスト）**は導入したオプションに対応するプラグインのみを有効化し、マスター不足がないか確認してください。実際に優先されているファイルは MO2 の「競合」タブで確認できます。

---

## クレジット（Credits）

- **ojanen** — 原作 [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/) 作者。
- **歴代の中国語翻訳・統合版 PSQ の作者および貢献者の皆様** — 礎を築いてくださったことに感謝します。
- **零式** — 初期 PSQ 中国語翻訳。
- **[Gunslicer · Patreon](https://www.patreon.com/Gunslicer)** — PSQ の両手詠唱と破壊魔法のジャンプモーション · [Destruction](https://www.patreon.com/Gunslicer/posts/destruction-74472339)
- **[meppel](https://www.nexusmods.com/skyrimspecialedition/mods/69697)** — Immersive Lap Sitting (モーション制作 i77 & [Billyy](https://www.loverslab.com/files/file/3999-billyys-slal-animations/))
- **[YY](https://www.nexusmods.com/skyrimspecialedition/mods/28463)** — YY Anim Replacer · Lovely Shout.
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 作者・貢献者の皆様** — 形態別体型・スキン切替基盤。
- **[TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) 作者・貢献者の皆様** — ふたなり装備・テクスチャリソース。
- **衣装・アニメーション・メッシュ・テクスチャ・サウンド・フレームワークおよび各種互換 MOD の制作者の皆様** — 素晴らしい作品に感謝いたします。
- **[yuboge](https://github.com/yuboge) および [DouerGan](https://github.com/DouerGan)** — 不具合報告、分析、修正提案に心より感謝いたします。また、フィードバックを寄せてくださるすべてのプレイヤーに感謝します。
- **StoneAR-Tank** — PSQ Reburn のリワーク・統合・リリース担当（進化紋様は AI 支援によりデザイン）。

*各リソースの権利およびライセンスはそれぞれの原作者に帰属します。*

### MOD・素材の参照先

任意の連携先も含みます。使用する機能の前提 MOD だけを導入してください。一部のページはログインや成人向け表示の設定が必要です。

| 分類 | 配布元・プロジェクト |
| --- | --- |
| 実行環境 | [SKSE64](https://skse.silverlock.org/) · [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444) · [SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604) · [PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048) · [Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502) · [Mod Organizer 2](https://www.nexusmods.com/skyrimspecialedition/mods/6194) |
| フレームワーク | [SexLab SE](https://www.loverslab.com/files/file/20058-sexlab-se-sex-animation-framework-v166b-01182024/) · [SexLab 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/) · [SexLab P+](https://www.loverslab.com/files/file/25318-sexlab-p/) · [SexLab P+ Docs](https://slp-community.github.io/SexLab-Wiki/slp/installation/) · [OStim Standalone](https://www.nexusmods.com/skyrimspecialedition/mods/98163) |
| アニメーション | [Open Animation Replacer](https://www.nexusmods.com/skyrimspecialedition/mods/92109) · [Behavior Data Injector](https://www.nexusmods.com/skyrimspecialedition/mods/78146) · [Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033) · [Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232) · [YY Lovely Shout](https://www.nexusmods.com/skyrimspecialedition/mods/28463) · [Immersive Lap Sitting](https://www.nexusmods.com/skyrimspecialedition/mods/69697) |
| 体型・スキン | [Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) · [OBody NG](https://www.nexusmods.com/skyrimspecialedition/mods/77016) · [OSkin NG](https://www.nexusmods.com/skyrimspecialedition/mods/199146) · [RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080) · [BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/198) · [CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989) · [BHUNP](https://www.nexusmods.com/skyrimspecialedition/mods/31126) · [HIMBO](https://www.nexusmods.com/skyrimspecialedition/mods/46311) |
| 骨格・物理 | [XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988) · [CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224) · [FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339) · [GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103) |
| 外見・種族 | [BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749) · [Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007) · [Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/) · [Daedra Seducers Redux](https://www.nexusmods.com/skyrimspecialedition/mods/117278) · [RaceCompatibility](https://www.nexusmods.com/skyrimspecialedition/mods/2853) · [Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219) · [SlaveTats](https://www.loverslab.com/files/file/619-slavetats/) |
| 翼・飛行 | [Animated Wings Ultimate](https://www.nexusmods.com/skyrimspecialedition/mods/34571) · [Animated Fairy Wings](https://www.nexusmods.com/skyrimspecialedition/mods/5942) · [Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587) · [OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155) |
| 衣装・外見変更 | [X Succubus Set](https://arca.live/b/tullius/90058800) · [DX Succubus](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [Helena Succubus](https://rektas.wixsite.com/website/post/helena-succubus) · [SucubusSister Shinano](https://www.patreon.com/u11199437/posts/free-shinano-117275572) · [TERA Succubus Armor](https://www.patreon.com/posts/tera-succubus-18130754) · [Cosplay Pack](https://www.patreon.com/Caenarvon/posts/skyrim-mod-pack-117110958) · [Outfit Gallery](https://www.nexusmods.com/skyrimspecialedition/mods/193410) |
| 魔法・UI | [Mysticism](https://www.nexusmods.com/skyrimspecialedition/mods/27839) · [Strange Runes](https://www.nexusmods.com/skyrimspecialedition/mods/19456) · [powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854) · [UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561) |
| 欲情・連携 | [SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502) · [OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454) · [SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/) · [TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/) · [Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/) · [Apropos 2 SE](https://www.loverslab.com/topic/136768-apropos-2-for-sse/) · [Apropos patches](https://www.loverslab.com/files/file/41804-crajjjj-patches-hub/) |
| 身体連携 | [SOS](https://www.loverslab.com/files/file/5355-schlongs-of-skyrim-se/) · [TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) · [FHU](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/) · [SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/) · [Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569) |
| フォロワー・ゲームプレイ | [EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003) · [NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653) · [iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645) · [Alternate Start](https://www.nexusmods.com/skyrimspecialedition/mods/272) |

以下の旧衣装は配布元が未確認のため、リンク先でプラグイン名を検索します。

[Dragon Princess](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) · [Ageha Abyss](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) · [TERA 9DM](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) · [SW Vampire](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) · [WeiLong](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22)

---

## プロジェクトを支援する

PSQ Reburn は完全無料で公開しています。この夜の旅路を気に入っていただけたなら、[Patreon](https://www.patreon.com/c/StoneAS) または [愛発電（Afdian）](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) からのご支援をいただけると大きな励みになります！
