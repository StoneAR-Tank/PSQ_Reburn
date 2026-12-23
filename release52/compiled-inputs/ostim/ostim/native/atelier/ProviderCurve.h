#pragma once
#include "../SmoothMorph50.h"
namespace psq::atelier {
struct OBLayer52 {
    morph50::Values values;
    bool invalid{};
    void accept(const char* slider,const char* layer,float value){
        if(!layer||!slider||!*slider)return;
        const std::string_view origin=layer;
        if(origin==morph50::renderKey||origin=="BodyChangeNGPreview"||origin=="BodyChangerNGPreview"){
            invalid=true;return;
        }
        if(origin!="OBody"&&origin!="OBodyNG")return;
        if(std::string_view(slider)=="obody_processed")return;
        if(!std::isfinite(value)||std::abs(value)>100||values.size()>4096){invalid=true;return;}
        values[slider]+=value;
    }
    // The current profile is already authoritative. Draw the decreasing
    // difference from that state to the observed, previous provider state.
    bool difference(const OBLayer52& current,morph50::Plan& result)const{
        if(invalid||current.invalid)return false;
        morph50::Snapshot now{};now.normal=current.values;
        return result.prepare(now,values,false)&&result.amplitude>.0001f;
    }
};
struct ReceiptWindow52 {
    float start{},end{};
    bool arm(float now,bool reverse){
        auto w=morph50::timing(reverse).shape;
        if(now<0||!std::isfinite(now)||now>=w.end-.025f)return false;
        start=(std::max)(now,w.begin);end=w.end;
        return true;
    }
    float at(float t)const{return morph50::Window{start,end}.at(t);}
};
}
