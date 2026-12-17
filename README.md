# PSQ Reburn v0.51 build snapshot

This branch backs up code, including the latest Aura51 overlay. It is not a release or a complete source-only distribution. Keep the original project, dependency kit and release inputs.

## What is covered

* main/native, main/queue and main/sync.py materialize the two frameworks. For merged v0.51, native.py restores the seven earlier Aura base files in a scratch tree. A second build uses the latest native tree for the standalone Aura51 patch. No file in a live mod is used.
* main/papyrus contains 110 SexLab sources. papyrus-check is the saved-frame and dispatch compatible compiler. scripts.py adds language, Standard, P+ and verified optional variants. contracts.json locks 225 normalized VM signatures including the function bodies, locals and schema. catalog.json is a translation dictionary. No existing PEX is needed to compile these sources.
* alternate includes historical fragments. Incomplete donor functions and G013 overlays are not entire scripts. The historical NPC receipt fragment is retained for reference. The full NPC script is built from main/papyrus/variants/ostim044 with the receipt callbacks included.
* merge051/merge.py combines three PSQ plugins with the premerge masters. merge051/archive and release051 preserve historical recipes only. lab/panel/as contains the panel AS sources. The packaging check takes prebuilt SWFs, HKX and other authored art from locked inputs. It does not rebuild that art.
* aura51/audio.py and masks.py regenerate 8 sounds and 77 textures. Aura is packaged separately for each framework.
* The original 58-variant backlog is recorded in legacy.json for reference only. Twelve Apropos and TDF variants are now built from source, including the disabled adapter. 24 additional Standalone variants pass the same compiler contract. Nine more pass using the v0.44-o source inputs (NPC drain in five languages, order effect, lure, feed and player alias). 13 remain unresolved across five scripts. The v0.43-o snapshots in main/papyrus/variants/ostim043 are partial source references, not a complete v0.44-o source tree. The historical psq-ostim-standalone/source/PSQOStimLifecycle.inc and PSQOStimBridge.psc are still needed. The furniture044 fragments are overlays only. The v0.44-o compile folder contains placeholders for inherited functions. Never ship those. The code generator in papyrus-check/standalone.py operates on new compiler IR from the shared PSC tree. Run python -B check_psc.py in a separate clean checkout for a scripts-only audit and route coverage report. It fails on any missing variant. No historical PEX fallback is accepted.
* Add original TDF Enhanced Prostitution 2.5.0 BB_TDF_Scanner.psc and BB_PlayerAutoWhoreScanner.psc in tdf-src/ under PSQ_DEPS. Only the PSQ source changes are stored under main/papyrus/variants. Both upstream source SHA-256 values are checked.
## Windows setup

Use a short empty checkout, long paths enabled, VS 2022 Build Tools with x64 MSVC supporting /std:c++23preview and Windows SDK, Python 3.13 with Pillow 12.3 and NumPy 2.3.4, and 7-Zip. Use a trusted, separately retained local dependency kit. Never commit it. Set these environment variables in PowerShell, with absolute paths.

    $env:PSQ_DEPS = (Resolve-Path ../deps).Path
    $env:COMMONLIB_ROOT = Join-Path $env:PSQ_DEPS common
    $env:OSTIM_ROOT = Join-Path $env:PSQ_DEPS ostim
    $env:CAPRICA = Join-Path $env:PSQ_DEPS Caprica.exe
    $env:PSQ_PAPYRUS_SDK = Join-Path $env:PSQ_DEPS papyrus-sdk
    $env:SEVENZIP = (Get-Command 7z.exe).Source
    $env:PYTHONUTF8 = '1'
    $env:PYTHONDONTWRITEBYTECODE = '1'
    python -B rebuild.py

The compiler requires a new checkout. It rejects missing contracts and writes out/missing.json and out/routes.json. Counts per framework are FOMOD covered, blocked, Complete covered and blocked. These are 2,400 offline selection plans and 15 manual default overlays, not runtime tests or exhaustive power sets. Both archives are blocked if any script is missing. Never disable assertions or reuse out/. No deployment is performed.

## Inputs kept outside Git

dependencies.json pins assets by original content digest, premerge ESM/ESP records, overlay sources, vendor headers and Papyrus SDKs. The private kit also supplies CommonLibSSE-NG headers and matching release static library, DirectXMath, DirectXTK, spdlog, Xbyak, OStim SDK interfaces and Caprica. Do not supply any legacy PEX files. FOMOD.json and Complete.json describe the original file layouts. Source verification is backed by SOURCE-SHA256.json. Do not add kit contents, logs, saves or build products here.
