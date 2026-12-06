# PSQ Reburn

[简体中文](README.md) | [繁體中文](README.zh-TW.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

PSQ Reburn은 《The Elder Scrolls V: Skyrim Special Edition》의 서큐버스 시스템 모드입니다. PSQ PlayerSuccubusQuest와 기존 중국어 번역 및 통합판을 바탕으로 제작했습니다.

서큐버스가 되어 일반 모습과 서큐버스 모습 사이를 전환하고, 에너지를 흡수해 성장하며, 원하는 외형과 의상을 조합할 수 있습니다.

**현재 버전: v0.47**

[PSQ Reburn 다운로드](https://github.com/StoneAR-Tank/PSQ_Reburn/releases/tag/v0.47)

다운로드 페이지에서 완전판 ZIP과 FOMOD 설치 파일을 제공합니다. 일반적으로 FOMOD를 사용하여 필요한 구성 요소를 선택하는 것을 권장합니다. 완전판에는 수동으로 선택할 수 있는 구성 요소가 들어 있습니다. 독립 의상, 비행 및 기타 선택 기능을 사용하려면 해당 모드를 별도로 설치해야 합니다.

**게임 언어:** 설치할 때 중국어 간체, 영어, 일본어, 중국어 번체 또는 한국어를 선택할 수 있습니다. 언어를 바꾸려면 MO2에서 다시 설치하고 게임을 재시작하세요.

## v0.47 주요 변경 사항

이번 업데이트는 서큐버스 패널, 문신과 능력 설정을 조정하고 변신 복귀 처리를 개선합니다. 설치 프로그램에서 SexLab 1.63, SexLab P+, OStim Standalone을 각각 선택할 수 있습니다.

## 주요 기능

- **서큐버스 성장.** 에너지를 흡수해 최대 10레벨까지 성장하고 능력을 해금합니다. 패널에서 성장과 에너지, 파괴·환영·변화·회복 주문의 습득 조건을 확인할 수 있습니다.
- **변신 외형.** 상의, 부츠, 장갑, 뿔, 꼬리, 날개를 따로 고릅니다. 키와 가슴·엉덩이 비율을 조절하고 PSQ 문신을 변신 중에만 표시할 수 있습니다. Body Change NG를 쓰면 모습별 체형과 피부도 고를 수 있습니다.
- **패널에서 바로 쓰기.** 야간 시야, 변신과 해제, FHU 소화에 단축키를 지정합니다. 물약을 직접 또는 자동으로 받고, 서큐버스 체액과 독액도 만들 수 있습니다. 나머지 설정은 MCM에서 변경합니다.
- **선택 기능.** 권속, 사역마, 상인, 포만 모드를 사용할 수 있습니다. 비행, TRX 외형, 주문 효과는 해당 모드를 추가해 사용합니다.

📖 [서큐버스 등급 및 능력 표](docs/succubus-ranks.ko.md) (v0.29)

📖 [서큐버스 마법 안내](docs/succubus-spells.ko.md) (v0.32 기준이며, 일부 능력과 마법 습득 방식은 이후 버전에서 변경되었습니다)

## 선행 모드

Skyrim Special Edition, 게임 버전에 맞는 SKSE64와 Address Library, SkyUI, PapyrusUtil, Heels Sound가 필요합니다. SexLab SE 1.63, P+ 2.19.0 또는 OStim Standalone 7.5.2a와 호환 버전 중 하나를 선택하고 필요한 애니메이션과 선행 모드를 별도로 설치하세요.

흥분도 관련 기능에는 SLO Aroused NG 또는 OSL Aroused 같은 호환 모드와 해당 모드의 선행 조건도 필요합니다.

### 필요에 따라 설치

- **바디와 의상**: RaceMenu, CBBE 3BA, XPMSSE, BodySlide 및 의상에서 요구하는 CBPC 또는 FSMP. UBE 바디를 사용한다면 UBE에 맞는 의상과 패치를 선택하세요.
- **애니메이션**: Open Animation Replacer(OAR). 일부 독립 애니메이션은 별도로 설치해야 합니다.
- **체형과 피부 전환**: Body Change NG 1.3.8 및 그 선행 모드. PSQ가 호환 파일을 제공하지만 Body Change NG 본체는 별도로 설치해야 합니다.
- **후타나리 외형**: SOS - TRX - Futanari Addon 및 그 선행 모드. 설치하지 않으면 해당 기능을 사용할 수 없습니다.
- **비행**: Wingflight 또는 OSYRN 및 그 선행 모드. 별도로 설치하고 해당 모드의 메뉴와 단축키를 사용하세요.
- **마법 외형 호환성**: 필요에 따라 Mysticism 2.4.2 또는 Strange Runes 3.7.3을 설치하세요. 일부 효과에는 게임 버전에 맞는 Address Library도 필요합니다.
- **에너지 감지, 권속의 눈 등**: powerofthree's Papyrus Extender 및 그 선행 모드.
- **TDF 연동**: SexLab / P+ 사용자는 TDF Enhanced Prostitution 호환 구성 요소를 선택할 수 있습니다. TDF는 별도로 설치하세요.
- **기타 연동**: FHU, SLSO, EFF/NFF, iNeed, Mannaz 등을 필요에 따라 설치할 수 있습니다.

모든 선행 모드는 게임 버전에 맞는 것을 선택하고 각 페이지의 설치 조건을 확인하세요.

SexLab / P+에서 Apropos 2를 사용한다면 원본 또는 Patch 1.0023에 맞는 구성 요소 하나를 선택하세요.

## 설치 및 업데이트

1. 기존 세이브를 업데이트할 때는 상호작용을 끝내고 변신을 해제한 뒤 착지합니다. 저장하고 .ess와 짝이 되는 .skse를 백업한 다음 게임을 종료합니다.
2. 선행 모드와 v0.47을 MO2로 설치하고 이전 PSQ와 누적 패치를 끕니다. FOMOD에서 언어와 사용 중인 SexLab 1.63, SexLab P+ 또는 OStim을 선택한 뒤 패널과 의상 프로젝트를 고릅니다. 함께 설치되는 PSQ External Resume.esp를 활성화하세요. 수동 설치는 완전판 ZIP의 설명을 참고하세요.
3. 사용할 원본 의상을 설치하고 BodySlide에서 체형에 맞춰 빌드합니다. 체형 전환을 쓴다면 Build Morphs를 켜고, 게임을 시작한 뒤 PSQ MCM에서 호환 상태를 확인합니다.

삭제하기 전에는 변신과 상호작용을 종료하고 개인 보관함의 물품을 회수한 다음, MCM 스위치 페이지에서 제거 준비를 실행하세요. 정리 전 세이브를 보관하는 것을 권장합니다.

## 의상 다운로드

원하는 의상만 선택하면 되며 전부 설치할 필요는 없습니다. 일부 페이지는 로그인이나 성인 콘텐츠 표시 설정이 필요할 수 있습니다.

| 의상 | 다운로드 페이지 | 설치 안내 |
| --- | --- | --- |
| DX Succubus | [SE 원본](https://www.nexusmods.com/skyrimspecialedition/mods/36642) · [CBBE 버전](https://www.nexusmods.com/skyrimspecialedition/mods/36619) · [UBE 버전](https://www.nexusmods.com/skyrimspecialedition/mods/116652) | 원본은 기본 리소스를 제공합니다. CBBE 또는 UBE 사용자는 각 페이지의 안내에 따라 해당 바디 버전을 설치하세요. |
| Helena Succubus | [의상 페이지](https://rektas.wixsite.com/website/post/helena-succubus) | 사용하는 바디에 맞는 SE 버전을 선택하세요. |
| SucubusSister Shinano | [lilyrim 배포 페이지](https://www.patreon.com/u11199437/posts/free-shinano-117275572) | 페이지에 명시된 바디 및 물리 선행 조건을 설치하세요. |
| TERA Succubus Armor(Harry TERA) | [제작자 페이지](https://www.patreon.com/posts/tera-succubus-18130754) · [SE 이식판](https://www.daymarrworkshop.com/post/tera-succubus-armor-cbbe-tbd-se) | 각 페이지의 설치 조건과 선행 모드를 확인하세요. |

Hiroshi/X 서큐버스 변신 리소스는 PSQ 본체에 포함되어 있습니다.

의상을 설치한 후 PSQ의 MCM 호환성 페이지에서 인식 여부를 확인할 수 있습니다. BodySlide에서 사용하는 바디의 프리셋을 선택하고 해당 PSQ 의상을 빌드할 때 **Build Morphs**를 체크하세요.

## 권장 MO2 순서

MO2 **왼쪽 목록**을 위에서 아래로 배치합니다. 같은 파일이 있으면 보통 아래쪽 모드가 우선합니다.

1. 선행 모드, 체형, 스켈레톤, 물리 모드.
2. 선택한 SexLab, P+ 또는 OStim, 애니메이션과 사용하는 흥분도 모드.
3. 사용하는 Body Change NG, TRX와 독립 의상.
4. **PSQ Reburn**. 관련 파일은 PSQ 쪽이 우선합니다.
5. 현재 버전에 맞는 패치와 새 BodySlide 출력.
6. 사용하는 경우 Wingflight 또는 OSYRN. 비행 모드의 Wingflight.dll을 우선합니다.

**오른쪽 목록**에서는 설치한 구성 요소의 플러그인을 켜고 누락된 마스터가 없는지 확인합니다. 어떤 파일이 우선하는지는 MO2 충돌 탭에서 확인할 수 있습니다.

## 추가 정보

v0.47의 필수 C++ 네이티브 구성 요소는 본체와 함께 설치되며 서큐버스 패널, 변신, 독립 의상 연동에 사용됩니다. 게임 버전에 맞는 SKSE64와 Address Library를 설치하세요.

## 크레딧

- **ojanen** — [PSQ PlayerSuccubusQuest for SexLab](https://www.loverslab.com/files/file/667-psq-playersuccubusquest-for-sexlab/) 원작.
- **PSQ 중국어 번역 및 통합판 제작자와 기여자** — 기존 번역과 통합 작업에 감사드립니다.
- **零式** — 이전 PSQ 중국어 번역.
- **[Body Change NG](https://github.com/compilecraftworks/Body-Change-NG) 제작자와 기여자** — 체형과 피부 관리.
- **TRX Futanari SOS Addon 제작자와 기여자** — 후타나리 장비와 텍스처 리소스.
- **의상, 애니메이션, 모델, 텍스처, 사운드, 프레임워크 및 기타 호환 모드의 제작자와 기여자** — 여러분의 작업에 감사드립니다.
- **[yuboge](https://github.com/yuboge)와 [DouerGan](https://github.com/DouerGan)** — 문제 제보와 분석, 수정 제안에 감사드립니다. 문제를 제보하고 모드 개선을 도와주시는 모든 분께도 감사드립니다.
- **StoneAR-Tank** — PSQ Reburn 수정, 통합 및 배포. 진화 문양 디자인에는 AI를 보조적으로 사용했습니다.

각 리소스의 권리와 라이선스는 원작자에게 있습니다.

## 프로젝트 지원

PSQ Reburn은 무료로 배포됩니다. 프로젝트가 마음에 드셨다면 [Patreon](https://www.patreon.com/c/StoneAS) 또는 [Afdian](https://afdian.com/a/stonear?utm_source=copylink&utm_medium=link)을 통한 후원을 환영합니다. 감사합니다!
