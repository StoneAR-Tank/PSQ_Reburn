#include "../main/native/Aura51.h"
#include <cassert>
#include <cstdio>
using namespace psq::aura51;
int main(){
 for(int fps:{24,30,60,90,120,144}){
  for(int n=0;n<8*fps;n++){
   float t=float(n)/fps;
   for(int j=0;j<3;j++){
    if(t>=1.34f&&t<6.02f)assert(ink(t,false,j)>.80f);
    if(t>=.1f&&t<1.68f)assert(ink(t,true,j)>.80f);
    if(t>=6.2f)assert(!ink(t,false,j));
    if(t>=2.51f)assert(!ink(t,true,j));
    for(float s:{0.f,.1f,1.f,1.5f,3.f}){
     float d=daily(s,j*.5f,t);
     assert(d>=0&&d<=.306f&&d<=s);
     if(!s)assert(!d);
     if(t>1.34f&&t<6.02f)assert(ink(t,false,j)>2.5f*d);
    }
   }
   if(t<4.58f||t>6.17f)assert(wing(t,false)==0);
   if(t>=1.12f)assert(wing(t,true)==0);
   assert(travel(t,true)<=travel(t-.01f,true));
   assert(travel(t,false)>=travel(t-.01f,false));
  }
 }
 assert(ink(.2f,false,0)>.8f&&!ink(.2f,false,1)&&!ink(.2f,false,2));
 assert(ink(.51f,false,1)>.96f&&!ink(.51f,false,2));
 assert(ink(2.3f,true,0)>.6f&&!ink(2.3f,true,1)&&!ink(2.3f,true,2));
 puts("PASS 6 frame rates, response, hold, exit, muted glow and wing sweep");
}
