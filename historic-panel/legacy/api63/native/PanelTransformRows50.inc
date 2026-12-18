p.add("HenshinCaution","$PSQ_HenshinCaution","",0,"text");
p.add("BodySelection","$PSQ_TransformBodySelection",labels[0].c_str(),0,"menu");
p.add("BCNGTransformSkin","变身皮肤",labels[1].c_str(),!modes[0],"menu");
p.toggle("HenshinSkin","$PSQ_EnableHenshinSkin",j.flag("HenshinSkin"));
p.toggle("HideOriginalAccessories","隐藏原有附加装备",modes[2]!=0,!modes[1]);
p.color("PSQSkinColor","$PSQ_HenshinSkinColor",j.integer("PSQSkinColor"));
p.slider("HenshinSkinColorfulness","$PSQ_HenshinSkinAlpha",float(j.integer("PSQSkinColorAlpha")));
p.add("SetSkinColor","","$PSQ_SetSkinColor",0,"text");
p.add("SuccubusEyeMaterial","$PSQ_SelectEyeMaterial",labels[2].c_str(),0,"menu");
for(int part:{0,1,2,3,4}){
    auto key="TransformPart"+std::to_string(part);p.add(key,"$PSQ_"+key,labels[4+part].c_str(),0,"menu");
}
p.add("SwitchWings","$PSQ_SwitchWings",labels[3].c_str(),0,"menu");
p.toggle("HenshinPenis","$PSQ_EnableHenshinPenis",j.flag("HenshinPenis"));
p.add("TransformHairMenu","$PSQ_TransformHairSelect",labels[9].c_str(),0,"menu");
p.toggle("HenshinHairColor","$PSQ_EnableHenshinHairColor",j.flag("HenshinHairColor"));
p.color("PSQSuccubusHairColorInt","$PSQ_HairColor",j.integer("PSQSuccubusHairColorInt"));
p.add("SetHairColor","","$PSQ_SetHairColor",0,"text");
p.toggle("EnableSuccubusSpellBooster","$PSQ_EnableSuccubusSpellBooster",modes[3]!=0,modes[4]);
for(auto key:{"CanWalkOnTheWater","HenshinIsCrime","HenshinFear"})
    p.toggle(key,("$PSQ_"+std::string(key)).c_str(),j.flag(key));
p.add("TransformBuffMode","$PSQ_HenshinBuff",modes[5]==1?"$PSQ_TransformBuffRank":modes[5]==2?"$PSQ_TransformBuffManual":"$PSQ_TransformBuffOff",0,"menu");
constexpr std::array rates{"HenshinBuffRateHealth","HenshinBuffRateMagicka","HenshinBuffRateStamina","HenshinBuffRateCarry"};
for(size_t n=0;n<rates.size();++n)p.slider(rates[n],("$PSQ_"+std::string(rates[n])).c_str(),amounts[n],true,modes[5]!=2);
p.slider("SuccubusArmorMagnitude","$PSQ_TransformArmorPerRank",amounts[4],false,modes[5]!=2);
p.add("ArmorCurrent","$PSQ_TransformArmorCurrent",std::to_string(int(amounts[5]))+" 点",1,"read");
p.toggle("ArousedForceTransform","$PSQ_ArousedForceTransform",j.flag("ArousedForceTransform"));
p.slider("TransformThreshold","$PSQ_TransformThreshold",j.field("TransformThreshold").GetFloat());
p.toggle("ArousedForceDeTransform","$PSQ_ArousedForceDeTransform",j.flag("ArousedForceDeTransform"));
p.slider("DeTransformThreshold","$PSQ_DeTransformThreshold",j.field("DeTransformThreshold").GetFloat());
p.toggle("AllowHenshinAddExposure","$AllowHenshinAddExposure",j.flag("AllowHenshinAddExposure"));
p.toggle("AllowHenshinConsumeEnergy","$AllowHenshinConsumeEnergy",j.flag("AllowHenshinConsumeEnergy"));
p.slider("HenshinConsumeEnergy","$HenshinConsumeEnergy",j.field("HenshinConsumeEnergy").GetFloat());
