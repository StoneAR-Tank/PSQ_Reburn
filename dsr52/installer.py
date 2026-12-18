"""Create the DSR option and a manual component with identical contents."""
from xml.etree import ElementTree as ET
from pathlib import Path
import hashlib,json
here=Path(__file__).resolve().parent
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
      'v0.52 已整合 Aura51 的翼光、音效和纹身双通道。DSR 玩家先在人形下另存，再让 PSQ 覆盖 DSR 的四份控制脚本。进入魅魔面板的「进阶设置 → DSR · 双形态」选择部件来源。'),
'EN':('Race compatibility','Skip','PSQ dual forms','PSQ dual forms + original DSR 3BA',
      'Choose this without Daedra Seducers Redux 1.4.1. Keep the normal PSQ workflow.',
      'Install Daedra Seducers Redux 1.4.1 separately. Let the PSQ scripts win. For Default Body and custom builds. Each form has its own face. PSQ manages transformations and tattoos. Custom private bodies keep their shape.',
      'Includes the bridge. Only for the original 3BA meshes shipped with DSR. Redirects body, hands and feet to DSR morph files. Choose the previous option for BodySlide builds, Female Hands Redone, BHUNP or UBE.',
      'v0.52 includes Aura51 wing effects, audio and tattoo lighting. Save in human form before upgrading. Let PSQ win all four DSR script conflicts. Set sources in Advanced → DSR · Forms.'),
'JP':('種族互換','インストールしない','PSQ で二形態を管理','PSQ で二形態を管理 + DSR 標準 3BA',
      'Daedra Seducers Redux 1.4.1 を使用しない場合はこちら。通常の PSQ の動作を維持します。',
      'Daedra Seducers Redux 1.4.1 が別途必要です。PSQ のスクリプトを優先してください。Default Body と独自の体型に対応。顔は形態別に編集できます。変身と紋様は PSQ が管理し、専用の独自体型は維持します。',
      '上記の互換機能を含みます。DSR 同梱の 3BA 専用です。胴体、手、足の TRI 参照を修正します。独自の BodySlide、Female Hands Redone、BHUNP、UBE は一つ上を選択してください。',
      'v0.52 は Aura51 の翼の光、効果音と紋様の発光を統合しました。更新前に人間形態で別のセーブを作り、DSR と競合する 4 本のスクリプトは PSQ を優先してください。詳細設定の DSR で各部位を選択できます。'),
'TW':('種族相容','不安裝','PSQ 接管雙形態','PSQ 接管雙形態 + DSR 原裝 3BA',
      '沒有啟用 Daedra Seducers Redux 1.4.1 時請選此項。保留 PSQ 預設流程。',
      '請另裝 Daedra Seducers Redux 1.4.1，並優先使用 PSQ 的指令碼。適用於 Default Body 與自建身體。人類與魅魔分開捏臉，由 PSQ 管理變身、解除與紋身。自建獨立身體保留原身形。',
      '包含以上相容功能。僅適用於 DSR 原裝 3BA。修正軀幹、手腳的 TRI 路徑。自建 BodySlide、Female Hands Redone、BHUNP 或 UBE 請選上一項。',
      'v0.52 已整合 Aura51 的翼光、音效與紋身雙通道發光。請在人形下另存，再讓 PSQ 覆蓋 DSR 的四份控制指令碼。在進階設定的 DSR 頁選擇各部位來源。'),
'KR':('종족 호환','설치 안 함','PSQ 두 형태 관리','PSQ 두 형태 관리 + DSR 기본 3BA',
      'Daedra Seducers Redux 1.4.1을 사용하지 않는 경우 선택하세요. PSQ 기본 동작을 유지합니다.',
      'Daedra Seducers Redux 1.4.1을 별도로 설치하고 PSQ 스크립트를 우선 적용하세요. Default Body 및 사용자 체형용입니다. 두 얼굴은 따로 편집하며 PSQ가 변신과 문신을 관리합니다. 별도 제작한 종족 전용 체형을 유지합니다.',
      '위의 호환 기능을 포함합니다. DSR에 포함된 기본 3BA 전용입니다. 몸과 손발의 TRI 경로를 수정합니다. 직접 만든 BodySlide, Female Hands Redone, BHUNP, UBE 사용자는 위 항목을 선택하세요.',
      'v0.52에는 Aura51의 날개 효과, 음향, 문신 발광이 포함됩니다. 인간 상태에서 새 슬롯에 저장하고 DSR과 겹치는 스크립트 4개는 PSQ를 우선 적용하세요. 고급 설정의 DSR 탭에서 각 부위를 선택할 수 있습니다.')
}
readme={'043':'CN','044':'EN','047':'JP','050':'TW','053':'KR'}
def module(blob):
    ET.register_namespace('xsi','http://www.w3.org/2001/XMLSchema-instance')
    doc=ET.fromstring(blob)
    assert doc.findtext('moduleName')=='PSQ Reburn v0.51'
    doc.find('moduleName').text='PSQ Reburn v0.52'
    steps=doc.find('installSteps')
    assert steps.get('order')=='Explicit' and len(steps)==52
    for lang,words in labels.items():
        p=ET.SubElement(steps,'installStep',name=words[0]+' · DSR 1.4.1')
        visible=ET.SubElement(p,'visible',operator='And')
        ET.SubElement(visible,'flagDependency',flag='Lang',value=lang)
        gs=ET.SubElement(p,'optionalFileGroups',order='Explicit')
        g=ET.SubElement(gs,'group',name='Daedra Seducers Redux 1.4.1',type='SelectExactlyOne')
        ps=ET.SubElement(g,'plugins',order='Explicit')
        for i in range(3):
            opt=ET.SubElement(ps,'plugin',name=words[1+i])
            ET.SubElement(opt,'description').text=words[4+i]
            if i:
                files=ET.SubElement(opt,'files')
                ET.SubElement(files,'folder',source=bridge,destination='',priority='210')
                if i==2:ET.SubElement(files,'folder',source=stock,destination='',priority='211')
            descriptor=ET.SubElement(opt,'typeDescriptor')
            if not i:
                ET.SubElement(descriptor,'type',name='Recommended')
            else:
                deps=ET.SubElement(descriptor,'dependencyType')
                ET.SubElement(deps,'defaultType',name='NotUsable')
                pat=ET.SubElement(ET.SubElement(deps,'patterns'),'pattern')
                conditions=ET.SubElement(pat,'dependencies',operator='And')
                ET.SubElement(conditions,'fileDependency',file=esp,state='Active')
                ET.SubElement(pat,'type',name='Optional')
    ET.indent(doc,space='  ')
    return ET.tostring(doc,encoding='utf-8',xml_declaration=True)
def info(blob):
    doc=ET.fromstring(blob)
    doc.find('Name').text='PSQ Reburn v0.52'
    doc.find('Version').text='0.52'
    desc=doc.find('Description')
    desc.text=desc.text.replace('v0.51','v0.52')+' | Aura51 | Optional Daedra Seducers Redux 1.4.1 dual forms, with a separate stock 3BA option.'
    return ET.tostring(doc,encoding='utf-8',xml_declaration=True)
def manifest(d,stem):
    name='SKSE/Plugins/PSQ/'+stem+'.manifest.json'
    checks={k:hashlib.sha256(v).hexdigest() for k,v in sorted(d.items())}
    return {**d,name:json.dumps(checks,indent=2,ensure_ascii=False).encode()+b'\n'}
def note(key,body):
    words=labels[readme.get(key.split('/Group')[-1][:3],'CN')]
    text=body.decode('utf-8-sig').replace('v0.51','v0.52')
    top,rest=text.split('\n',1)
    add=words[7]+'\n\n'+words[5]+'\n\n'+words[6]+'\n\nDocs/PSQ-DSR52.md'
    if key.endswith('README-完整版.md'):
        add+='\n\n手动安装时先选择一套框架与语言。启用 DSR 时，把「组件/20_Options/97-DaedraSeducersRedux/Bridge」内的文件放入 PSQ 根目录。只有原配 3BA 需要再叠加同级的「Stock3BA」。不要把整个组件目录复制到游戏中。'
    if key=='PSQ-v0.51-README.md':add+='\n\n'+labels['EN'][7]
    return (top+'\n\n'+add+'\n'+rest).encode('utf-8')
def version(payload):
    v=json.loads(payload)
    assert v['version']=='0.51' and not v['runtime_acceptance_complete']
    if 'framework' in v and 'mcm_version' not in v:assert 'ostim' in str(v['framework']).lower()
    else:assert v['mcm_version']==151
    v.update(version='0.52',date='2026-12-18',display_version='v0.52',internalBuild='DSR52',appearance_api=69,
        aura51_integrated=True,dsr52=dict(optional=True,requires=esp,edition='1.4.1',
        faces='human+daedra',profile_record='PSQA/DSR2',stock_3ba='explicit option only',default=False))
    return json.dumps(v,ensure_ascii=False,indent=2).encode()+b'\n'
