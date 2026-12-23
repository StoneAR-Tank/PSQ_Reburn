String GetConditionalString(Tag*,int v) {
    if (v==0) return "$PSQ_Unconditional";
    if (v==1) return "$PSQ_WhenAggressor";
    if (v==2) return "$PSQ_WhenVictim";
    if (v==3) return "$PSQ_WhenBoth";
    return "";
}
String GetSkillDrainModeName(Tag*,int v) {
    if (v==1) return "$PSQ_SkillDrainFixed";
    if (v==2) return "$PSQ_SkillDrainRank";
    return "$PSQ_SkillDrainOff";
}
String GetDragonSoulModeName(Tag*,int v) {
    if (v==1) return "$PSQ_DragonSoulModeEnergy";
    if (v==2) return "$PSQ_DragonSoulModeEnergyPerk";
    return "$PSQ_DragonSoulModeOff";
}
String GetSatiationModeName(Tag*,int v) {
    if (v!=0) return "$PSQ_SatiationXPMode";
    return "$PSQ_SatiationOff";
}
String GetDigestionModeName(Tag*,int v) {
    if (v==0) return "$PSQ_DigestionAuto";
    if (v==2) return "$PSQ_DigestionActive";
    return "$PSQ_DigestionBoth";
}
String GetTattooGlowModeName(Tag*,int v) {
    if (v==1) return "$PSQ_GlowOriginal";
    if (v==2) return "$PSQ_GlowCustom";
    return "$PSQ_GlowOff";
}
String GetEnergyBarDisplayName(Tag*,int v) {
    if (v==2) return "$PSQ_EnergyBarAngular";
    if (v==1) return "$PSQ_EnergyBarClassic";
    return "$PSQ_EnergyBarOff";
}
struct FeedTag {const char* entry; int id; const char* result;};
constexpr FeedTag feedTags[]={
    {"Act;;-1;;1;;0;;1",1,""},
    {"Organ;;-1;;2;;1;;1",2,""},
    {"SexPosition;;-1;;3;;2;;1",3,""},
    {"Sex;;-1;;4;;3;;1",4,""},
    {"Behavior;;-1;;5;;4;;1",5,""},
    {"Cum;;-1;;6;;5;;1",6,""},
    {"Misc;;-1;;7;;6;;1",7,""},
    {"Author;;-1;;8;;7;;1",8,""},
    {"Aggressive;;-1;;9;;8;;0",9,"Aggressive"},
    {"None;;-1;;10;;9;;0",10,""},
    {"Sex;;1;;20;;0;;0",20,"Sex"},
    {"Foreplay;;1;;21;;1;;0",21,"Foreplay"},
    {"Licking;;1;;22;;2;;0",22,"Licking"},
    {"Cunnilingus;;1;;23;;3;;0",23,"Cunnilingus"},
    {"Petting;;1;;24;;4;;0",24,"Petting"},
    {"Blowjob;;1;;25;;5;;0",25,"Blowjob"},
    {"Handjob;;1;;26;;6;;0",26,"Handjob"},
    {"Boobjob;;1;;27;;7;;0",27,"Boobjob"},
    {"Footjob;;1;;28;;8;;0",28,"Footjob"},
    {"Breastfeeding;;1;;29;;9;;0",29,"Breastfeeding"},
    {"Kneeling;;1;;30;;10;;0",30,"Kneeling"},
    {"Fisting;;1;;31;;11;;0",31,"Fisting"},
    {"Fondling;;1;;32;;12;;0",32,"Fondling"},
    {"69;;1;;33;;13;;0",33,"69"},
    {"Vaginal;;2;;40;;0;;0",40,"Vaginal"},
    {"Pussy;;2;;41;;1;;0",41,"Pussy"},
    {"Anal;;2;;42;;2;;0",42,"Anal"},
    {"Hands;;2;;43;;3;;0",43,"Hands"},
    {"Dick;;2;;44;;4;;0",44,"Dick"},
    {"Penis;;2;;45;;5;;0",45,"Penis"},
    {"Oral;;2;;46;;6;;0",46,"Oral"},
    {"Mouth;;2;;47;;7;;0",47,"Mouth"},
    {"Breast;;2;;48;;8;;0",48,"Breast"},
    {"Boobs;;2;;49;;9;;0",49,"Boobs"},
    {"Feet;;2;;50;;10;;0",50,"Feet"},
    {"Knees;;2;;51;;11;;0",51,"Knees"},
    {"Missionary;;3;;60;;0;;0",60,"Missionary"},
    {"Cowgirl;;3;;61;;1;;0",61,"Cowgirl"},
    {"ReverseCowgirl;;3;;62;;2;;0",62,"ReverseCowgirl"},
    {"RCowgirl;;3;;63;;3;;0",63,"RCowgirl"},
    {"Riding;;3;;64;;4;;0",64,"Riding"},
    {"Doggystyle;;3;;65;;5;;0",65,"Doggystyle"},
    {"Doggy;;3;;66;;6;;0",66,"Doggy"},
    {"Standing;;3;;67;;7;;0",67,"Standing"},
    {"Sitting;;3;;68;;8;;0",68,"Sitting"},
    {"Hugging;;3;;69;;9;;0",69,"Hugging"},
    {"Cuddling;;3;;70;;10;;0",70,"Cuddling"},
    {"Holding;;3;;71;;11;;0",71,"Holding"},
    {"Facing;;3;;72;;12;;0",72,"Facing"},
    {"Kissing;;3;;73;;13;;0",73,"Kissing"},
    {"Laying;;3;;74;;14;;0",74,"Laying"},
    {"Lying;;3;;75;;15;;0",75,"Lying"},
    {"Reverse;;3;;76;;16;;0",76,"Reverse"},
    {"OnBack;;3;;77;;17;;0",77,"OnBack"},
    {"Behind;;3;;78;;18;;0",78,"Behind"},
    {"Sleeping;;3;;79;;19;;0",79,"Sleeping"},
    {"Sideways;;3;;80;;20;;0",80,"Sideways"},
    {"Spooning;;3;;81;;21;;0",81,"Spooning"},
    {"Binding;;3;;82;;22;;0",82,"Binding"},
    {"Acrobatic;;3;;83;;23;;0",83,"Acrobatic"},
    {"FF;;4;;90;;0;;0",90,"FF"},
    {"MF;;4;;91;;1;;0",91,"MF"},
    {"MM;;4;;92;;2;;0",92,"MM"},
    {"Lesbian;;4;;93;;3;;0",93,"Lesbian"},
    {"Straight;;4;;94;;4;;0",94,"Straight"},
    {"Loving;;5;;100;;0;;0",100,"Loving"},
    {"Dirty;;5;;101;;1;;0",101,"Dirty"},
    {"Fetish;;5;;102;;2;;0",102,"Fetish"},
    {"Rough;;5;;103;;3;;0",103,"Rough"},
    {"Creampie;;6;;110;;0;;0",110,"Creampie"},
    {"AnalCreampie;;6;;111;;1;;0",111,"AnalCreampie"},
    {"VaginalCum;;6;;112;;2;;0",112,"VaginalCum"},
    {"AnalCum;;6;;113;;3;;0",113,"AnalCum"},
    {"Facial;;6;;114;;4;;0",114,"Facial"},
    {"CumInMouth;;6;;115;;5;;0",115,"CumInMouth"},
    {"ChestCum;;6;;116;;6;;0",116,"ChestCum"},
    {"HandsCum;;6;;117;;7;;0",117,"HandsCum"},
    {"FeetCum;;6;;118;;8;;0",118,"FeetCum"},
    {"EatingCum;;6;;119;;9;;0",119,"EatingCum"},
    {"Default;;7;;120;;0;;0",120,"Default"},
    {"LeadIn;;7;;121;;1;;0",121,"LeadIn"},
    {"Beds;;7;;122;;2;;0",122,"Beds"},
    {"BedOnly;;7;;123;;3;;0",123,"BedOnly"},
    {"Furniture;;7;;124;;4;;0",124,"Furniture"},
    {"DomSub;;7;;125;;5;;0",125,"DomSub"},
    {"Forced;;7;;126;;6;;0",126,"Forced"},
    {"Powerbomb;;7;;127;;7;;0",127,"Powerbomb"},
    {"Muscle;;7;;128;;8;;0",128,"Muscle"},
    {"AggressiveDefault;;7;;129;;9;;0",129,"AggressiveDefault"},
    {"SexToy;;7;;130;;10;;0",130,"SexToy"},
    {"AnimObject;;7;;131;;11;;0",131,"AnimObject"},
    {"3jiou;;8;;140;;0;;0",140,"3jiou"},
    {"4uDIK;;8;;141;;1;;0",141,"4uDIK"},
    {"AP;;8;;142;;2;;0",142,"AP"},
    {"Arrok;;8;;143;;3;;0",143,"Arrok"},
    {"Athstai;;8;;144;;4;;0",144,"Athstai"},
    {"Bleagh;;8;;145;;5;;0",145,"Bleagh"},
    {"FalloutBoy2;;8;;146;;6;;0",146,"FalloutBoy2"},
    {"M2M;;8;;147;;7;;0",147,"M2M"},
    {"Mitos;;8;;148;;8;;0",148,"Mitos"},
    {"Leito;;8;;149;;9;;0",149,"Leito"},
    {"Zyn;;8;;150;;10;;0",150,"Zyn"},
};
std::vector<String> FeedEntries(Tag*) {
    std::vector<String> entries;
    entries.reserve(std::size(feedTags));
    for (const auto& tag:feedTags) entries.emplace_back(tag.entry);
    return entries;
}
String FeedResult(Tag*,int id) {
    for (const auto& tag:feedTags) if (tag.id==id) return tag.result;
    return "";
}
