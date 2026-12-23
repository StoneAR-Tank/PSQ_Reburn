std::string InkFileV5(const char* part,int rank){
    return std::format(R"(PSQ\Overlays\InkV5\{}{:02}.dds)",part,std::clamp(rank,1,10));
}
std::string InkRegionV5(int area,int rank){
    int n=psq::scarlet::inkPartV5(area,rank);
    return n?InkFileV5(area==1?"Hand":"Face",n):std::string{};
}
std::string TattooCatalogPath(int choice, int rank, bool ube) {
    if(!psq::scarlet::validMark(choice))return {};
    if(choice==psq::scarlet::inkV5)return ube?std::string{}:InkFileV5("Rank",rank);
    bool mark = choice >= 1 && choice <= 8;
    int number = mark ? choice : choice >= 9 && choice <= 18 ? choice - 8 : std::clamp(rank, 1, 10);
    std::string path = ube ? "PSQ\\Overlays\\UBE\\" : "PSQ\\Overlays\\";
    path += mark ? "LewdMarks\\3BA_LM_" : "RankTattoos\\Rank";
    if (number < 10) path += '0';
    return path + std::to_string(number) + ".dds";
}

