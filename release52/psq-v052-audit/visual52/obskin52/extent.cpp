#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <cstring>
int wmain(int argc,wchar_t** argv){
for(int i=1;i<argc;i++){
std::ifstream in(argv[i],std::ios::binary);
char hdr[128];in.read(hdr,128);
int w,h;memcpy(&h,hdr+12,4);memcpy(&w,hdr+16,4);
if(!in||memcmp(hdr+84,"DXT5",4))continue;
int x0=w,x1=0,y0=h,y1=0;long long pixels=0;
int grid[8][8]={};
for(int y=0;y<h;y+=4)for(int x=0;x<w;x+=4){
unsigned char b[16];in.read((char*)b,16);
uint64_t bits=0;memcpy(&bits,b+2,6);
int m=b[0]>b[1]?7:5;
int a[]={b[0],b[1],0,0,0,0,0,255};
for(int j=1;j<m;++j)a[j+1]=((m-j)*a[0]+j*a[1])/m;
for(int j=0;j<16;++j,bits>>=3)if(a[bits&7]>24){
int xx=x+j%4,yy=y+j/4;
x0=std::min(x0,xx);x1=std::max(x1,xx);y0=std::min(y0,yy);y1=std::max(y1,yy);++pixels;grid[yy*8/h][xx*8/w]++;}}
std::cout<<i<<" "<<w<<"x"<<h<<" x="<<x0<<".."<<x1<<" y="<<y0<<".."<<y1<<" nonblank="<<pixels<<"\n";
if(i==10||i==1)for(auto& row:grid){for(int n:row)std::cout<<n<<' ';std::cout<<'\n';}
}}
