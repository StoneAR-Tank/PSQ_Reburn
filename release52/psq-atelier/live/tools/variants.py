"""Small, fail-closed hooks for the pinned OStim/OBody branch only.
Shared source lives under live/main. Never copy an OStim job to P+.
"""
def patch(file, edits):
    data=file.read_text(encoding='utf-8-sig')
    for before,after in edits:
        if data.count(before)!=1:raise ValueError((file.name,before))
        data=data.replace(before,after)
    file.write_text(data,encoding='utf-8')
def provider_files(root, v):
    # The retired help key is also mentioned in two obsolete translation rows.
    for name in ('PanelLocaleCatalog.inc','ScarletLocale.inc'):
        source=root/name
        lines=source.read_text(encoding='utf-8-sig').splitlines(keepends=True)
        hits=[line for line in lines if 'F1' in line and '说明' in line]
        if len(hits)!=1:raise ValueError((name,len(hits)))
        patch(source,[(hits[0],'')])
    patch(root/'GameplayMigration.inc',[
        ('            actor->ChangeHeadPart(from,to);',
         """            const bool hair52=request.slot==3u;
            if(hair52)coronation::hairEdge52(actor,request.owner,request.epoch,false);
            actor->ChangeHeadPart(from,to);
            if(hair52)coronation::hairEdge52(actor,request.owner,request.epoch,true);""")
    ])
    # Keep the original saved Papyrus handler and its ownership checks. One
    # current, non-TRX ticket may run during the existing transition.
    patch(root/'Recovery34.inc',[
        ('bool SkinReady(Job& j,RE::Actor* target,bool futa) {',
         'bool SkinReady(Job& j,RE::Actor* target,bool futa) {\n'
         '    if(!futa&&skinCue52::allow(j.quest,target))return true;')
    ])
    patch(root/'Refresh50.inc',[
        ('    auto* busy=obj?AutoField(obj,"AppearanceEditBusy"):nullptr;',
         '    if(kind==transformSkin&&skinCue52::allow(q,a,ticket))return false;\n'
         '    auto* busy=obj?AutoField(obj,"AppearanceEditBusy"):nullptr;'),
        ('    if(snapshot.diagnostics){',
         '    if(kind==transformSkin)skinCue52::note(q,a,owner,epoch,ticket,phase);\n'
         '    if(snapshot.diagnostics){'),
        ('    if(!obj)return true;\n    for(const auto* name:',
         '    if(!obj)return true;\n    if(kind==transformSkin&&skinCue52::allow(q,a))return false;\n    for(const auto* name:')
    ])
    if v=='sexlab':return
    if v!='ostim':raise ValueError(v)
    patch(root/'PSQAppearance.cpp',[
        ('#include "SmoothPose50.h"','#include "SmoothPose50.h"\n#include "atelier/ProviderCurve.h"')
    ])
    patch(root/'MorphPerformance50.inc',[
        ('    void drawBody(Player* p,AV* host,float time){',
         '#include "atelier/OBody.inc"\n    void drawBody(Player* p,AV* host,float time){\n'
         '        if(ob.pending){obFrame(p,host,time);return;}'),
        ('return "obody-direct-preset";','return "obody-observe-relay";'),
        ('            admit.reject();\n            SKSE::log::warn("[PSQ-MORPH] sample stopped',
         '            if(ob.pending){ob.pending=false;restoreGeometry(p);}\n'
         '            admit.reject();\n            SKSE::log::warn("[PSQ-MORPH] sample stopped')
    ])
    before='''        try{
            if(apply)submitted=co_await j.global("PSQOSkinRelay","ApplyTemporaryPreset",j.actor,j.preset);'''
    inserted='''        if(coronation::matches(coronation::id(j))&&!coronation::live->anticipating&&
            coronation::live->reversing!=apply&&j.actor==RE::PlayerCharacter::GetSingleton()){
            auto& run=*coronation::live;
            try{run.morph.obBefore(RE::PlayerCharacter::GetSingleton(),run.timing.local);}
            catch(const std::exception&){run.morph.ob.pending=false;}
        }
'''
    after='        coronation::dispatchResult50(j,recorded==1);'
    patch(root/'ReturnAndBody24.inc',[
        (before,inserted+before),
        (after,after+'''
        if(coronation::matches(coronation::id(j))&&coronation::live->reversing!=apply)
            coronation::live->morph.obResult(recorded==1&&request>0);''')
    ])
