#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
using B=uint8_t;
namespace fs=std::filesystem;
int wmain(int argc,wchar_t** argv){
 if(argc!=3)return 2;
 for(auto& file:fs::directory_iterator(argv[1])){
  auto stem=file.path().stem().string();
  if(file.path().extension()!=".dds")continue;
  ifstream in(file.path(),ios::binary);array<uint32_t,32> head{};
  in.read((char*)head.data(),128);
  assert(in && head[0]==0x20534444 && head[4]>=512 && head[4]<=4096 && head[4]%512==0);
  const int w=head[4],n=w*w;
  assert(w==head[3]&&head[21]==0x35545844&&head[7]<=1);
  int out=w==4096?1024:512,down=w/out;
  vector<B> alpha(n);vector<int> dist(n,-1),q;
  vector<float> path(n);
  for(int y=0;y<w;y+=4)for(int x=0;x<w;x+=4){
   B b[16];in.read((char*)b,16);assert(in);uint64_t v=0;memcpy(&v,b+2,6);
   int m=b[0]>b[1]?7:5, a[]={b[0],b[1],0,0,0,0,0,255};
   for(int i=1;i<m;i++)a[i+1]=((m-i)*a[0]+i*a[1])/m;
   for(int i=0;i<16;++i,v>>=3)alpha[(y+i/4)*w+x+i%4]=a[v&7];
  }
  for(int j=n-1;j>=0;--j){
   if(dist[j]!=-1||alpha[j]<32)continue;
   q.clear();q.push_back(j);dist[j]=0;
   for(size_t k=0;k<q.size();k++){
    int u=q[k];
    for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++){
     int v=u+dy*w+dx;
     if(v<0||v>=n||abs(v%w-u%w)>1||dist[v]!=-1||alpha[v]<32)continue;
     dist[v]=dist[u]+1;q.push_back(v);
    }
   }
   int length=max(1,dist[q.back()]);
   for(int v:q)path[v]=.95f*(.75f*float(dist[v])/max(w==4096?200:12,length)+.22f*(1-float(j/w)/w));
  }
  struct Sample{int dest;float phase,weight;};
  vector<Sample> samples;
  for(int i=0;i<n;i++)if(alpha[i]>=32)samples.push_back({(i/w/down)*out+(i%w/down),path[i],float(alpha[i])/(down*down)});
  head[3]=head[4]=out;head[5]=out*out;
  vector<float> px(out*out);vector<uint64_t> blocks(out*out/8,0xffffffffffffffffULL);
  auto folder=fs::path(argv[2])/stem;fs::create_directories(folder);
  for(int frame=0;frame<50;frame++){
   fill(px.begin(),px.end(),0.f);
   for(auto s:samples){
    float delta=s.phase-frame/50.f;delta-=floorf(delta+.5f);
    px[s.dest]+=s.weight*(.12f+.88f*expf(-180.f*delta*delta));
   }
   size_t p=0;
   for(int y=0;y<out;y+=4)for(int x=0;x<out;x+=4){
    B vals[16];int top=0;
    for(int k=0;k<16;k++){vals[k]=B(min(255.f,px[(y+k/4)*out+x+k%4]+.5f));top=max(top,int(vals[k]));}
    uint64_t block=top;
    if(top>1)for(int k=0;k<16;k++){
     int a=(7*vals[k]+top/2)/top;
     int idx=a==0?1:a==7?0:8-a;
     block|=uint64_t(idx)<<(16+3*k);
    }
    blocks[p]=block;p+=2;
   }
   ofstream f(folder/format("{:02}.dds",frame),ios::binary);
   f.write((char*)head.data(),128);f.write((char*)blocks.data(),out*out);assert(f);
  }
  cout<<stem<<" "<<w<<" -> "<<out<<" samples="<<samples.size()<<endl;
 }
}
