# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.51-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**스카이림의 밤으로 걸어 들어가, 핏속에 잠든 서큐버스의 힘을 깨우세요.**

**PSQ Reburn**은 《엘더 스크롤 V: 스카이림 스페셜 에디션》용 서큐버스 시스템 전면 리워크 모드입니다. 고전 원작 *PSQ PlayerSuccubusQuest*와 기존 번역·통합본의 토대 위에, 네이티브 기반 구조와 매끄러운 변신 경험, 멀티 프레임워크 지원을 새롭게 다듬었습니다.

필멸의 모습과 서큐버스의 진면목을 자유롭게 오가며 에너지를 흡수해 성장하고, 원하는 밤의 외형과 의상을 조합해 스카이림을 당신만의 방식으로 누벼 보세요.

---

## 다운로드 및 버전

**최신 버전: `v0.51`** · 👉 **[Releases 페이지에서 PSQ Reburn 다운로드](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.51)**

- **FOMOD 설치 패키지(권장)**: 대부분의 플레이어에게 추천합니다. MO2 마법사를 통해 언어, 프레임워크, 서큐버스 패널 해상도, 호환 패치를 원하는 대로 선택할 수 있습니다.
- **완전판 ZIP**: 모든 프레임워크 경로의 기본 파일과 선택 컴포넌트를 포함하며, 수동 구성을 선호하는 고급 사용자용입니다.

> [!NOTE]
> **다국어 지원**: 설치 시 **简体中文, 繁體中文, English, 日本語, 한국어** 중 선택할 수 있습니다. 나중에 언어를 바꾸려면 MO2에서 재설치(덮어쓰기)한 뒤 게임을 다시 실행하세요.

### v0.51 주요 변경점

- 음향과 변신 복구 기능을 본체에 통합했습니다. 인간 상태로 별도 저장하세요. 기존 저장에서 플러그인 3개 누락 경고가 나올 수 있습니다. 이전의 별도 R1, R2, 패널, 효과음 패치는 끄고 업데이트 시 교체를 선택하세요.
- 주문 습득, 물약 농축, 문신 강화, 드래곤 영혼 흡수에 각각 다른 효과음을 추가했습니다.
- 사용 가능한 BODYTRI가 없으면 변신 시 중간 단계를 건너뛰고 선택한 체형 프리셋을 바로 적용합니다.

---

## 핵심 특징

- **흡수와 각성: 10단계 서큐버스 성장 체계**  
  상호작용으로 에너지를 흡수해 초급 서큐버스에서 10등급 「서큐버스 여신」까지 성장합니다. 장면 흡수 효과도 등급에 따라 성장하며, 패널에서 효율 조절 및 연인·배우자·권속 치사 보호를 설정할 수 있습니다. 전용 **서큐버스 패널**에서 성장 현황과 에너지 보유량, 파괴·환영·변화·회복 4대 학파 마법의 습득 조건을 확인하고 바로 익힐 수 있습니다.
- **천의 모습: 높은 자유도의 변신 커스터마이징**  
  상의, 부츠, 장갑, 뿔, 꼬리, 날개를 부위별로 따로 조합할 수 있습니다. 패널에서 변신 시 키·가슴·엉덩이 비율을 직접 조절하고, PSQ가 관리하는 문신을 「변신 중에만 표시」로 설정할 수 있습니다. **Body Change NG**를 함께 사용하면 일반/변신 형태별로 체형과 스킨을 따로 지정할 수 있습니다.
- **손안의 마도서: 직관적인 서큐버스 패널**  
  복잡한 메뉴를 거치지 않고 패널에서 야간 시야, 변신/해제, FHU 소화 단축키를 바로 지정하세요. 물약 수동/자동 수령과 서큐버스 주스·독액 조합도 지원합니다(세부 설정은 MCM에서 조정 가능).
- **원하는 대로 확장하는 밤의 생태계**  
  본체만으로 권속화, 사역마 계약, 서큐버스 상인, 선택형 포만 모드를 즐길 수 있습니다. 비행 모드, TRX 후타나리 외형, 변신 헤어/하트 눈, 마법 이펙트 강화 등도 플레이 스타일에 맞춰 자유롭게 추가하세요.

📖 **[서큐버스 등급 및 능력 도감 (v0.48)](docs/succubus-ranks.ko.md)**  
📖 **[서큐버스 마법 및 능력 안내 (v0.48)](docs/succubus-spells.ko.md)**

---

## 선행 요구 사항 및 확장 연동

### 필수 핵심 환경

현재 실행 중인 *Skyrim Special Edition*(SE / AE 런타임) 버전에 정확히 일치하는 버전을 설치해 주세요.

| 분류 | 필수 모드 | 역할 및 안내 |
| --- | --- | --- |
| **게임 및 네이티브 기반** | **[SKSE64](https://skse.silverlock.org/)** + **[Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)** | `v0.51`에 포함된 C++ 네이티브 DLL(서큐버스 패널, 변신 처리, 독립 의상 연동) 구동에 필수. |
| **메뉴 및 스크립트 기반** | **[SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604)** + **[PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048)** | MCM 설정, 패널 스크립트 통신, 세이브 데이터 저장에 사용(제거 정리에도 PapyrusUtil 필요). |
| **하이힐 효과음** | **[Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502)** | 변신 부츠 및 하이힐 장비에 필요한 사운드 선행. |
| **상호작용 프레임워크(택 1)** | **[SexLab SE 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/)** / **[SexLab P+ 2.19.0](https://www.loverslab.com/files/file/25318-sexlab-p/)** / **[OStim Standalone 7.5.2a](https://www.nexusmods.com/skyrimspecialedition/mods/98163)**(및 호환 버전) | 핵심 흡수 상호작용을 구동합니다. FOMOD에서 **하나를 선택**하고 해당 프레임워크의 애니메이션·선행 모드를 별도 설치하세요. |
| **흥분도 시스템** | **[SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502)** 또는 **[OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454)**(및 선행) | 흥분도 흡수 보너스, 욕망의 독 등 욕망 관련 기능 사용 시 필수. |

### 선택 확장 및 연동 (필요에 따라 설치)

독립 의상, 비행 등 확장 기능은 해당 모드 본체를 별도로 설치해야 하며, 플러그인/인터페이스 감지 시 자동으로 연동됩니다(각 배포 페이지의 버전 요구 사항을 확인하세요).

| 분류 | 대응 모드 | 상세 안내 및 설정 요점 |
| --- | --- | --- |
| **체형, 뼈대 및 물리** | **[RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080)**, **[CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174)**(또는 **[UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989)**), **[XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988)**, **[BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201)**, **[CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224)** / **[FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339)** | 변신 의상, 문신 오버레이, 물리 흔들림의 기반 환경. **UBE** 사용 시 UBE 본체와 대응 스킨/프리셋을 설치하고 FOMOD에서 UBE 의상 옵션을 선택하세요. |
| **애니메이션 및 비헤이비어** | **[Open Animation Replacer(OAR)](https://www.nexusmods.com/skyrimspecialedition/mods/92109)**, **[Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033)** / **[Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232)** | 변신 및 프레임워크 동작에 필요. 일부 독립 애니메이션(키스 팩 등)은 별도 설치 후 비헤이비어를 생성해야 합니다. |
| **형태별 체형·스킨 전환** | **[Body Change NG 1.3.8](https://github.com/compilecraftworks/Body-Change-NG)**(및 선행) | 일반/변신 형태별로 체형 프리셋과 스킨을 따로 지정합니다. PSQ에 `1.3.8.1 / API4` 호환 파일이 포함되므로 본체를 별도 설치하고 PSQ가 덮어쓰도록 하세요. 일치하는 RaceMenu·Address Library·`iBodyMorphMode = 0`, BodySlide에서 `Zeroed Sliders` + **Build Morphs**가 필요합니다. |
| **변신 헤어 및 눈 외형** | **[BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749)**, **[Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007)** | 변신 헤어 전환과 하트 눈 머티리얼을 제공합니다(플레이어 변신·권속 눈 공용, 권속 눈은 Papyrus Extender도 필요). |
| **날개 및 뿔 확장** | **[Animated Wings Ultimate(AWU)](https://www.nexusmods.com/skyrimspecialedition/mods/34571)**, **[Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/)**(`DPstylehorn.esp`) | AWU는 80종 이상의 움직이는 날개를, Pei Style Horns는 추가 악마 뿔(완전/부러진 뿔) 옵션을 제공합니다. |
| **비행** | **[Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587)** 또는 **[OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155)**(및 선행) | 별도 설치 후 자체 메뉴·조작키를 사용합니다. MO2 왼쪽 목록에서 **PSQ Reburn 아래**에 배치해 `Wingflight.dll`이 PSQ 호환 브리지를 덮어쓰도록 하세요. |
| **후타나리 외형** | **[SOS - TRX - Futanari Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455)**(및 선행) | 여성 캐릭터 전용(미설치 시 비활성화). UBE 캐릭터는 UBE 자체 신체 부착물을 사용합니다. |
| **마법 이펙트 호환** | **[Mysticism 2.4.2](https://www.nexusmods.com/skyrimspecialedition/mods/27839)**, **[Strange Runes 3.7.3](https://www.nexusmods.com/skyrimspecialedition/mods/19456)** | 필요에 따라 설치하고 FOMOD 호환 패치를 선택하면 원소 이펙트와 룬 연출이 적용됩니다(일부 이펙트도 대응 Address Library 필요). |
| **감지 및 UI 보조** | **[powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854)**, **[UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561)** | Papyrus Extender는 「에너지 감지」와 「권속 눈」에 필수. UIExtensions는 구형 팝업 메뉴에서 필요합니다. |
| **Apropos 2 손상 복구** | **[Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/)**(원본 / Patch 1.0023) | SexLab / P+ 전용. 설치 버전에 맞춰 FOMOD에서 **택 1**. `Patch 1.0023` 사용 시 손상 복구와 함께 손상 체형 변형도 초기화됩니다. |
| **TDF 연동** | **[TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/)** | SexLab / P+ 전용. TDF 설치 시 FOMOD 호환 컴포넌트로 백그라운드 스캔을 최적화할 수 있습니다. |
| **팽창 및 임신 연동** | **[FHU(Fill Her Up)](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/)**, **[SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/)**, **[Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569)** | FHU는 저장량 PSQ 이전과 자동/단축키 소화를 지원. SLIF는 복부 변형 통합, Fertility Mode는 공개 상태 읽기 전용 연동을 지원합니다. |
| **기타 생태계 호환** | **[SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/)**, **[EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003)** / **[NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653)**, **[iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645)**, **[Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219)**, **[GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103)**, **[Alternate Start(LAL)](https://www.nexusmods.com/skyrimspecialedition/mods/272)** | Mannaz는 종족 특성 흡수를 지원. GT Softbody는 59/60번 슬롯 보조 장비를 보호. LAL은 커스터마이징·초기 감방 구간에서 자동 소모와 변신을 보류합니다. |

---

## 설치, 업그레이드 및 제거

> [!WARNING]
> **기존 세이브 업그레이드 전 필수 백업**: 게임 내에서 모든 상호작용을 종료하고 변신 해제 및 착지 → 새 세이브 저장 → 해당 세이브의 `.ess` 및 `.skse` 파일 백업 → 게임 종료 순으로 진행하세요.

### 설치 및 업그레이드 순서

1. **선행 준비**: 필수 환경과 사용할 독립 의상·확장 모드를 먼저 설치합니다.
2. **MO2로 설치**: `v0.51`을 설치하고 **구버전 PSQ와 기존 누적 패치를 비활성화**하세요. FOMOD 마법사에서 언어, 프레임워크(SexLab 1.63 / SexLab P+ / OStim), 패널 해상도, 의상 프로젝트를 선택합니다.
3. **플러그인 활성화**: 본체와 함께 설치되는 `PSQ PlayerSuccubusQuest.esm`를 활성화하세요(완전판 ZIP 수동 설치는 압축 파일 내 안내 참조).
4. **BodySlide 빌드 및 확인**: 설치한 독립 의상에 대응하는 PSQ 의상을 BodySlide에서 본인 체형 프리셋에 맞춰 빌드합니다. **체형 전환 기능을 사용한다면 반드시 `Build Morphs`를 체크**하세요. 게임 실행 후 PSQ MCM 호환 페이지에서 인식 상태를 확인합니다.

### 안전한 제거

제거 전 변신과 상호작용을 종료하고 개인 보관함의 아이템을 회수한 뒤, MCM 「스위치」 페이지에서 **제거 준비**를 실행하세요. 만일을 대비해 정리 전 세이브를 보관해 두는 것을 권장합니다.

---

## 변신 의상 다운로드

PSQ 본체에는 **[Hiroshi / X 서큐버스](https://arca.live/b/tullius/90058800)** 변신 리소스가 기본 포함되어 있습니다(별도 다운로드 불필요). 아래 외부 의상은 취향에 따라 선택 설치하면 됩니다(일부 페이지는 로그인 또는 성인 콘텐츠 표시 설정이 필요합니다).

### 공개 배포처가 있는 지원 의상

| 의상 이름 | 다운로드 페이지 | 설치 팁 |
| --- | --- | --- |
| **DX Succubus** | [SE 원본](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 버전](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 버전](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 원본이 기본 리소스를 제공합니다. CBBE / UBE 사용자는 각 페이지 안내에 따라 체형 버전을 함께 설치하세요. |
| **Helena Succubus** | [의상 페이지](https://rektas.wixsite.com/website/post/helena-succubus) | 본인 체형에 맞는 SE 버전을 선택하세요. |
| **SucubusSister Shinano** | [lilyrim 배포 페이지](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 페이지 안내에 따라 체형 및 물리 선행을 설치하세요. |
| **TERA Succubus Armor (Harry TERA)** | [제작자 페이지](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 이식 페이지](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 페이지의 설치 방법과 선행 요구 사항을 따르세요. |

### 기타 지원 의상

다음 의상들도 PSQ 변신 세트로 지원됩니다.

- **[Dragon Princess (용의 공주)](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L47)** · [검색](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) `BBP_Dragon_Princess.esp`
- **[Ageha Abyss (봉접심연)](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L70)** · [검색](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) `C5Kev's Ageha Abyss Armor.esp`
- **[TERA Succubus 2 (TERA 9DM)](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L93)** · [검색](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) `TR9DmRxSS_HR.esp`
- **[SW Vampire (흡혈귀)](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/StandaloneCatalog53.inc#L138)** · [검색](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) `(SSE) SW vampire.esp`
- **[WeiLong (위룡)](https://github.com/StoneAR-Tank/PSQ_Reburn/blob/v0.53/main/native/WeiLong.inc#L6)** · [검색](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22) `WeiLong.esp`

설치 후 PSQ MCM 호환 페이지에서 인식을 확인하고, BodySlide에서 체형 프리셋에 맞춰 **Build Morphs**를 체크해 빌드하세요.

---

## MO2 권장 배열

**왼쪽 모드 목록**은 위에서 아래로 다음 순서로 배열하세요(파일 충돌 시 아래쪽 모드가 우선 적용됩니다).

1. 기본 선행, 체형, 뼈대(스켈레톤), 물리 엔진
2. 선택한 프레임워크(SexLab / P+ / OStim), 애니메이션 팩, 흥분도 모드
3. 사용하는 Body Change NG, TRX 및 독립 변신 의상 원본
4. **PSQ Reburn** (PSQ 호환 파일이 각 원본을 덮어쓰도록 배치)
5. 현재 버전 전용 패치 및 새로 생성한 BodySlide 출력
6. **Wingflight 또는 OSYRN** (비행 모드 사용 시 PSQ 아래에 두어 `Wingflight.dll`이 PSQ 호환 브리지를 덮어쓰도록 설정)

**오른쪽 플러그인 목록**에서는 실제 설치한 옵션에 해당하는 플러그인만 활성화하고 누락된 마스터가 없는지 확인하세요. 실제 우선순위는 MO2 「충돌」 탭에서 확인할 수 있습니다.

---

## 크레딧 (Credits)

- **ojanen** — 원작 [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/) 제작자.
- **기존 PSQ 중국어 번역 및 통합본 제작자·기여자** — 기반을 다져 주신 노고에 감사드립니다.
- **零式** — 초기 PSQ 중국어 번역.
- **[Gunslicer · Patreon](https://www.patreon.com/Gunslicer)** — PSQ 양손 주문 시전 및 파괴 마법 점프 모션 · [Destruction](https://www.patreon.com/Gunslicer/posts/destruction-74472339)
- **[meppel](https://www.nexusmods.com/skyrimspecialedition/mods/69697)** — Immersive Lap Sitting (모션 제작 i77 & [Billyy](https://www.loverslab.com/files/file/3999-billyys-slal-animations/))
- **[YY](https://www.nexusmods.com/skyrimspecialedition/mods/28463)** — YY Anim Replacer · Lovely Shout.
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 제작자 및 기여자** — 형태별 체형·스킨 전환 프레임워크.
- **[TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) 제작자 및 기여자** — 후타나리 장비 및 텍스처 리소스.
- **모든 의상, 애니메이션, 메쉬, 텍스처, 사운드, 프레임워크 및 호환 모드 제작자** — 훌륭한 작품에 감사드립니다.
- **[yuboge](https://github.com/yuboge) 및 [DouerGan](https://github.com/DouerGan)** — 버그 제보, 분석, 수정 제안에 깊이 감사드리며, 문제를 제보해 주신 모든 플레이어께도 감사드립니다.
- **StoneAR-Tank** — PSQ Reburn 리워크 개발, 통합 및 배포(진화 문양은 AI 보조 디자인 적용).

*각 리소스의 권리와 라이선스는 해당 원작자에게 귀속됩니다.*

### 모드 및 리소스 링크

선택 연동 모드도 포함되어 있습니다. 사용하는 기능에 필요한 선행 모드만 설치하세요. 일부 페이지는 로그인 또는 성인 콘텐츠 표시 설정이 필요합니다.

| 분류 | 프로젝트 및 배포 페이지 |
| --- | --- |
| 실행 환경 | [SKSE64](https://skse.silverlock.org/) · [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444) · [SkyUI](https://www.nexusmods.com/skyrimspecialedition/mods/12604) · [PapyrusUtil](https://www.nexusmods.com/skyrimspecialedition/mods/13048) · [Heels Sound](https://www.nexusmods.com/skyrimspecialedition/mods/62502) · [Mod Organizer 2](https://www.nexusmods.com/skyrimspecialedition/mods/6194) |
| 프레임워크 | [SexLab SE](https://www.loverslab.com/files/file/20058-sexlab-se-sex-animation-framework-v166b-01182024/) · [SexLab 1.63](https://www.loverslab.com/topic/91861-sexlab-framework-se/) · [SexLab P+](https://www.loverslab.com/files/file/25318-sexlab-p/) · [SexLab P+ Docs](https://slp-community.github.io/SexLab-Wiki/slp/installation/) · [OStim Standalone](https://www.nexusmods.com/skyrimspecialedition/mods/98163) |
| 모션 | [Open Animation Replacer](https://www.nexusmods.com/skyrimspecialedition/mods/92109) · [Behavior Data Injector](https://www.nexusmods.com/skyrimspecialedition/mods/78146) · [Nemesis](https://www.nexusmods.com/skyrimspecialedition/mods/60033) · [Pandora](https://www.nexusmods.com/skyrimspecialedition/mods/133232) · [YY Lovely Shout](https://www.nexusmods.com/skyrimspecialedition/mods/28463) · [Immersive Lap Sitting](https://www.nexusmods.com/skyrimspecialedition/mods/69697) |
| 체형 및 피부 | [Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) · [OBody NG](https://www.nexusmods.com/skyrimspecialedition/mods/77016) · [OSkin NG](https://www.nexusmods.com/skyrimspecialedition/mods/199146) · [RaceMenu](https://www.nexusmods.com/skyrimspecialedition/mods/19080) · [BodySlide](https://www.nexusmods.com/skyrimspecialedition/mods/201) · [CBBE](https://www.nexusmods.com/skyrimspecialedition/mods/198) · [CBBE 3BA](https://www.nexusmods.com/skyrimspecialedition/mods/30174) · [UBE](https://www.nexusmods.com/skyrimspecialedition/mods/92989) · [BHUNP](https://www.nexusmods.com/skyrimspecialedition/mods/31126) · [HIMBO](https://www.nexusmods.com/skyrimspecialedition/mods/46311) |
| 뼈대 및 물리 | [XPMSSE](https://www.nexusmods.com/skyrimspecialedition/mods/1988) · [CBPC](https://www.nexusmods.com/skyrimspecialedition/mods/21224) · [FSMP](https://www.nexusmods.com/skyrimspecialedition/mods/57339) · [GT Softbody](https://www.nexusmods.com/skyrimspecialedition/mods/152103) |
| 외형 및 종족 | [BDOR Hairstyles](https://www.patreon.com/dint999/posts/wip-bdor-hair-se-67159749) · [Tullius Eyes](https://gall.dcinside.com/mgallery/board/view/?id=tullius&no=454007) · [Pei Style Horns](https://www.loverslab.com/files/file/19056-daedric-peisexybono-style-horn-pack/) · [Daedra Seducers Redux](https://www.nexusmods.com/skyrimspecialedition/mods/117278) · [RaceCompatibility](https://www.nexusmods.com/skyrimspecialedition/mods/2853) · [Mannaz](https://www.nexusmods.com/skyrimspecialedition/mods/87219) · [SlaveTats](https://www.loverslab.com/files/file/619-slavetats/) |
| 날개 및 비행 | [Animated Wings Ultimate](https://www.nexusmods.com/skyrimspecialedition/mods/34571) · [Animated Fairy Wings](https://www.nexusmods.com/skyrimspecialedition/mods/5942) · [Wingflight](https://www.nexusmods.com/skyrimspecialedition/mods/194587) · [OSYRN](https://www.nexusmods.com/skyrimspecialedition/mods/196155) |
| 의상 및 외형 변경 | [X Succubus Set](https://arca.live/b/tullius/90058800) · [DX Succubus](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [Helena Succubus](https://rektas.wixsite.com/website/post/helena-succubus) · [SucubusSister Shinano](https://www.patreon.com/u11199437/posts/free-shinano-117275572) · [TERA Succubus Armor](https://www.patreon.com/posts/tera-succubus-18130754) · [Cosplay Pack](https://www.patreon.com/Caenarvon/posts/skyrim-mod-pack-117110958) · [Outfit Gallery](https://www.nexusmods.com/skyrimspecialedition/mods/193410) |
| 마법 및 UI | [Mysticism](https://www.nexusmods.com/skyrimspecialedition/mods/27839) · [Strange Runes](https://www.nexusmods.com/skyrimspecialedition/mods/19456) · [powerofthree's Papyrus Extender](https://www.nexusmods.com/skyrimspecialedition/mods/22854) · [UIExtensions](https://www.nexusmods.com/skyrimspecialedition/mods/17561) |
| 흥분 및 상호작용 | [SLO Aroused NG](https://www.nexusmods.com/skyrimspecialedition/mods/151502) · [OSL Aroused](https://www.nexusmods.com/skyrimspecialedition/mods/65454) · [SLSO](https://www.loverslab.com/files/file/5929-sexlab-separate-orgasm-se/) · [TDF Enhanced Prostitution](https://www.loverslab.com/files/file/19593-tdf-enhanced-prostitution/) · [Apropos 2](https://www.loverslab.com/files/file/7289-apropos-2/) · [Apropos 2 SE](https://www.loverslab.com/topic/136768-apropos-2-for-sse/) · [Apropos patches](https://www.loverslab.com/files/file/41804-crajjjj-patches-hub/) |
| 신체 연동 | [SOS](https://www.loverslab.com/files/file/5355-schlongs-of-skyrim-se/) · [TRX Futanari SOS Addon](https://www.nexusmods.com/skyrimspecialedition/mods/113455) · [FHU](https://www.loverslab.com/files/file/14920-fill-her-up-baka-edition/) · [SLIF](https://www.loverslab.com/files/file/6938-sexlab-inflation-framework-se/) · [Fertility Mode Reloaded](https://www.nexusmods.com/skyrimspecialedition/mods/165569) |
| 동료 및 게임플레이 | [EFF](https://www.nexusmods.com/skyrimspecialedition/mods/7003) · [NFF](https://www.nexusmods.com/skyrimspecialedition/mods/55653) · [iNeed](https://www.nexusmods.com/skyrimspecialedition/mods/645) · [Alternate Start](https://www.nexusmods.com/skyrimspecialedition/mods/272) |

아래 의상은 원본 배포처가 확인되지 않아 플러그인 파일명으로 검색합니다.

[Dragon Princess](https://www.google.com/search?q=Skyrim+%22BBP_Dragon_Princess.esp%22+OR+%22Dragon+Princess%22) · [Ageha Abyss](https://www.google.com/search?q=Skyrim+%22C5Kev%27s+Ageha+Abyss+Armor.esp%22+OR+%22C5Kev+Ageha+Abyss%22) · [TERA 9DM](https://www.google.com/search?q=Skyrim+%22TR9DmRxSS_HR.esp%22+OR+%22TERA+%E9%AD%85%E9%AD%94+2%22) · [SW Vampire](https://www.google.com/search?q=Skyrim+%22%28SSE%29+SW+vampire.esp%22+OR+%22SW+Vampire%22) · [WeiLong](https://www.google.com/search?q=Skyrim+%22WeiLong.esp%22+OR+%22%E4%B8%BA%E9%BE%99%22)

---

## 프로젝트 후원

PSQ Reburn은 무료로 배포됩니다. 이 밤의 여정이 즐거우셨다면 [Patreon](https://www.patreon.com/c/StoneAS) 또는 [Afdian(爱发电)](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link)을 통해 후원해 주시면 큰 힘이 됩니다. 감사합니다!
