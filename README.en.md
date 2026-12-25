# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.51-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**Step into Skyrim's night and awaken the succubus bloodline within.**

**PSQ Reburn** is a full succubus gameplay rework for *The Elder Scrolls V: Skyrim Special Edition*. Built upon the classic *PSQ PlayerSuccubusQuest* and years of community translations and compilations, it brings a modernized native backbone, smoother transformations, and multi-framework support.

Shift seamlessly between your mortal guise and succubus form, feed on energy to ascend through ten ranks, and tailor every piece of your nocturnal appearance and attire as you claim Skyrim on your own terms.

---

## Download & Version

**Current Release: `v0.51`** · 👉 **[Download PSQ Reburn on Releases](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.51)**

- **FOMOD Installer (Recommended):** Best for most players. Install via MO2 and pick your language, interaction framework, Succubus Panel resolution, and optional compatibility patches through the guided wizard.
- **Complete ZIP:** Includes the base files for all framework routes and optional components for advanced users who prefer manual assembly.

> [!NOTE]
> **In-Game Languages:** Choose **Simplified Chinese, Traditional Chinese, English, Japanese, or Korean** during installation. To switch languages later, reinstall the mod in MO2 (replace) and restart the game.

### What's New in v0.51

- Audio and form recovery are built into the master. Save separately in human form before upgrading. Old saves may report three missing plugins. Disable old standalone R1, R2, panel and sound patches. Choose Replace when upgrading.
- Learning a spell, concentrating a potion, upgrading a tattoo and absorbing a dragon soul each have a distinct sound.
- If no usable BODYTRI is available, transformation skips the intermediate steps and applies your chosen body preset directly.

---

## Key Features

- **Drain & Ascend — Ten Ranks of Succubus Progression**  
  Harvest energy through intimate encounters to rise from a fledgling Novice Succubus to a Rank 10 Succubus Goddess. Scene drain scales with rank, with panel controls for drain efficiency and lethal-drain protection for lovers, spouses, and thralls. Track your rank, energy reserves, and learn spells across Destruction, Illusion, Alteration, and Restoration straight from the **Succubus Panel**.
- **Tailored to Tempt — Deep Transformation Customization**  
  Mix and match your top, boots, gloves, horns, tail, and wings independently. Fine-tune transformed height, bust, and hip proportions directly in the panel, and set PSQ-managed tattoos to reveal themselves only while transformed. Pair with **Body Change NG** to assign distinct body presets and skins to your normal and succubus forms.
- **Grimoire at Your Fingertips — Intuitive Succubus Panel**  
  Skip nested menus: bind hotkeys for Night Vision, Transform / Revert, and FHU digestion straight from the panel, claim potions manually or automatically, and brew succubus juice and venom. Additional fine-grained options remain available in the MCM.
- **Expand Your Night — Modular Gameplay Ecosystem**  
  Enthrall NPCs, summon familiar spirits, call upon a succubus merchant, or toggle the optional satiety mode out of the box. Add flight, TRX futanari options, custom hairs/heart eyes, or spell visuals whenever they fit your load order.

📖 **[Succubus Rank & Ability Progression Chart (v0.48)](docs/succubus-ranks.en.md)**  
📖 **[Succubus Spell & Power Guide (v0.48)](docs/succubus-spells.en.md)**

---

## Requirements & Integrations

### Core Requirements

Install versions matching your exact *Skyrim Special Edition* (SE / AE) runtime:

| Category | Required Mods | Role & Notes |
| --- | --- | --- |
| **Game & Native Runtime** | **[SKSE64](https://skse.silverlock.org/)** + **[Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)** | Required by the bundled `v0.51` C++ native DLLs powering the Succubus Panel, transformation pipeline, and standalone outfit hooks. |
| **UI & Scripting** | **[SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604)** + **[PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048)** | Provides the MCM, panel script bridge, and persistent data storage (also required by uninstall cleanup). |
| **Footwear Audio** | **[Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502)** | Audio prerequisite for transformed boots and heeled outfits. |
| **Interaction Framework (Choose One)** | **[SexLab SE 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/)** / **[SexLab P+ 2.19.0](https://www.loverslab.com/files/file/25318-sexlab-p/)** / **[OStim Standalone 7.5.2a](https://www.nexusmods.com/skyrimspecialedition/mods/98163)** (or compatible) | Drives core drain encounters; pick **one** route in FOMOD and install that framework's animations and prerequisites separately. |
| **Arousal System** | **[SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502)** or **[OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454)** (and requirements) | Required when using arousal-scaled drain, Desire Poison / Allure, and other arousal features. |

### Optional Add-ons & Integrations

Standalone outfits, flight, and ecosystem integrations require their own base mods installed separately and activate automatically when detected (check each mod's page for version requirements):

| Category | Compatible Mods | Detailed Notes & Setup Tips |
| --- | --- | --- |
| **Body, Skeleton & Physics** | **[RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080)**, **[CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174)** (or **[UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989)**), **[XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988)**, **[BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201)**, **[CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224)** / **[FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339)** | Foundation for transformation outfits, RaceMenu tattoo overlays, and physics. For **UBE**, install UBE + matching skin/presets and select the UBE outfit option in FOMOD. |
| **Animations & Behavior** | **[Open Animation Replacer (OAR)](https://www.nexusmods.com/skyrimspecialedition/mods/92109)**, **[Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033)** / **[Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232)** | Required for transformation and framework animations; standalone animation packs (e.g. kiss packs) must be installed separately and generated via your behavior engine. |
| **Dual-Form Body & Skin** | **[Body Change NG 1.3.8](https://github.com/compilecraftworks/Body-Change-NG)** (and requirements) | Assign separate body presets and skins to normal and succubus forms. PSQ includes the `1.3.8.1 / API4` interface bridge — install Body Change NG separately and let PSQ override it. Requires matching RaceMenu, Address Library, `iBodyMorphMode = 0`, and bodies/outfits built with `Zeroed Sliders` + **Build Morphs**. |
| **Transformed Hair & Eyes** | **[BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749)**, **[Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007)** | Adds transformed hairstyle switching and heart-eye materials (shared by player transformation and thrall eyes; thrall eyes also require Papyrus Extender). |
| **Wings & Horns** | **[Animated Wings Ultimate (AWU)](https://www.nexusmods.com/skyrimspecialedition/mods/34571)**, **[Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/)** (`DPstylehorn.esp`) | AWU adds 80+ animated wing choices; Pei Style Horns adds extra full/broken demon horn options. |
| **Flight** | **[Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587)** or **[OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155)** (and requirements) | Install separately and use its own menu/controls. Place **below PSQ Reburn** in MO2's left pane so its `Wingflight.dll` overrides PSQ's compatibility bridge. |
| **Futanari Appearance** | **[SOS - TRX - Futanari Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455)** (and requirements) | Female characters only; unavailable if not installed. UBE characters use UBE's own body attachments. |
| **Spell Visuals** | **[Mysticism 2.4.2](https://www.nexusmods.com/skyrimspecialedition/mods/27839)**, **[Strange Runes 3.7.3](https://www.nexusmods.com/skyrimspecialedition/mods/19456)** | Install as desired and select the matching FOMOD compatibility patch for custom elemental visuals and runes (some effects also require a matching Address Library). |
| **Sensing & UI Helpers** | **[powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854)**, **[UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561)** | Papyrus Extender is required for **Energy Sense** and **Thrall Eyes**; UIExtensions is required by legacy popup menus. |
| **Apropos 2 Injury Repair** | **[Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/)** (Original / Patch 1.0023) | SexLab / P+ only; pick **one** matching component in FOMOD. With `Patch 1.0023`, mending injuries also clears injury-induced body morphs. |
| **TDF Integration** | **[TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/)** | SexLab / P+ only; optional FOMOD component optimizes TDF background scanning when TDF is installed. |
| **Inflation & Fertility** | **[FHU (Fill Her Up)](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/)**, **[SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/)**, **[Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569)** | FHU supports transferring reserves to PSQ for automatic or hotkey digestion; SLIF unifies inflation morphs; Fertility Mode integrates read-only public status. |
| **Other Ecosystem Mods** | **[SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/)**, **[EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003)** / **[NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653)**, **[iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645)**, **[Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219)**, **[GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103)**, **[Alternate Start (LAL)](https://www.nexusmods.com/skyrimspecialedition/mods/272)** | Mannaz adds racial trait absorption support; GT Softbody preserves slot 59/60 helper gear; LAL pauses drain/transformation during character creation and the starting cell. |

---

## Installation, Upgrading & Uninstalling

> [!WARNING]
> **Upgrading an Existing Save:** End all active scenes, revert from transformation, and land safely → make a new save → back up both the `.ess` and matching `.skse` files → exit the game before updating.

### Install / Upgrade Steps

1. **Install Prerequisites:** Set up the core requirements plus any standalone outfits or optional mods you plan to use.
2. **Install via MO2:** Install `v0.51` and **disable older PSQ versions and legacy cumulative patches**. In the FOMOD wizard, choose your language, framework (SexLab 1.63 / SexLab P+ / OStim), Succubus Panel layout, and outfit projects.
3. **Enable Plugins:** Ensure the bundled `PSQ PlayerSuccubusQuest.esm` is enabled. If installing manually from the Complete ZIP, follow the manual installation guide inside the archive.
4. **Build Outfits & Verify:** Install your chosen original outfits and build the matching PSQ outfits in BodySlide using your body preset — **enable `Build Morphs` if you use body switching**. Launch the game and verify detection on the PSQ MCM Compatibility page.

### Safe Uninstallation

Before uninstalling, exit transformation and any active scenes, retrieve items from your personal storage, and run **Uninstall Preparation** on the MCM Toggle page. Keep a pre-cleanup backup save just in case.

---

## Standalone Outfit Downloads

PSQ Reburn already includes the **[Hiroshi / X Succubus](https://arca.live/b/tullius/90058800)** transformation assets (no extra download needed). All external outfits below are optional — install only the ones you want (some pages require an account or adult-content settings):

### Outfits with Public Original Pages

| Outfit | Download Page | Installation Note |
| --- | --- | --- |
| **DX Succubus** | [Original SE](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | Original provides base assets; install the CBBE or UBE conversion as instructed on its page. |
| **Helena Succubus** | [Outfit Page](https://rektas.wixsite.com/website/post/helena-succubus) | Download the SE version matching your body. |
| **SucubusSister Shinano** | [lilyrim's Release Page](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | Follow the page's body and physics prerequisites. |
| **TERA Succubus Armor (Harry TERA)** | [Author's Page](https://www.patreon.com/posts/tera-succubus-18130754) · [SE Port](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | Follow the page's installation instructions and prerequisites. |

### Other Supported Outfits

The following outfits are also supported as PSQ transformation sets:

- **[Dragon Princess](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L47)** · [Search](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) `BBP_Dragon_Princess.esp`
- **[Ageha Abyss](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L70)** · [Search](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) `C5Kev's Ageha Abyss Armor.esp`
- **[TERA Succubus 2 (TERA 9DM)](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L93)** · [Search](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) `TR9DmRxSS_HR.esp`
- **[SW Vampire](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L138)** · [Search](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) `(SSE) SW vampire.esp`
- **[WeiLong](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/WeiLong.inc#L6)** · [Search](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22) `WeiLong.esp`

After installing an outfit, confirm recognition in the PSQ MCM Compatibility page and build the corresponding PSQ outfit in BodySlide with **Build Morphs** checked.

---

## Recommended MO2 Load Order

Arrange the **left pane** from top to bottom (when files conflict, the lower mod wins):

1. Core requirements, body mesh, skeleton, and physics
2. Your chosen framework (SexLab / P+ / OStim), animation packs, and arousal mod
3. Body Change NG, TRX, and standalone original outfits
4. **PSQ Reburn** (so PSQ compatibility files override the matching originals)
5. Current-version dedicated patches and freshly built BodySlide output
6. **Wingflight or OSYRN** (if used, place below PSQ so its `Wingflight.dll` overrides PSQ's compatibility bridge)

In the **right pane**, enable only plugins corresponding to your installed options and check for missing masters. Use MO2's Conflicts tab to confirm which files take precedence.

---

## Credits

- **ojanen** — creator of the original [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/).
- **Authors and contributors of earlier Chinese PSQ translations and compilations** — thank you for building the foundation.
- **零式** — early Chinese translation of PSQ.
- **[Gunslicer · Patreon](https://www.patreon.com/Gunslicer)** — PSQ dual casting and destruction jump animations · [Destruction](https://www.patreon.com/Gunslicer/posts/destruction-74472339)
- **[meppel](https://www.nexusmods.com/skyrimspecialedition/mods/69697)** — Immersive Lap Sitting (animations by i77 and [Billyy](https://www.loverslab.com/files/file/3999-billyys-slal-animations/))
- **[YY](https://www.nexusmods.com/skyrimspecialedition/mods/28463)** — YY Anim Replacer · Lovely Shout.
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) authors and contributors** — dual-form body and skin switching framework.
- **[TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) authors and contributors** — futanari equipment and texture assets.
- **Creators of all outfits, animations, meshes, textures, sounds, frameworks, and compatible mods** — thank you for your craft.
- **[yuboge](https://github.com/yuboge) & [DouerGan](https://github.com/DouerGan)** — thank you for bug reports, technical analysis, and fix suggestions, alongside every player who reports issues and helps improve the mod.
- **StoneAR-Tank** — rework, integration, and release of PSQ Reburn (evolution markings designed with AI assistance).

*All rights and licenses for third-party assets belong to their respective creators.*

### Mod and asset links

This list includes optional integrations. Install only the requirements for your setup. Some pages require sign-in or adult content enabled.

| Category | Projects and releases |
| --- | --- |
| Runtime | [SKSE64](https://skse.silverlock.org/) · [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444) · [SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604) · [PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048) · [Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502) · [Mod Organizer 2](https://www.nexusmods.com/skyrimspecialedition/mods/6194) |
| Frameworks | [SexLab SE](https://www.loverslab.com/files/file/20058-sexlab-se-sex-animation-framework-v166b-01182024/) · [SexLab 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/) · [SexLab P+](https://www.loverslab.com/files/file/25318-sexlab-p/) · [SexLab P+ Docs](https://slp-community.github.io/SexLab-Wiki/slp/installation/) · [OStim Standalone](https://www.nexusmods.com/skyrimspecialedition/mods/98163) |
| Animations | [Open Animation Replacer](https://www.nexusmods.com/skyrimspecialedition/mods/92109) · [Behavior Data Injector](https://www.nexusmods.com/skyrimspecialedition/mods/78146) · [Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033) · [Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232) · [YY Lovely Shout](https://www.nexusmods.com/skyrimspecialedition/mods/28463) · [Immersive Lap Sitting](https://www.nexusmods.com/skyrimspecialedition/mods/69697) |
| Body and skin | [Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) · [OBody NG](https://www.nexusmods.com/skyrimspecialedition/mods/77016) · [OSkin NG](https://www.nexusmods.com/skyrimspecialedition/mods/199146) · [RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080) · [BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/198) · [CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989) · [BHUNP](https://www.nexusmods.com/skyrimspecialedition/mods/31126) · [HIMBO](https://www.nexusmods.com/skyrimspecialedition/mods/46311) |
| Skeleton and physics | [XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988) · [CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224) · [FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339) · [GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103) |
| Appearance and races | [BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749) · [Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007) · [Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/) · [Daedra Seducers Redux](https://www.nexusmods.com/skyrimspecialedition/mods/117278) · [RaceCompatibility](https://www.nexusmods.com/skyrimspecialedition/mods/2853) · [Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219) · [SlaveTats](https://www.loverslab.com/files/file/619-slavetats/) |
| Wings and flight | [Animated Wings Ultimate](https://www.nexusmods.com/skyrimspecialedition/mods/34571) · [Animated Fairy Wings](https://www.nexusmods.com/skyrimspecialedition/mods/5942) · [Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587) · [OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155) |
| Outfits | [X Succubus Set](https://arca.live/b/tullius/90058800) · [DX Succubus](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [Helena Succubus](https://rektas.wixsite.com/website/post/helena-succubus) · [SucubusSister Shinano](https://www.patreon.com/u11199437/posts/free-shinano-117275572) · [TERA Succubus Armor](https://www.patreon.com/posts/tera-succubus-18130754) · [Cosplay Pack](https://www.patreon.com/Caenarvon/posts/skyrim-mod-pack-117110958) · [Outfit Gallery](https://www.nexusmods.com/skyrimspecialedition/mods/193410) |
| Magic and interface | [Mysticism](https://www.nexusmods.com/skyrimspecialedition/mods/27839) · [Strange Runes](https://www.nexusmods.com/skyrimspecialedition/mods/19456) · [powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854) · [UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561) |
| Arousal and interaction | [SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502) · [OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454) · [SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/) · [TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/) · [Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/) · [Apropos 2 SE](https://www.loverslab.com/topic/136768-apropos-2-for-sse/) · [Apropos patches](https://www.loverslab.com/files/file/41804-crajjjj-patches-hub/) |
| Body integrations | [SOS](https://www.loverslab.com/files/file/5355-schlongs-of-skyrim-se/) · [TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) · [FHU](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/) · [SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/) · [Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569) |
| Followers and gameplay | [EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003) · [NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653) · [iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645) · [Alternate Start](https://www.nexusmods.com/skyrimspecialedition/mods/272) |

The original posts for these older outfits are unconfirmed. Links search by plugin filename.

[Dragon Princess](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) · [Ageha Abyss](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) · [TERA 9DM](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) · [SW Vampire](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) · [WeiLong](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22)

---

## Support the Project

PSQ Reburn is released completely free of charge. If you enjoy this journey into the night, consider supporting development on [Patreon](https://www.patreon.com/c/StoneAS) or [Afdian](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) — thank you!
