#include <RE/Skyrim.h>
#include "SkyrimView.h"
namespace psq::ritual::skyrim {
namespace {
Matrix copy(const RE::NiTransform& t){
    Matrix m{};
    auto set=[&](int i,float v){
        auto row=t.rotate.entry[i];
        m.row[i]={row[0]*t.scale,row[1]*t.scale,row[2]*t.scale,v};
    };
    set(0,t.translate.x);set(1,t.translate.y);set(2,t.translate.z);
    return m;
}
Matrix compose(const Matrix& parent,const Matrix& local){
    Matrix result{};
    const auto shift=parent(local.offset());
    for(int i=0;i<3;++i){
        Vec q=parent.row[i].xyz();
        result.row[i]={local.row[0].xyz()*q.x+local.row[1].xyz()*q.y+local.row[2].xyz()*q.z,
                       i==0?shift.x:i==1?shift.y:shift.z};
    }
    return result;
}
}
bool snapshot(RE::BSGeometry& geo,Palette& out) noexcept {
    out.size=0;
    const auto& data=geo.GetGeometryRuntimeData();
    const auto* inst=data.skinInstance.get();
    if(!inst||!inst->boneWorldTransforms||!inst->skinData||!inst->rootParent)return false;
    const auto* skin=inst->skinData.get();
    if(!skin->boneData||skin->bones==0||skin->bones>out.data.size())return false;
    for(std::uint32_t j=0;j<skin->bones;++j){
        const auto* t=inst->boneWorldTransforms[j];
        if(!t||!std::isfinite(t->scale)||t->scale<.00001f)return false;
        auto m=compose(copy(*t),copy(skin->GetBoneDataSkinToBone(j)));
        for(auto row:m.row)if(!std::isfinite(dot(row.xyz(),row.xyz()))||!std::isfinite(row.w))return false;
        out.data[j]=m;
    }
    out.size=skin->bones;
    return true;
}
}
