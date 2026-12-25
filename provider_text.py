"""Player-facing provider names. The old translation keys remain save compatible."""
import re
LANG={'sc':'CN','en':'EN','ja':'JP','tw':'TW','ko':'KR'}
PROVIDER={'BC':'Body Change NG 1.3.8','O':'OBody NG + OSkin NG'}
LABELS={
'CN':('变身身形与皮肤','需另装 Body Change NG 1.3.8。让 PSQ 提供的接口覆盖原文件。仅此选项可使用后面的 TRX 皮肤包。',
      '需另装 OBody NG 5.3.2 和 OSkin NG 1.3.0，停用 Body Change NG。请先解除变身再切换，随后在魅魔面板选择预设和皮肤。',
      '全身进化会覆盖其他所有 PSQ 纹身。关闭后可恢复原来的选择。2 级出现手纹，3 级出现面纹。适用于 3BA。'),
'EN':('Transformation body and skin','Install Body Change NG 1.3.8 separately. Let the PSQ interface win conflicts. Only this choice offers the TRX skin pack.',
      'Install OBody NG 5.3.2 and OSkin NG 1.3.0 separately. Disable Body Change NG. Revert before switching and choose your preset and skin in the PSQ panel.',
      'Full-body progression replaces all other PSQ tattoos while enabled. Hand markings start at level 2 and face markings at level 3. Designed for 3BA.'),
'JP':('変身時の体型とスキン','Body Change NG 1.3.8 を別途導入し、PSQ の連携ファイルを優先してください。TRX スキンを選べるのはこの構成だけです。',
      'OBody NG 5.3.2 と OSkin NG 1.3.0 を別途導入し、Body Change NG を無効にします。変身を解除してから切り替え、PSQ の画面でプリセットとスキンを選んでください。',
      '全身の進化を有効にすると、他の PSQ タトゥーはすべて非表示になります。手はレベル 2、顔はレベル 3 からです。3BA 用です。'),
'TW':('變身身形與皮膚','需另裝 Body Change NG 1.3.8，讓 PSQ 的介面檔優先。僅此選項可使用後面的 TRX 皮膚包。',
      '需另裝 OBody NG 5.3.2 和 OSkin NG 1.3.0，停用 Body Change NG。請先解除變身再切換，隨後在魅魔面板選擇預設與皮膚。',
      '全身進化會覆蓋其他所有 PSQ 紋身。關閉後可恢復原本的選擇。2 級出現手紋，3 級出現面紋。適用於 3BA。'),
'KR':('변신 체형 및 피부','Body Change NG 1.3.8을 별도로 설치하고 PSQ 연동 파일을 우선 적용하세요. 이 선택지에서만 TRX 피부 팩을 선택할 수 있습니다.',
      'OBody NG 5.3.2와 OSkin NG 1.3.0을 별도로 설치하고 Body Change NG를 끄세요. 변신을 해제한 후 전환하고 PSQ 패널에서 프리셋과 피부를 선택하세요.',
      '전신 진화가 켜진 동안에는 다른 모든 PSQ 문신이 숨겨집니다. 손 문신은 2레벨, 얼굴 문신은 3레벨에 나타납니다. 3BA용입니다.')}
# These ten messages otherwise direct OBody users to install the wrong DLL.
KEYS=['TransformBodyInfo','CompatBodyRuntime','CompatPresetIndex','CompatTransformNotesInfo','BCNGMissing','BCNGAPIMissing','BCNGBusy','BCNGReady','BCNGUninstallPending','BCNGRequirementInfo']
MESSAGES={
'CN':['用 OBody 切换变身身形，解除变身时恢复原身形。','OBody 和 OSkin','OBody 身形预设','请在魅魔面板选择变身身形和皮肤。','未检测到 OBody 或 OSkin','请检查 OBody 和 OSkin 的版本','外观正在切换，请稍候','身形与皮肤已就绪','正在恢复原外观，请稍候。'],
'EN':['OBody restores your original preset when you revert.','OBody and OSkin','OBody presets','Choose your body and skin in the PSQ panel.','OBody or OSkin missing','Check the OBody and OSkin versions.','Appearance change in progress','Body and skin ready','Restoring your appearance. Please wait.'],
'JP':['変身を解除すると元の体型に戻ります。','OBody と OSkin','OBody プリセット','PSQ 画面で体型とスキンを選択します。','OBody または OSkin がありません','OBody と OSkin のバージョンを確認してください。','外見を変更中です','体型とスキンの準備完了','元の外見に戻しています。'],
'TW':['解除變身時，OBody 會還原原本的預設。','OBody 與 OSkin','OBody 身形預設','請在魅魔面板選擇變身身形與皮膚。','未偵測到 OBody 或 OSkin','請檢查 OBody 與 OSkin 的版本','外觀正在切換，請稍候','身形與皮膚已就緒','正在還原外觀，請稍候。'],
'KR':['변신을 해제하면 원래 체형으로 돌아옵니다.','OBody 및 OSkin','OBody 프리셋','PSQ 패널에서 체형과 피부를 선택하세요.','OBody 또는 OSkin을 찾을 수 없음','OBody 및 OSkin 버전을 확인하세요.','외형 변경 중','체형 및 피부 준비 완료','원래 외형을 복원하고 있습니다.']}
def translate(k,raw):
    lang={'Group045':'EN','Group048':'JP','Group051':'TW','Group054':'KR'}.get(k.split('/')[2],'CN')
    labels=dict(zip(('$PSQ_'+name for name in KEYS),MESSAGES[lang]+['OBody NG 5.3.2 + OSkin NG 1.3.0'],strict=True))
    assert raw.startswith(b'\xff\xfe')
    lines=raw[2:].decode('utf-16-le').splitlines(keepends=True)
    found=set()
    for i,line in enumerate(lines):
        key=line.partition('\t')[0]
        if key in labels:
            found.add(key)
            lines[i]=key+'\t'+labels[key]+line[len(line.rstrip('\n\r')):]
    assert found==labels.keys(),(k,labels.keys()-found)
    return b'\xff\xfe'+''.join(lines).encode('utf-16-le')

DSR_OPTIONAL={
    'CN':'可选联动。已安装 Daedra Seducers Redux 1.4.1 的玩家请让 PSQ 脚本优先。仅原配 3BA 选择模型修正。',
    'EN':'Optional. If using Daedra Seducers Redux 1.4.1, let PSQ scripts win. Choose the mesh fix only for the bundled 3BA body.',
    'JP':'任意です。Daedra Seducers Redux 1.4.1 を使う場合は PSQ のスクリプトを優先し、同梱の 3BA のみモデル修正を選択してください。',
    'TW':'選用相容功能。已安裝 Daedra Seducers Redux 1.4.1 的玩家請讓 PSQ 指令碼優先。僅原裝 3BA 選擇模型修正。',
    'KR':'선택 사항입니다. Daedra Seducers Redux 1.4.1 사용 시 PSQ 스크립트를 우선하세요. 동봉된 기본 3BA만 메시 수정을 선택하세요.'}
def refresh_intro(raw,lang):
    text=raw.decode('utf-8-sig').replace('\r\n','\n')
    title,sep,body=text.partition('\n')
    old,marker,rest=body.partition('Docs/PSQ-DSR52.md')
    assert sep and marker and 'Aura51' in old and 'Daedra Seducers Redux' in old
    content=rest.partition('### v0.52 · B06')[0].strip()
    return title.replace('v0.52','v0.53')+'\n\n'+DSR_OPTIONAL[lang]+' \u00b7 '+marker+'\n\n'+content+'\n'

def ostim_guide(lang,branch):
    _,bc,ob,tip=LABELS[lang]
    return ('# PSQ Reburn v0.53 · OStim Standalone\n\n**'+PROVIDER[branch]+'**\n\n'+
            (bc if branch=='BC' else ob)+'\n\n'+tip+'\n\n'+DSR_OPTIONAL[lang]+
            ' · Docs/PSQ-DSR52.md\n\n[PSQ Reburn](https://github.com/StoneAR-Tank/PSQ_Reburn)\n').encode('utf8')

def guide(k,branch,raw):
    lang={'Group044':'EN','Group047':'JP','Group050':'TW','Group053':'KR'}.get(k.split('/')[2],'CN')
    text=refresh_intro(raw,lang)
    if lang=='CN':
        text=re.sub(r'(?m)^- \*\*Body Change .*$', '', text)
    else:
        cutoff={'EN':' The optional Body Change','JP':'Body Change 連携','TW':'Body Change 選項','KR':' Body Change NG로'}[lang]
        text=re.sub(re.escape(cutoff)+r'[^\r\n]*','',text)
    _,bc,ob,tip=LABELS[lang]
    note='\n\n**'+PROVIDER[branch]+'**\n\n'+(bc if branch=='BC' else ob)+'\n\n'+tip+'\n\n'
    title,sep,body=text.partition('\n')
    return (title+note+body.lstrip('\r\n')).encode('utf8')
