using weilong::wlBundles;
std::string wlLabel(int part,int index){
    return psq::paneltext::Format("为龙 · {}",psq::paneltext::Resolve(index<0?"旧搭配":wlBundles[part][index].name));
}
int wlSelection(int part){
    std::vector<unsigned> saved;
    for(int i=0;i<15;++i)if(weilong::groups[i]==part && weilong::read(i)>0)saved.push_back(weilong::read(i));
    for(int b=0;b<int(wlBundles[part].size());++b){
        const auto& ids=wlBundles[part][b].pieces;
        if(std::is_permutation(saved.begin(),saved.end(),ids.begin(),ids.end()))return b;
    }
    return -1;
}
