using weilong::wlBundles;
int wlSelection(int part){
    std::vector<unsigned> saved;
    for(int i=0;i<15;++i)if(weilong::groups[i]==part && weilong::read(i)>0)saved.push_back(weilong::read(i));
    for(int b=0;b<int(wlBundles[part].size());++b){
        const auto& ids=wlBundles[part][b].pieces;
        if(std::is_permutation(saved.begin(),saved.end(),ids.begin(),ids.end()))return b;
    }
    return -1;
}
