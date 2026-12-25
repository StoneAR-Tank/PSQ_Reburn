"""DSR installation contract for the current FOMOD and manual build."""
import hashlib,json
root='20_Options/97-DaedraSeducersRedux'
bridge=root+'/Bridge'
stock=root+'/Stock3BA'
flag='SKSE/Plugins/PSQ/DaedraSeducersRedux141.enabled'
guide='Docs/PSQ-DSR52.md'
esp='DaedraSeducerRace.esp'
labels={
'CN':('种族兼容','不安装','PSQ 接管双形态','PSQ 接管双形态 + DSR 原配 3BA',
      '没有启用 Daedra Seducers Redux 1.4.1 时选此项。保留 PSQ 默认行为。',
      '需要另装 Daedra Seducers Redux 1.4.1，PSQ 的脚本须优先。适用于 Default Body 和自建身体。人类与魅魔分别捏脸，变身、解除和纹身由 PSQ 统一管理。自建独立身体保留原身形。',
      '包含上面的兼容内容。仅限 DSR 安装包原配 3BA。修正独立躯干、手和脚的 TRI 路径。使用自建 BodySlide、Female Hands Redone、BHUNP 或 UBE 时请选上一项。',
      'v0.53 已整合 Aura51 的翼光、音效和纹身双通道。DSR 玩家先在人形下另存，再让 PSQ 覆盖 DSR 的四份控制脚本。在「变身设置 → 部位设置」按部位选择来源。脸型与发型在「头部 → 发型」，爪在「手套」。'),
'EN':('Race compatibility','Skip','PSQ dual forms','PSQ dual forms + original DSR 3BA',
      'Choose this without Daedra Seducers Redux 1.4.1. Keep the normal PSQ workflow.',
      'Install Daedra Seducers Redux 1.4.1 separately. Let the PSQ scripts win. For Default Body and custom builds. Each form has its own face. PSQ manages transformations and tattoos. Custom private bodies keep their shape.',
      'Includes the bridge. Only for the original 3BA meshes shipped with DSR. Redirects body, hands and feet to DSR morph files. Choose the previous option for BodySlide builds, Female Hands Redone, BHUNP or UBE.',
      'v0.53 includes Aura51 wing effects, audio and tattoo lighting. Save in human form before upgrading. Let PSQ win all four DSR script conflicts. Choose each source under Transformation → Parts. Find face presets under Head → Hair and claws under Gloves.'),
'JP':('種族互換','インストールしない','PSQ で二形態を管理','PSQ で二形態を管理 + DSR 標準 3BA',
      'Daedra Seducers Redux 1.4.1 を使用しない場合はこちら。通常の PSQ の動作を維持します。',
      'Daedra Seducers Redux 1.4.1 が別途必要です。PSQ のスクリプトを優先してください。Default Body と独自の体型に対応。顔は形態別に編集できます。変身と紋様は PSQ が管理し、専用の独自体型は維持します。',
      '上記の互換機能を含みます。DSR 同梱の 3BA 専用です。胴体、手、足の TRI 参照を修正します。独自の BodySlide、Female Hands Redone、BHUNP、UBE は一つ上を選択してください。',
      'v0.53 は Aura51 の翼の光、効果音と紋様の発光を統合しました。更新前に人間形態で別のセーブを作り、DSR と競合する 4 本のスクリプトは PSQ を優先してください。「変身設定 → 部位設定」で部位ごとに選択します。顔と髪は「頭部 → 髪型」、爪は「手袋」にあります。'),
'TW':('種族相容','不安裝','PSQ 接管雙形態','PSQ 接管雙形態 + DSR 原裝 3BA',
      '沒有啟用 Daedra Seducers Redux 1.4.1 時請選此項。保留 PSQ 預設流程。',
      '請另裝 Daedra Seducers Redux 1.4.1，並優先使用 PSQ 的指令碼。適用於 Default Body 與自建身體。人類與魅魔分開捏臉，由 PSQ 管理變身、解除與紋身。自建獨立身體保留原身形。',
      '包含以上相容功能。僅適用於 DSR 原裝 3BA。修正軀幹、手腳的 TRI 路徑。自建 BodySlide、Female Hands Redone、BHUNP 或 UBE 請選上一項。',
      'v0.53 已整合 Aura51 的翼光、音效與紋身雙通道發光。請在人形下另存，再讓 PSQ 覆蓋 DSR 的四份控制指令碼。在「變身設定 → 部位設定」個別選擇來源。臉型與髮型在「頭部 → 髮型」，爪在「手套」。'),
'KR':('종족 호환','설치 안 함','PSQ 두 형태 관리','PSQ 두 형태 관리 + DSR 기본 3BA',
      'Daedra Seducers Redux 1.4.1을 사용하지 않는 경우 선택하세요. PSQ 기본 동작을 유지합니다.',
      'Daedra Seducers Redux 1.4.1을 별도로 설치하고 PSQ 스크립트를 우선 적용하세요. Default Body 및 사용자 체형용입니다. 두 얼굴은 따로 편집하며 PSQ가 변신과 문신을 관리합니다. 별도 제작한 종족 전용 체형을 유지합니다.',
      '위의 호환 기능을 포함합니다. DSR에 포함된 기본 3BA 전용입니다. 몸과 손발의 TRI 경로를 수정합니다. 직접 만든 BodySlide, Female Hands Redone, BHUNP, UBE 사용자는 위 항목을 선택하세요.',
      'v0.53에는 Aura51의 날개 효과, 음향, 문신 발광이 포함됩니다. 인간 상태에서 새 슬롯에 저장하고 DSR과 겹치는 스크립트 4개는 PSQ를 우선 적용하세요. 변신 설정 → 부위 설정에서 부위별로 선택합니다. 얼굴과 머리는 머리 → 헤어스타일에서, 발톱은 장갑에서 설정합니다.')
}
def manifest(d,stem):
    name='SKSE/Plugins/PSQ/'+stem+'.manifest.json'
    checks={k:hashlib.sha256(v).hexdigest() for k,v in sorted(d.items())}
    return {**d,name:json.dumps(checks,indent=2,ensure_ascii=False).encode()+b'\n'}
