# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

![Skyrim SE](https://img.shields.io/badge/Game-Skyrim%20SE-2b2d42?style=flat-square)
![Version](https://img.shields.io/badge/Release-v0.47-9d4edd?style=flat-square)
![Frameworks](https://img.shields.io/badge/Frameworks-SexLab%20%7C%20P%2B%20%7C%20OStim-c77dff?style=flat-square)
![Languages](https://img.shields.io/badge/Languages-简中%20%7C%20繁中%20%7C%20EN%20%7C%20JP%20%7C%20KR-5a189a?style=flat-square)

**스카이림의 밤으로 걸어 들어가, 핏속에 잠든 서큐버스의 힘을 깨우세요.**

**PSQ Reburn**은 《엘더 스크롤 V: 스카이림 스페셜 에디션》용 서큐버스 시스템 전면 리워크 모드입니다. 고전 원작 *PSQ PlayerSuccubusQuest*와 기존 번역·통합본의 토대 위에, 네이티브 기반 구조와 매끄러운 변신 경험, 멀티 프레임워크 지원을 새롭게 다듬었습니다.

필멸의 모습과 서큐버스의 진면목을 자유롭게 오가며 에너지를 흡수해 성장하고, 원하는 밤의 외형과 의상을 조합해 스카이림을 당신만의 방식으로 누벼 보세요.

---

## 다운로드 및 버전

**최신 버전: `v0.47`** · 👉 **[Releases 페이지에서 PSQ Reburn 다운로드](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)**

- **FOMOD 설치 패키지(권장)**: 대부분의 플레이어에게 추천합니다. MO2 마법사를 통해 언어, 프레임워크, 서큐버스 패널 해상도, 호환 패치를 원하는 대로 선택할 수 있습니다.
- **완전판 ZIP**: 모든 프레임워크 경로의 기본 파일과 선택 컴포넌트를 포함하며, 수동 구성을 선호하는 고급 사용자용입니다.

> [!NOTE]
> **다국어 지원**: 설치 시 **简体中文, 繁體中文, English, 日本語, 한국어** 중 선택할 수 있습니다. 나중에 언어를 바꾸려면 MO2에서 재설치(덮어쓰기)한 뒤 게임을 다시 실행하세요.

### v0.47 주요 변경점

- **3대 프레임워크 독립 경로**: FOMOD 설치기에서 **SexLab 1.63**, **SexLab P+**, **OStim Standalone** 옵션을 각각 분리 제공해 설치 흐름이 한층 명확해졌습니다.
- **서큐버스 패널 및 문신 개선**: 패널 표시, 문신 규칙, 능력 설정을 다듬어 일상 조작이 더욱 편리해졌습니다.
- **안정적인 변신 복귀**: 변신 해제 시 상태 및 외형 복구 처리를 개선했습니다.

---

## 핵심 특징

- **흡수와 각성: 10단계 서큐버스 성장 체계**  
  상호작용으로 에너지를 흡수해 초급 서큐버스에서 10등급 「서큐버스 여신」까지 성장합니다. 전용 **서큐버스 패널**에서 성장 현황과 에너지 보유량, 파괴·환영·변화·회복 4대 학파 마법의 습득 조건을 한눈에 확인할 수 있습니다.
- **천의 모습: 높은 자유도의 변신 커스터마이징**  
  상의, 부츠, 장갑, 뿔, 꼬리, 날개를 부위별로 따로 조합할 수 있습니다. 패널에서 변신 시 키·가슴·엉덩이 비율을 직접 조절하고, PSQ가 관리하는 문신을 「변신 중에만 표시」로 설정할 수 있습니다. **Body Change NG**를 함께 사용하면 일반/변신 형태별로 체형과 스킨을 따로 지정할 수 있습니다.
- **손안의 마도서: 직관적인 서큐버스 패널**  
  복잡한 메뉴를 거치지 않고 패널에서 야간 시야, 변신/해제, FHU 소화 단축키를 바로 지정하세요. 물약 수동/자동 수령과 서큐버스 주스·독액 조합도 지원합니다(세부 설정은 MCM에서 조정 가능).
- **원하는 대로 확장하는 밤의 생태계**  
  본체만으로 권속화, 사역마 계약, 서큐버스 상인, 선택형 포만 모드를 즐길 수 있습니다. 비행 모드, TRX 후타나리 외형, 마법 이펙트 강화 등도 플레이 스타일에 맞춰 자유롭게 추가하세요.

📖 **[서큐버스 등급 및 능력 도감](docs/succubus-ranks.ko.md)** (기준 버전: v0.29)  
📖 **[서큐버스 마법 및 능력 안내](docs/succubus-spells.ko.md)** (기준 버전: v0.32, 일부 능력과 학습 방식은 이후 버전에서 조정됨)

---

## 선행 요구 사항

### 필수 환경

- **기본 및 네이티브**: Skyrim SE, 게임 버전에 정확히 맞는 **SKSE64** 및 **Address Library**, **SkyUI**, **PapyrusUtil**, **Heels Sound**.
- **상호작용 프레임워크(택 1)**: **SexLab SE 1.63**, **SexLab P+ 2.19.0**, 또는 **OStim Standalone 7.5.2a**(및 호환 버전). 선택한 프레임워크에 필요한 애니메이션과 선행 모드를 별도로 설치하세요.
- **흥분도 시스템(욕망 관련 기능 사용 시 필수)**: **SLO Aroused NG** 또는 **OSL Aroused** 등 호환 모드와 각 선행 모드.

> [!IMPORTANT]
> `v0.47`에는 서큐버스 패널, 변신 처리, 독립 의상 연동을 담당하는 C++ 네이티브 DLL이 함께 포함됩니다. 반드시 현재 게임 버전에 맞는 **SKSE64**와 **Address Library**를 설치해 주세요.

### 선택 확장 및 연동 (필요에 따라 설치)

독립 의상, 비행 등 확장 기능은 해당 모드 본체를 별도로 설치해야 합니다. 각 배포 페이지의 버전 요구 사항도 함께 확인하세요.

| 분류 | 해당 모드 및 안내 |
| --- | --- |
| **체형 및 의상** | RaceMenu, CBBE 3BA, XPMSSE, BodySlide, 의상 요구에 따른 CBPC 또는 FSMP. UBE 사용 시 UBE 대응 의상과 패치를 선택하세요. |
| **애니메이션** | Open Animation Replacer(OAR). 일부 독립 애니메이션은 별도 설치가 필요합니다. |
| **형태별 체형·스킨 전환** | **Body Change NG 1.3.8** 및 선행 모드. PSQ에 호환 파일이 포함되나 본체는 별도 설치해야 합니다. |
| **후타나리 외형** | **SOS - TRX - Futanari Addon** 및 선행 모드(미설치 시 기능 비활성화). |
| **비행** | **Wingflight** 또는 **OSYRN** 및 선행 모드. 별도 설치 후 해당 모드의 메뉴와 조작키를 사용합니다. |
| **마법 이펙트 호환** | 필요에 따라 **Mysticism 2.4.2** 또는 **Strange Runes 3.7.3**(일부 이펙트도 게임 버전에 맞는 Address Library 필요). |
| **에너지 감지 및 권속 눈** | **powerofthree's Papyrus Extender** 및 선행 모드. |
| **Apropos 2 연동** | SexLab / P+ 사용자는 설치 버전에 맞춰 「원본」과 「Patch 1.0023」 호환 컴포넌트 중 **하나만** 선택하세요. |
| **TDF 연동** | SexLab / P+ 사용자는 **TDF Enhanced Prostitution** 호환 컴포넌트를 선택할 수 있습니다(TDF 본체 별도 설치). |
| **기타 연동** | FHU, SLSO, EFF / NFF, iNeed, Mannaz 등을 필요에 따라 설치. |

---

## 설치, 업그레이드 및 제거

> [!WARNING]
> **기존 세이브 업그레이드 전 필수 백업**: 게임 내에서 모든 상호작용을 종료하고 변신 해제 및 착지 → 새 세이브 저장 → 해당 세이브의 `.ess` 및 `.skse` 파일 백업 → 게임 종료 순으로 진행하세요.

### 설치 및 업그레이드 순서

1. **선행 준비**: 필수 환경과 사용할 독립 의상·확장 모드를 먼저 설치합니다.
2. **MO2로 설치**: `v0.47`을 설치하고 **구버전 PSQ와 기존 누적 패치를 비활성화**하세요. FOMOD 마법사에서 언어, 프레임워크(SexLab 1.63 / SexLab P+ / OStim), 패널 해상도, 의상 프로젝트를 선택합니다.
3. **플러그인 활성화**: 본체와 함께 설치되는 `PSQ External Resume.esp`를 활성화하세요(완전판 ZIP 수동 설치는 압축 파일 내 안내 참조).
4. **BodySlide 빌드 및 확인**: 설치한 독립 의상에 대응하는 PSQ 의상을 BodySlide에서 본인 체형 프리셋에 맞춰 빌드합니다. **체형 전환 기능을 사용한다면 반드시 `Build Morphs`를 체크**하세요. 게임 실행 후 PSQ MCM 호환 페이지에서 인식 상태를 확인합니다.

### 안전한 제거

제거 전 변신과 상호작용을 종료하고 개인 보관함의 아이템을 회수한 뒤, MCM 「스위치」 페이지에서 **제거 준비**를 실행하세요. 만일을 대비해 정리 전 세이브를 보관해 두는 것을 권장합니다.

---

## 변신 의상 다운로드

PSQ 본체에는 **Hiroshi / X 서큐버스** 변신 리소스가 기본 포함되어 있습니다. 아래 독립 의상은 취향에 따라 선택 설치하면 됩니다(일부 페이지는 로그인 또는 성인 콘텐츠 표시 설정이 필요합니다).

| 의상 이름 | 다운로드 페이지 | 설치 팁 |
| --- | --- | --- |
| **DX Succubus** | [SE 원본](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 버전](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 버전](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 원본이 기본 리소스를 제공합니다. CBBE / UBE 사용자는 각 페이지 안내에 따라 체형 버전을 함께 설치하세요. |
| **Helena Succubus** | [의상 페이지](https://rektas.wixsite.com/website/post/helena-succubus) | 본인 체형에 맞는 SE 버전을 선택하세요. |
| **SucubusSister Shinano** | [lilyrim 배포 페이지](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 페이지 안내에 따라 체형 및 물리 선행을 설치하세요. |
| **TERA Succubus Armor (Harry TERA)** | [제작자 페이지](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 이식 페이지](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 페이지의 설치 방법과 선행 요구 사항을 따르세요. |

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
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 제작자 및 기여자** — 형태별 체형·스킨 전환 프레임워크.
- **TRX Futanari SOS Addon 제작자 및 기여자** — 후타나리 장비 및 텍스처 리소스.
- **모든 의상, 애니메이션, 메쉬, 텍스처, 사운드, 프레임워크 및 호환 모드 제작자** — 훌륭한 작품에 감사드립니다.
- **[yuboge](https://github.com/yuboge) 및 [DouerGan](https://github.com/DouerGan)** — 버그 제보, 분석, 수정 제안에 깊이 감사드리며, 문제를 제보해 주신 모든 플레이어께도 감사드립니다.
- **StoneAR-Tank** — PSQ Reburn 리워크 개발, 통합 및 배포(진화 문양은 AI 보조 디자인 적용).

*각 리소스의 권리와 라이선스는 해당 원작자에게 귀속됩니다.*

---

## 프로젝트 후원

PSQ Reburn은 무료로 배포됩니다. 이 밤의 여정이 즐거우셨다면 [Patreon](https://www.patreon.com/c/StoneAS) 또는 [Afdian(爱发电)](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link)을 통해 후원해 주시면 큰 힘이 됩니다. 감사합니다!
