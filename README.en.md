# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

PSQ Reburn is a succubus gameplay mod for *The Elder Scrolls V: Skyrim Special Edition*. It builds on PSQ PlayerSuccubusQuest and existing Chinese translations and compilations.

Become a succubus, switch between your ordinary and succubus forms, grow by draining energy, and choose the appearance and outfits you like.

**Current version: v0.45**

[Download PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.45)

The release page offers a complete ZIP and a FOMOD installer. Most players should use the FOMOD to select the components they need; the complete ZIP contains components for manual selection. Standalone outfits, flight mods, and other optional features still require their respective mods.

**Game languages:** Choose Simplified Chinese, English, Japanese, Traditional Chinese, or Korean during installation. To change languages, reinstall the mod in MO2 and restart the game.

## v0.45 highlights

Choose either SexLab / P+ or OStim Standalone during installation. Korean is now available in game. The OStim route includes automatic NPC draining; scene endings and multi-participant draining have also been adjusted.

## Features

- **Grow as a succubus.** Drain energy to reach level 10 and unlock abilities. The panel shows your progress and energy, and lists spell requirements for Destruction, Illusion, Alteration and Restoration.
- **Set up your transformation.** Pick your top, boots, gloves, horns, tail and wings separately. Set height, breast and hip proportions in the panel, and choose whether PSQ tattoos appear only while transformed. Body Change NG adds body and skin presets for each form.
- **Put the panel to work.** Set hotkeys for night vision, transformation and FHU digestion. Claim potions manually or automatically, and craft succubus juice and venom. Use the MCM for the rest of the mod settings.
- **Add what fits your setup.** The mod includes thralls, familiars, a merchant and an optional satiety mode. Extra mods add flight, TRX appearance options and spell effects.

📖 [Succubus rank and ability chart](docs/succubus-ranks.en.md) (v0.29)

📖 [Succubus spell guide](docs/succubus-spells.en.md) (based on v0.32; some abilities and spell learning changed in later versions)

## Requirements

Install Skyrim Special Edition, SKSE64 and Address Library for your game version, SkyUI, PapyrusUtil and Heels Sound. Choose **one** framework: SexLab SE 1.63, P+ 2.19.0, or OStim Standalone 7.5.2a or a compatible release. Install the chosen framework’s animations and requirements separately.

Arousal features also need a compatible arousal mod, such as SLO Aroused NG or OSL Aroused, and its requirements.

### Install as needed

- **Bodies and outfits:** RaceMenu, CBBE 3BA, XPMSSE, BodySlide, and CBPC or FSMP as required by the outfit. For UBE, choose UBE-compatible outfits and patches.
- **Animations:** Open Animation Replacer (OAR). Some standalone animations must be installed separately.
- **Body and skin switching:** Body Change NG 1.3.8 and its requirements. PSQ provides compatibility files; install Body Change NG separately.
- **Futanari appearance:** SOS - TRX - Futanari Addon and its requirements. The feature is unavailable without them.
- **Flight:** Wingflight or OSYRN and its requirements; install separately and use its own menu and controls.
- **Spell visuals:** Mysticism 2.4.2 or Strange Runes 3.7.3 as needed. Some effects also require Address Library matching your game version.
- **Energy sensing, thrall eyes, and other features:** powerofthree's Papyrus Extender and its requirements.
- **TDF integration:** SexLab / P+ users can select the compatibility component for TDF Enhanced Prostitution. Install TDF separately.
- **Other integrations:** FHU, SLSO, EFF/NFF, iNeed, Mannaz, and others may be installed as needed.

Choose requirements compatible with your game version and check each mod's installation instructions.

When using SexLab / P+ with Apropos 2, select the component for either the original version or Patch 1.0023, whichever you use.

## Installation and upgrading

1. On an existing save, end interactions, revert your transformation and land. Save and back up the .ess and matching .skse, then exit the game.
2. Install prerequisites, then install v0.45 through MO2. Disable old PSQ versions and cumulative patches. In FOMOD, choose your language, panel resolution, outfit mode and matching 3BA or UBE projects. The complete ZIP includes instructions for manual selection. Choose your language first, then select the framework used by your setup.
3. Install the original outfits you want to use and build them for your body in BodySlide. Enable Build Morphs if you use body switching. Restart the game and check the PSQ MCM compatibility page.

Before uninstalling, leave transformation and scenes, retrieve your personal storage, and run the uninstall preparation on the MCM toggle page. Keep a save from before cleanup.

## Outfit downloads

Choose the outfits you want; you do not need all of them. Some pages require an account or adult content settings.

| Outfit | Download page | Installation note |
| --- | --- | --- |
| DX Succubus | [Original SE](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | The original provides the base assets; install the CBBE or UBE version as directed on its page. |
| Helena Succubus | [Outfit page](https://rektas.wixsite.com/website/post/helena-succubus) | Choose an SE version matching your body. |
| SucubusSister Shinano | [lilyrim's release page](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | Follow the page's body and physics requirements. |
| TERA Succubus Armor (Harry TERA) | [Author's page](https://www.patreon.com/posts/tera-succubus-18130754) · [SE port](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | Follow the page's installation instructions and requirements. |

PSQ includes the Hiroshi/X succubus transformation resources.

After installing an outfit, check the PSQ MCM compatibility page to see whether it is recognized. In BodySlide, select the preset matching your body, build the corresponding PSQ outfit, and enable **Build Morphs**.

## Suggested MO2 order

Read the **left pane** from top to bottom. When files conflict, the mod lower in the list normally wins.

1. Requirements, body, skeleton and physics.
2. Your chosen SexLab, P+, or OStim framework, animations, and arousal mod if used.
3. Body Change NG, TRX and standalone outfits you use.
4. **PSQ Reburn**, so its compatibility files override the matching originals.
5. Current PSQ patches and freshly built BodySlide output.
6. Wingflight or OSYRN, if used, so its Wingflight.dll overrides the PSQ bridge.

In the **right pane**, enable only the plugins for the options you installed and check for missing masters. Use MO2's Conflicts tab to check which files win.

## More information

The required C++ native component is installed with v0.45 and supports the Succubus Panel, transformation, and standalone outfits. Install SKSE64 and Address Library for your game version.

## Credits

- **ojanen** — original [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/).
- **Authors and contributors of the Chinese PSQ translations and compilations** — thank you for the earlier work.
- **零式** — the earlier Chinese translation of PSQ.
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) authors and contributors** — body and skin management.
- **TRX Futanari SOS Addon authors and contributors** — futanari equipment and textures.
- **Authors and contributors of outfits, animations, models, textures, sounds, frameworks, and other compatible mods** — thank you for your work.
- **[yuboge](https://github.com/yuboge) and [DouerGan](https://github.com/DouerGan)** — thank you for reporting issues, sharing analysis, and suggesting fixes. Thanks also to everyone who reports problems and helps improve the mod.
- **StoneAR-Tank** — PSQ Reburn modifications, integration, and release. The evolution markings were designed with AI assistance.

Rights and licenses belong to the respective creators.

## Support the project

PSQ Reburn is free. If you enjoy the project, support on [Patreon](https://www.patreon.com/c/StoneAS) or [Afdian](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link) is welcome. Thank you!
