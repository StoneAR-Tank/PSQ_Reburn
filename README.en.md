# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.5-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**Step into Skyrim's night and awaken the succubus bloodline within.**

**PSQ Reburn** is a full succubus gameplay rework for *The Elder Scrolls V: Skyrim Special Edition*. Built upon the classic *PSQ PlayerSuccubusQuest* and years of community translations and compilations, it brings a modernized native backbone, smoother transformations, and multi-framework support.

Shift seamlessly between your mortal guise and succubus form, feed on energy to ascend through ten ranks, and tailor every piece of your nocturnal appearance and attire as you claim Skyrim on your own terms.

---

## Download & Version

**Current Release: `v0.5`** · 👉 **[Download PSQ Reburn on Releases](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.5)**

- **FOMOD Installer (Recommended):** Best for most players. Install via MO2 and pick your language, interaction framework, Succubus Panel resolution, and optional compatibility patches through the guided wizard.
- **Complete ZIP:** Includes the base files for all framework routes and optional components for advanced users who prefer manual assembly.

> [!NOTE]
> **In-Game Languages:** Choose **Simplified Chinese, Traditional Chinese, English, Japanese, or Korean** during installation. To switch languages later, reinstall the mod in MO2 (replace) and restart the game.

### What's New in v0.5

- For the full ritual, transform manually on the ground in third person. The old outfit shatters into light. Rays follow the descending seal to each body part. On return, the seal rises as the character folds her arms into prayer and lands. Combat, flight, scenes and automatic recovery use the safe path.
- Select WeiLong chest pieces, gloves and boots alongside other outfits. Look for dragon horns under Demon Horns. Compatible head accessories can be combined. The extra rose pattern has been removed. All ten rank patterns remain.
- Enable PSQ Rose Coronation.esp and PSQ Menu Sounds.esp. Disable old standalone R1, R2, panel and sound patches. Choose Replace when upgrading.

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
| **Game & Native Runtime** | **SKSE64** + **Address Library for SKSE Plugins** | Required by the bundled `v0.5` C++ native DLLs powering the Succubus Panel, transformation pipeline, and standalone outfit hooks. |
| **UI & Scripting** | **SkyUI** + **PapyrusUtil** | Provides the MCM, panel script bridge, and persistent data storage (also required by uninstall cleanup). |
| **Footwear Audio** | **Heels Sound** | Audio prerequisite for transformed boots and heeled outfits. |
| **Interaction Framework (Choose One)** | **SexLab SE 1.63** / **SexLab P+ 2.19.0** / **OStim Standalone 7.5.2a** (or compatible) | Drives core drain encounters; pick **one** route in FOMOD and install that framework's animations and prerequisites separately. |
| **Arousal System** | **SLO Aroused NG** or **OSL Aroused** (and requirements) | Required when using arousal-scaled drain, Desire Poison / Allure, and other arousal features. |

### Optional Add-ons & Integrations

Standalone outfits, flight, and ecosystem integrations require their own base mods installed separately and activate automatically when detected (check each mod's page for version requirements):

| Category | Compatible Mods | Detailed Notes & Setup Tips |
| --- | --- | --- |
| **Body, Skeleton & Physics** | **RaceMenu**, **CBBE 3BA** (or **UBE**), **XPMSSE**, **BodySlide**, **CBPC / FSMP** | Foundation for transformation outfits, RaceMenu tattoo overlays, and physics. For **UBE**, install UBE + matching skin/presets and select the UBE outfit option in FOMOD. |
| **Animations & Behavior** | **Open Animation Replacer (OAR)**, **Nemesis / Pandora** | Required for transformation and framework animations; standalone animation packs (e.g. kiss packs) must be installed separately and generated via your behavior engine. |
| **Dual-Form Body & Skin** | **Body Change NG 1.3.8** (and requirements) | Assign separate body presets and skins to normal and succubus forms. PSQ includes the `1.3.8.1 / API4` interface bridge — install Body Change NG separately and let PSQ override it. Requires matching RaceMenu, Address Library, `iBodyMorphMode = 0`, and bodies/outfits built with `Zeroed Sliders` + **Build Morphs**. |
| **Transformed Hair & Eyes** | **BDOR Hairstyles**, **Tullius Eyes** | Adds transformed hairstyle switching and heart-eye materials (shared by player transformation and thrall eyes; thrall eyes also require Papyrus Extender). |
| **Wings & Horns** | **Animated Wings Ultimate (AWU)**, **Pei Style Horns** (`DPstylehorn.esp`) | AWU adds 80+ animated wing choices; Pei Style Horns adds extra full/broken demon horn options. |
| **Flight** | **Wingflight** or **OSYRN** (and requirements) | Install separately and use its own menu/controls. Place **below PSQ Reburn** in MO2's left pane so its `Wingflight.dll` overrides PSQ's compatibility bridge. |
| **Futanari Appearance** | **SOS - TRX - Futanari Addon** (and requirements) | Female characters only; unavailable if not installed. UBE characters use UBE's own body attachments. |
| **Spell Visuals** | **Mysticism 2.4.2**, **Strange Runes 3.7.3** | Install as desired and select the matching FOMOD compatibility patch for custom elemental visuals and runes (some effects also require a matching Address Library). |
| **Sensing & UI Helpers** | **powerofthree's Papyrus Extender**, **UIExtensions** | Papyrus Extender is required for **Energy Sense** and **Thrall Eyes**; UIExtensions is required by legacy popup menus. |
| **Apropos 2 Injury Repair** | **Apropos 2** (Original / Patch 1.0023) | SexLab / P+ only; pick **one** matching component in FOMOD. With `Patch 1.0023`, mending injuries also clears injury-induced body morphs. |
| **TDF Integration** | **TDF Enhanced Prostitution** | SexLab / P+ only; optional FOMOD component optimizes TDF background scanning when TDF is installed. |
| **Inflation & Fertility** | **FHU (Fill Her Up)**, **SLIF**, **Fertility Mode Reloaded** | FHU supports transferring reserves to PSQ for automatic or hotkey digestion; SLIF unifies inflation morphs; Fertility Mode integrates read-only public status. |
| **Other Ecosystem Mods** | **SLSO**, **EFF / NFF**, **iNeed**, **Mannaz**, **GT Softbody**, **Alternate Start (LAL)** | Mannaz adds racial trait absorption support; GT Softbody preserves slot 59/60 helper gear; LAL pauses drain/transformation during character creation and the starting cell. |

---

## Installation, Upgrading & Uninstalling

> [!WARNING]
> **Upgrading an Existing Save:** End all active scenes, revert from transformation, and land safely → make a new save → back up both the `.ess` and matching `.skse` files → exit the game before updating.

### Install / Upgrade Steps

1. **Install Prerequisites:** Set up the core requirements plus any standalone outfits or optional mods you plan to use.
2. **Install via MO2:** Install `v0.5` and **disable older PSQ versions and legacy cumulative patches**. In the FOMOD wizard, choose your language, framework (SexLab 1.63 / SexLab P+ / OStim), Succubus Panel layout, and outfit projects.
3. **Enable Plugins:** Ensure the bundled `PSQ External Resume.esp` is enabled. If installing manually from the Complete ZIP, follow the manual installation guide inside the archive.
4. **Build Outfits & Verify:** Install your chosen original outfits and build the matching PSQ outfits in BodySlide using your body preset — **enable `Build Morphs` if you use body switching**. Launch the game and verify detection on the PSQ MCM Compatibility page.

### Safe Uninstallation

Before uninstalling, exit transformation and any active scenes, retrieve items from your personal storage, and run **Uninstall Preparation** on the MCM Toggle page. Keep a pre-cleanup backup save just in case.

---

## Standalone Outfit Downloads

PSQ Reburn already includes the **Hiroshi / X Succubus** transformation assets (no extra download needed). All external outfits below are optional — install only the ones you want (some pages require an account or adult-content settings):

### Outfits with Public Original Pages

| Outfit | Download Page | Installation Note |
| --- | --- | --- |
| **DX Succubus** | [Original SE](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | Original provides base assets; install the CBBE or UBE conversion as instructed on its page. |
| **Helena Succubus** | [Outfit Page](https://rektas.wixsite.com/website/post/helena-succubus) | Download the SE version matching your body. |
| **SucubusSister Shinano** | [lilyrim's Release Page](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | Follow the page's body and physics prerequisites. |
| **TERA Succubus Armor (Harry TERA)** | [Author's Page](https://www.patreon.com/posts/tera-succubus-18130754) · [SE Port](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | Follow the page's installation instructions and prerequisites. |

### Other Supported Outfits

The following outfits are also supported as PSQ transformation sets:

- **Dragon Princess**
- **Ageha Abyss**
- **TERA Succubus 2 (TERA 9DM)**
- **SW Vampire**
- **WeiLong**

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
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) authors and contributors** — dual-form body and skin switching framework.
- **TRX Futanari SOS Addon authors and contributors** — futanari equipment and texture assets.
- **Creators of all outfits, animations, meshes, textures, sounds, frameworks, and compatible mods** — thank you for your craft.
- **[yuboge](https://github.com/yuboge) & [DouerGan](https://github.com/DouerGan)** — thank you for bug reports, technical analysis, and fix suggestions, alongside every player who reports issues and helps improve the mod.
- **StoneAR-Tank** — rework, integration, and release of PSQ Reburn (evolution markings designed with AI assistance).

*All rights and licenses for third-party assets belong to their respective creators.*

---

## Support the Project

PSQ Reburn is released completely free of charge. If you enjoy this journey into the night, consider supporting development on [Patreon](https://www.patreon.com/c/StoneAS) or [Afdian](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) — thank you!
