# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.47-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**スカイリムの闇夜へ踏み出し、血脈に眠るサキュバスの力を呼び覚まそう。**

**PSQ Reburn** は『The Elder Scrolls V: Skyrim Special Edition』向けのサキュバスシステム全面リワーク MOD です。名作 *PSQ PlayerSuccubusQuest* と歴代の翻訳・統合版の系譜を受け継ぎつつ、ネイティブ基盤、変身体験、マルチフレームワーク対応を一新しました。

人の姿とサキュバスの真の姿を自在に切り替え、エネルギーを吸収して成長し、あなた好みの夜の装いを組み合わせてスカイリムを謳歌できます。

---

## ダウンロードとバージョン

**最新バージョン：`v0.47`** · 👉 **[Releases ページから PSQ Reburn をダウンロード](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)**

- **FOMOD インストーラー（推奨）**：ほとんどのプレイヤーにおすすめです。MO2 のウィザードから言語、フレームワーク、サキュバスパネル解像度、各種互換パッチを選択できます。
- **完全版 ZIP**：全ルートの基本ファイルと任意コンポーネントを収録。手動でファイル構成を管理したい上級者向けです。

> [!NOTE]
> **多言語対応**：インストール時に **简体中文・繁體中文・English・日本語・한국어** から選択できます。後から言語を切り替える場合は、MO2 で再インストール（置換）し、ゲームを再起動してください。

### v0.47 の主な更新点

- **3 フレームワーク独立ルート**：FOMOD インストーラーで **SexLab 1.63**・**SexLab P+**・**OStim Standalone** をそれぞれ独立選択できるようになりました。
- **サキュバスパネルとタトゥー調整**：パネル表示、タトゥー設定、能力設定を見直し、日常操作をさらに快適に。
- **変身復帰の安定化**：変身解除時のステータス・外見復帰処理を改善しました。

---

## 主な特徴

- **吸収と覚醒：10 段階のサキュバス成長システム**  
  インタラクションを通じてエネルギーを吸収し、最大ランク 10「サキュバス女神」まで成長。専用の**サキュバスパネル**から成長状況やエネルギー残量、破壊・幻惑・変性・回復の 4 学派魔法の習得条件を一目で確認できます。
- **変幻自在の装い：高自由度の変身カスタマイズ**  
  トップス、ブーツ、グローブ、角、尻尾、翼を部位ごとに個別選択して自由にコーディネート可能。パネル内で身長・バスト・ヒップ比率も調整でき、PSQ 管理のタトゥーを「変身時のみ表示」にすることもできます。**Body Change NG** を併用すれば、通常形態と変身形態で別々の体型・スキンを設定可能です。
- **手元の魔導書：直感的なサキュバスパネル**  
  煩雑なメニュー操作を減らし、暗視・変身／解除・FHU 消化のホットキーをパネルから直接登録可能。ポーションの手動／自動受け取りやサキュバスジュース・毒液の調合にも対応します（その他の細かな設定は MCM で調整可能）。
- **好みの夜を拡張：多彩なオプション連携**  
  眷属化、使い魔契約、サキュバス商人、任意の満腹モードを本体に収録。飛行 MOD、TRX ふたなり外見、魔法エフェクト強化などもプレイスタイルに合わせて自由に追加できます。

📖 **[サキュバスのランクと能力一覧](docs/succubus-ranks.ja.md)**（基準版：v0.29）  
📖 **[サキュバス魔法・能力ガイド](docs/succubus-spells.ja.md)**（基準版：v0.32・一部能力や習得方式は以降の版で調整済み）

---

## 前提 MOD

### 必須環境

- **ゲームと基盤**：Skyrim SE、ゲームバージョンに一致する **SKSE64** および **Address Library**、**SkyUI**、**PapyrusUtil**、**Heels Sound**。
- **インタラクションフレームワーク（いずれか 1 つ）**：**SexLab SE 1.63**、**SexLab P+ 2.19.0**、または **OStim Standalone 7.5.2a**（および互換版）。選択したフレームワークのアニメーションと前提 MOD も別途導入してください。
- **欲情システム（欲情関連機能を使う場合に必須）**：**SLO Aroused NG** や **OSL Aroused** などの対応欲情 MOD とその前提。

> [!IMPORTANT]
> `v0.47` にはサキュバスパネル・変身処理・独立衣装連携を支える C++ ネイティブ DLL が同梱されています。必ずご使用のゲームバージョンに一致する **SKSE64** と **Address Library** を導入してください。

### 必要に応じて導入（任意拡張・連携）

独立衣装・飛行などの拡張機能は各 MOD 本体を別途導入する必要があります。各配布ページのバージョン要件もあわせてご確認ください：

| カテゴリ | 対応 MOD と補足 |
| --- | --- |
| **体型と衣装** | RaceMenu、CBBE 3BA、XPMSSE、BodySlide、および衣装が要求する CBPC または FSMP。UBE 使用時は UBE 対応衣装・パッチを選択してください。 |
| **アニメーション** | Open Animation Replacer（OAR）。一部の独立アニメーションは別途導入が必要です。 |
| **体型・スキン切替** | **Body Change NG 1.3.8** とその前提。PSQ に互換ファイルを同梱していますが、本体は別途導入してください。 |
| **ふたなり外見** | **SOS - TRX - Futanari Addon** とその前提（未導入時は機能無効）。 |
| **飛行** | **Wingflight** または **OSYRN** とその前提。別途導入し、各 MOD 側のメニューと操作を使用します。 |
| **魔法エフェクト互換** | 必要に応じて **Mysticism 2.4.2** または **Strange Runes 3.7.3**（一部エフェクトも対応版の Address Library が必要）。 |
| **エネルギー感知・眷属の瞳** | **powerofthree's Papyrus Extender** とその前提。 |
| **Apropos 2 連携** | SexLab / P+ ユーザーは導入版に合わせて「オリジナル版」または「Patch 1.0023」の互換コンポーネントを**択一**で選択してください。 |
| **TDF 連携** | SexLab / P+ ユーザー向けに **TDF Enhanced Prostitution** 互換コンポーネントを用意（TDF 本体は別途導入）。 |
| **その他連携** | FHU、SLSO、EFF／NFF、iNeed、Mannaz などを必要に応じて導入。 |

---

## インストール・アップグレード・アンインストール

> [!WARNING]
> **既存セーブからの更新前に必ずバックアップ**：ゲーム内でシーンを終了し、変身を解除して着地 → 新規セーブ作成 → 該当セーブの `.ess` と対になる `.skse` をバックアップ → ゲーム終了の順で行ってください。

### インストール・更新手順

1. **前提を準備**：必須環境と使いたい独立衣装・拡張 MOD を導入します。
2. **MO2 で導入**：`v0.47` をインストールし、**旧版 PSQ と旧累積パッチを無効化**してください。FOMOD で言語、フレームワーク（SexLab 1.63 / SexLab P+ / OStim）、パネル解像度、衣装プロジェクトを選択します。
3. **プラグイン有効化**：同梱の `PSQ External Resume.esp` を有効化してください（完全版 ZIP による手動導入はアーカイブ内の手順を参照）。
4. **BodySlide ビルドと確認**：導入した独立衣装に対応する PSQ 衣装を BodySlide で自身の体型プリセットに合わせてビルドします。**体型切替を使う場合は必ず `Build Morphs` にチェック**を入れてください。起動後、PSQ の MCM 互換ページで認識状況を確認します。

### 安全なアンインストール

アンインストール前に変身とシーンを終了し、個人収納からアイテムを取り出した上で、MCM の「スイッチ」ページから**アンインストール準備**を実行してください。念のためクリーンアップ前のセーブを残しておくことをおすすめします。

---

## 変身衣装のダウンロード

PSQ 本体には **Hiroshi／X サキュバス** の変身リソースが最初から含まれています。以下の独立衣装はお好みで選んで導入してください（一部ページはログインや成人向け表示設定が必要です）：

| 衣装名 | 配布ページ | 導入メモ |
| --- | --- | --- |
| **DX Succubus** | [SE オリジナル](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 版](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | オリジナルが基礎リソースを提供。CBBE / UBE ユーザーは各ページの案内に沿って体型版を導入してください。 |
| **Helena Succubus** | [配布ページ](https://rektas.wixsite.com/website/post/helena-succubus) | 使用体型に合う SE 版を選択してください。 |
| **SucubusSister Shinano** | [lilyrim 配布ページ](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | ページの体型・物理前提に従って導入してください。 |
| **TERA Succubus Armor（Harry TERA）** | [作者ページ](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 移植ページ](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | ページの導入手順と前提に従ってください。 |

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
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 作者・貢献者の皆様** — 形態別体型・スキン切替基盤。
- **TRX Futanari SOS Addon 作者・貢献者の皆様** — ふたなり装備・テクスチャリソース。
- **衣装・アニメーション・メッシュ・テクスチャ・サウンド・フレームワークおよび各種互換 MOD の制作者の皆様** — 素晴らしい作品に感謝いたします。
- **[yuboge](https://github.com/yuboge) および [DouerGan](https://github.com/DouerGan)** — 不具合報告、分析、修正提案に心より感謝いたします。また、フィードバックを寄せてくださるすべてのプレイヤーに感謝します。
- **StoneAR-Tank** — PSQ Reburn のリワーク・統合・リリース担当（進化紋様は AI 支援によりデザイン）。

*各リソースの権利およびライセンスはそれぞれの原作者に帰属します。*

---

## プロジェクトを支援する

PSQ Reburn は完全無料で公開しています。この夜の旅路を気に入っていただけたなら、[Patreon](https://www.patreon.com/c/StoneAS) または [愛発電（Afdian）](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) からのご支援をいただけると大きな励みになります！
