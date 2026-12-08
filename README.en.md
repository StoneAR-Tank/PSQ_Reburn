# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.47-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**Step into Skyrim's night and awaken the succubus bloodline within.**

**PSQ Reburn** is a full succubus gameplay rework for *The Elder Scrolls V: Skyrim Special Edition*. Built upon the classic *PSQ PlayerSuccubusQuest* and years of community translations and compilations, it brings a modernized native backbone, smoother transformations, and multi-framework support.

Shift seamlessly between your mortal guise and succubus form, feed on energy to ascend through ten ranks, and tailor every piece of your nocturnal appearance and attire as you claim Skyrim on your own terms.

---

## Download & Version

**Current Release: `v0.47`** · 👉 **[Download PSQ Reburn on Releases](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)**

- **FOMOD Installer (Recommended):** Best for most players. Install via MO2 and pick your language, interaction framework, Succubus Panel resolution, and optional compatibility patches through the guided wizard.
- **Complete ZIP:** Includes the base files for all framework routes and optional components for advanced users who prefer manual assembly.

> [!NOTE]
> **In-Game Languages:** Choose **Simplified Chinese, Traditional Chinese, English, Japanese, or Korean** during installation. To switch languages later, reinstall the mod in MO2 (replace) and restart the game.

### What's New in v0.47

- **Dedicated Framework Routes:** The FOMOD installer now provides separate paths for **SexLab 1.63**, **SexLab P+**, and **OStim Standalone**.
- **Succubus Panel & Tattoos:** Refined panel display, tattoo rules, and ability settings for smoother everyday use.
- **More Reliable Recovery:** Improved state and appearance restoration when reverting from transformation.

---

## Key Features

- **Drain & Ascend — Ten Ranks of Succubus Progression**  
  Harvest energy through intimate encounters to rise from a fledgling Novice Succubus to a Rank 10 Succubus Goddess. Track your rank, energy reserves, and spell prerequisites across Destruction, Illusion, Alteration, and Restoration right from the **Succubus Panel**.
- **Tailored to Tempt — Deep Transformation Customization**  
  Mix and match your top, boots, gloves, horns, tail, and wings independently. Fine-tune transformed height, bust, and hip proportions directly in the panel, and set PSQ-managed tattoos to reveal themselves only while transformed. Pair with **Body Change NG** to assign distinct body presets and skins to your normal and succubus forms.
- **Grimoire at Your Fingertips — Intuitive Succubus Panel**  
  Skip nested menus: bind hotkeys for Night Vision, Transform / Revert, and FHU digestion straight from the panel, claim potions manually or automatically, and brew succubus juice and venom. Additional fine-grained options remain available in the MCM.
- **Expand Your Night — Modular Gameplay Ecosystem**  
  Enthrall NPCs, summon familiar spirits, call upon a succubus merchant, or toggle the optional satiety mode out of the box. Add flight, TRX futanari options, or custom spell visuals whenever they fit your load order.

📖 **[Succubus Rank & Ability Chart](docs/succubus-ranks.en.md)** (baseline: v0.29)  
📖 **[Succubus Spell & Power Guide](docs/succubus-spells.en.md)** (baseline: v0.32; some abilities and spell-learning flows were updated in later releases)

---

## Requirements

### Core Requirements

- **Base & Native:** *Skyrim Special Edition*, **SKSE64** and **Address Library** matching your exact game version, **SkyUI**, **PapyrusUtil**, and **Heels Sound**.
- **Interaction Framework (Choose One):** **SexLab SE 1.63**, **SexLab P+ 2.19.0**, or **OStim Standalone 7.5.2a** (or compatible release), along with the chosen framework's required animations and prerequisites.
- **Arousal System (Required for arousal features):** A compatible arousal mod such as **SLO Aroused NG** or **OSL Aroused**, plus its requirements.

> [!IMPORTANT]
> `v0.47` ships with built-in C++ native components powering the Succubus Panel, transformation workflow, and standalone outfit hooks. Make sure your **SKSE64** and **Address Library** match your Skyrim SE runtime version.

### Optional Integrations & Add-ons

Standalone outfits, flight, and other optional systems require their respective base mods installed separately. Always check each mod's own version requirements:

| Category | Mods & Notes |
| --- | --- |
| **Bodies & Outfits** | RaceMenu, CBBE 3BA, XPMSSE, BodySlide, plus CBPC or FSMP as required by your outfits. For UBE, use UBE-compatible outfits and patches. |
| **Animations** | Open Animation Replacer (OAR); some standalone animations must be installed separately. |
| **Body & Skin Switching** | **Body Change NG 1.3.8** and its requirements. PSQ includes compatibility files; install Body Change NG itself separately. |
| **Futanari Appearance** | **SOS - TRX - Futanari Addon** and its requirements (feature is unavailable without it). |
| **Flight** | **Wingflight** or **OSYRN** and their requirements; install separately and use their own menus and controls. |
| **Spell Visuals** | **Mysticism 2.4.2** or **Strange Runes 3.7.3** as desired (some effects also require a matching Address Library). |
| **Energy Sense & Thrall Eyes** | **powerofthree's Papyrus Extender** and its requirements. |
| **Apropos 2 Integration** | SexLab / P+ users: select **either** the original Apropos 2 or Patch 1.0023 component to match your installed version. |
| **TDF Integration** | SexLab / P+ users may select the **TDF Enhanced Prostitution** compatibility component (install TDF separately). |
| **Other Integrations** | FHU, SLSO, EFF / NFF, iNeed, Mannaz, and more as needed. |

---

## Installation, Upgrading & Uninstalling

> [!WARNING]
> **Upgrading an Existing Save:** End all active scenes, revert from transformation, and land safely → make a new save → back up both the `.ess` and matching `.skse` files → exit the game before updating.

### Install / Upgrade Steps

1. **Install Prerequisites:** Set up the core requirements plus any standalone outfits or optional mods you plan to use.
2. **Install via MO2:** Install `v0.47` and **disable older PSQ versions and legacy cumulative patches**. In the FOMOD wizard, choose your language, framework (SexLab 1.63 / SexLab P+ / OStim), Succubus Panel layout, and outfit projects.
3. **Enable Plugins:** Ensure the bundled `PSQ External Resume.esp` is enabled. If installing manually from the Complete ZIP, follow the manual installation guide inside the archive.
4. **Build Outfits & Verify:** Install your chosen original outfits and build the matching PSQ outfits in BodySlide using your body preset — **enable `Build Morphs` if you use body switching**. Launch the game and verify detection on the PSQ MCM Compatibility page.

### Safe Uninstallation

Before uninstalling, exit transformation and any active scenes, retrieve items from your personal storage, and run **Uninstall Preparation** on the MCM Toggle page. Keep a pre-cleanup backup save just in case.

---

## Standalone Outfit Downloads

PSQ Reburn already includes the **Hiroshi / X Succubus** transformation assets. The standalone outfits below are entirely optional — pick only the ones you want (some pages require an account or adult-content settings):

| Outfit | Download Page | Installation Note |
| --- | --- | --- |
| **DX Succubus** | [Original SE](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | Original provides base assets; install the CBBE or UBE conversion as instructed on its page. |
| **Helena Succubus** | [Outfit Page](https://rektas.wixsite.com/website/post/helena-succubus) | Download the SE version matching your body. |
| **SucubusSister Shinano** | [lilyrim's Release Page](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | Follow the page's body and physics prerequisites. |
| **TERA Succubus Armor (Harry TERA)** | [Author's Page](https://www.patreon.com/posts/tera-succubus-18130754) · [SE Port](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | Follow the page's installation instructions and prerequisites. |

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
