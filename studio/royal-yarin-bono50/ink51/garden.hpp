#pragma once
struct Garden{
    struct Vertex{V p,n,c;float mat;V pivot;};
    vector<Vertex> data;V pivot{};
    V stone{.38f,.32f,.42f},light{.74f,.58f,.51f},gold{.91f,.61f,.32f},slate{.21f,.19f,.31f},amber{1.25f,.9f,.57f};
    void quad(V a,V b,V c,V d,V tint,float m=0){
        V n=unit(cross(b-a,d-a));
        for(V p:{a,b,c,a,c,d})data.push_back({p,n,tint,m,pivot});
    }
    void wall(V a,V b,float h,V tint,float m=0){
        V v{0,0,h};quad(a,b,b+v,a+v,tint,m);
    }
    void drum(V p,float bottom,float top,float r,float r2,V tint,int sides=12,float m=0){
        for(int i=0;i<sides;i++){
            V a=yaw({1,0,0},360.f*(i+.5f)/sides),b=yaw({1,0,0},360.f*(i+1.5f)/sides);
            V l=p+V{0,0,bottom},h=p+V{0,0,top};
            quad(l+a*r,l+b*r,h+b*r2,h+a*r2,tint,m);
            quad(h+a*r2,h+b*r2,h,h,tint,m);
        }
    }
    void rail(V a,V b,float w,float h,V c){
        V v=unit(cross(b-a,{0,0,1}))*w,z{0,0,h};
        wall(a+v,b+v,h,c);wall(b-v,a-v,h,c);wall(a-v,a+v,h,c);wall(b+v,b-v,h,c);
        quad(a+v+z,a-v+z,b-v+z,b+v+z,c);
    }
    Garden(){
        auto floor=[&](float l,float r,float y,float y2,float z,float z2){
            quad({l,y,z+ground},{r,y,z+ground},{r,y2,z2+ground},{l,y2,z2+ground},stone,1);
        };
        floor(west,east,south,0,0,0);floor(west,east,288,north,-64,-64);floor(west,-196,0,288,0,-64);
        for(int n:{8,12}){
            float l=n==8?-196.f:196.f,r=n==8?196:east;
            for(int i=0;i<n;i++){
                float z=-(i+1)*64.f/n,y=i*288.f/n;
                floor(l,r,y,y+288.f/n,z,z);wall({l,y,z+ground},{r,y,z+ground},64.f/n,stone,2);
            }
        }
        for(float x:{-196.f,196.f,west,east}){
            V a{x,0,ground},b{x,288,ground-64};
            rail(a-V{0,0,10},b-V{0,0,10},5,29,stone);rail(a+V{0,0,19},b+V{0,0,19},6,2,gold);
            for(int i=0;i<=6;i++){
                V p=mix(a,b,i/6.f);
                drum(p,19,43,3,2,slate,8);drum(p,40,44,4,4,gold,8);
                if(!i||i==6){drum(p,44,54,6,4,amber,8,3);drum(p,54,63,6,0,gold,8);}
            }
            rail(a+V{0,0,43},b+V{0,0,43},3,3,light);
            if(fabsf(x)>500){
                for(auto [p,q]:{pair{V{x,south,ground},a},pair{b,V{x,north,b.z}}}){
                    rail(p,q,6,43,stone);rail(p+V{0,0,43},q+V{0,0,43},8,3,light);
                }
            }
        }
        for(float y:{south,north}){
            float z=ground+height(0,y);
            rail({west,y,z},{east,y,z},7,48,stone);rail({west,y,z+48},{east,y,z+48},9,3,gold);
        }
        for(auto b:columns){
            V p{b.x,b.y,ground+height(b.x,b.y)};
            pivot={p.x,p.y,1};
            float r=b.r;
            drum(p,0,6,r,r,slate);drum(p,6,8,r,r-2,gold);drum(p,8,17,r-2,r-7,light);
            if(r>50){
                drum(p,17,27,r-7,r,stone);drum(p,27,29,r,r,gold);
                for(int i=0;i<23;i++){
                    V q=p+yaw({float(9+i%4*8),0,0},i*137.5f);
                    drum(q,29,43.f+i%7*3,5,1,{.19f,.29f,.31f},6);
                    drum(q,39.f+i%7*3,54.f+i%7*3,5,0,{.87f,.36f,.53f},5);
                }
                drum(p,29,64,12,6,gold);drum(p,64,90,0,13,amber,6,3);drum(p,90,121,13,0,amber,6,3);
            }else{
                drum(p,17,27,r-7,r-7,stone);drum(p,27,31,r-5,r-5,gold);
                drum(p,31,198,r-10,r-13,stone,16);
                drum(p,190,194,r-9,r-9,gold);
                drum(p,198,218,r-12,r,light);drum(p,218,226,r,r,slate);
                drum(p,226,229,r,r,gold);drum(p,229,255,r-4,5,stone);
                drum(p,255,286,6,0,gold);
                V q=p+V{b.x<0?r:-r,0,0};
                drum(q,91,99,1,9,gold,6);drum(q,99,123,7,5,amber,6,3);drum(q,123,138,9,0,gold,6);
            }
        }
        pivot={};
        for(int sign:{-1,1})for(int k=0;k<3;k++){
            V center{sign*348.5f,-1100.f+k*272,ground+124};
            for(int i=0;i<20;i++){
                auto at=[&](int j){return center+V{139*cosf(pi*j/20),0,110*sinf(pi*j/20)};};
                rail(at(i),at(i+1),11,20,stone);rail(at(i),at(i+1),12,2,gold);
            }
        }
        for(int i=0;i<66;i++){
            V p=yaw({float(2450+(i*331)%1620),0,-410},i*137.5f);
            float h=334+float(i*179%272);
            drum(p,0,h,70,54,stone,8,4);drum(p,h,h+16,59,62,light,8,4);drum(p,h+16,h+126,63,0,slate,8,4);drum(p,h+107,h+181,4,0,gold,6,4);
            for(int j=0;j<8;j++){
                V off=yaw({51,0,0},j*45.f);
                for(int t=1;t<=3;t++)drum(p+off,h-t*55.f,h-t*55.f+23,5,3,amber,4,4);
            }
        }
    }
};
