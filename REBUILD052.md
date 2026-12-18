# Rebuilding PSQ Reburn v0.52 on Windows

Use a clean copy of the files documented by SOURCE-SHA256.json plus that index. Extract the same trusted external dependency kit as the v0.51 build in a separate location. Required tools include VS 2022 x64 MSVC with C++23 preview support and the Windows SDK, CPython 3.13 with Pillow and NumPy, 7-Zip, and the locked Caprica and CommonLibSSE-NG dependencies from README.md. Enable long paths. Leave room for the linked staging trees and the extracted verification copies. No game process is required.

Extract the original **outer** Daedra Seducers Redux 1.4.1 package separately. Keep its folder names and select its 00 Core folder below. The verifier uses the adjacent original Default Body, stock 3BA meshes, Animated Wings and ED Horns folders. It never starts the game, mounts a profile, or writes to the dependency folders.

Run these commands from an x64 VS 2022 Native Tools prompt with the 14.44 compiler. For the CommonLib link, supply a fresh library built from the matching local CommonLibSSE-NG source and MinHook 1.3.4 hde directory. The helper checks both input sets before compiling. It only reads the original dependency trees. Its new output must be outside the checkout. Use the same matching SDK headers and libraries. Prebuilt libraries made with local absolute source paths can include these paths in release DLLs.

```powershell
$env:PSQ_DEPS = (Resolve-Path ../deps).Path
$env:COMMONLIB_ROOT = Join-Path $env:PSQ_DEPS common
$env:OSTIM_ROOT = Join-Path $env:PSQ_DEPS ostim
$env:CAPRICA = Join-Path $env:PSQ_DEPS Caprica.exe
$env:PSQ_PAPYRUS_SDK = Join-Path $env:PSQ_DEPS papyrus-sdk
$env:PSQ_DSR141 = (Resolve-Path '../Daedra Seducers Redux/00 Core').Path
$env:SEVENZIP = (Get-Command 7z.exe).Source
$env:PYTHONUTF8 = '1'
$env:PYTHONDONTWRITEBYTECODE = '1'
$env:PSQ_COMMON_SRC = (Resolve-Path '../CommonLibSSE-NG/src').Path
$env:PSQ_HDE_SRC = (Resolve-Path '../minhook-1.3.4/src/hde').Path
python -u -B release052/sdk52.py ../clean-sdk52
if ($LASTEXITCODE) { throw 'Dependency build failed' }
$env:PSQ_COMMONLIB52 = (Resolve-Path '../clean-sdk52/commonlibsse-ng.lib').Path
python -u -B rebuild052.py
```

The build verifies the original PSQ VM contracts from sources, merges the PSQ masters, generates Aura audio and masks and compiles both native variants sequentially. The DSR option uses the author's source with adapter code from dsr52/ and the same direct PSC compilation pipeline. The only input for the optional stock mesh correction is the matching original 3BA mesh set. Do not use a set rebuilt with BodySlide. The original race ESP is only read for validation. No existing game or release PEX, deployed native plugin, co-save or personal preset is needed. Artistic assets such as panel SWFs and animations are locked external inputs.

The release is ready for offline review when the command finishes with the v0.52 PASS message and out/report-v052.json plus out/SHA256SUMS-v052.txt are present. Each archive is tested, independently extracted, compared file by file with intended content and checked against the installation matrix. The matrix covers 7,200 installer selections and 45 manual defaults. It is a structured selection test. It cannot establish the live behavior of the game, MO2, RaceMenu, FLM, physics or load orders. See dsr52/GUIDE.md for the manual checks.

The release compiler sets a fixed build epoch for PSC outputs. For direct compiler IR, it retains the original source line maps and checks them along with the VM contract against the current compiler run. Legacy layouts continue to use the original compatibility lowering. A second build checks the 5 OStim quest variants in a stable function order. The two package gates reject local machine paths and check that each compiled script contains only the PSC filename and empty user and computer fields.

The four DSR controllers compile from the 1.4.1 PSC sources. The compiler uses dsr52/abi141.json to preserve declaration order, property visibility and the original spelling of the four RaceMenu callback keys. That file contains only layout indices and schema hashes. No prior PEX is a compiler input. Match the original script schema and public method signatures before upgrading. Complete any DSR transformation and close RaceMenu before changing mods. This check does not migrate suspended stacks inside a previously running DSR transformation.

No public distribution rights are implied for the original mod's scripts or meshes. Check the author's permissions before redistributing adapted files. Keep extracted mod assets and all user data outside the source tree.
