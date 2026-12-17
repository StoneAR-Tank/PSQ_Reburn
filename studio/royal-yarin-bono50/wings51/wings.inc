int style=0;
void wings(){
    vector<array<float,54>> verts;
    vector<unsigned short> idx;
    for(int side:{-1,1}){
        auto surface=[&](int cols,int rows,float tag,auto fn){
            int start=int(verts.size());
            for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
                float u=float(i)/cols,t=float(j)/rows;
                V p=fn(u,t);
                array<float,54> a{};
                a[0]=side*(4+p.x);a[1]=-9+p.y;a[2]=90+p.z;a[3]=1;
                a[18]=1;a[20]=u;a[21]=t;a[22]=tag;
                verts.push_back(a);
                int k=start+j*(cols+1)+i;
                if(i&&j)for(int x:{k,k-1,k-cols-2,k,k-cols-2,k-cols-1})idx.push_back((unsigned short)x);
            }
        };
        auto tube=[&](V a,V b,V bow,float r,float end){
            surface(9,18,3,[&](float u,float t){
                V q=b-a+bow*(4-8*t),n=unit(V{q.z,0,-q.x}),m=unit(cross(q,n));
                return mix(a,b,t)+bow*(4*t*(1-t))+(n*cosf(u*6.283f)+m*sinf(u*6.283f))*mix(r,end,t);
            });
        };
        if(style==1){
            for(int layer=0;layer<4;layer++){
                int count=19+layer*3;
                for(int k=0;k<count;k++){
                    float h=(k+.5f)/count;
                    float x=4+73*h,z=36*sinf(h*1.42f)+10*h;
                    V base{x,-19*h+layer*1.73f,z};
                    float span=(.5f+.5f*sinf(h*2.15f))*(1-.223f*layer);
                    V tip=base+V{(6+73*h)*span,-12*span,(-62+85*powf(h,3.1f))*span};
                    V axis=unit(V{base.z-tip.z,0,tip.x-base.x});
                    surface(6,18,float(layer)*.1f,[&](float u,float t){
                        float w=2*u-1,wide=(7.8f-layer*1.12f)*powf(max(.0001f,sinf(t*3.14159f)),.62f)*(1.25f-.48f*t);
                        return mix(base,tip,t)+axis*(wide*w-5*sinf(t*3.14159f)*span)+V{0,1.6f*(1-w*w)+3*sinf(t*3.14f)+.37f*w,3.2f*sinf(t*3.14f)};
                    });
                }
            }
            tube({0,0,0},{80,-19,46},{0,-1,7},5,1);
        }else{
            V a{0,0,0},b{27,-13,13},c{56,-24,59};
            tube(a,b,{0,2,-7},4,3);tube(b,c,{-3,1,4},3,4);
            tube(c,{68,-23,77},{-3,2,2},4,0);
            V tips[]={{142,-41,7},{121,-39,-20},{90,-38,-38},{61,-34,-48},{34,-27,-46},{7,-13,-25}};
            auto arc=[&](int i){return V{12.f-i*3,-3,25.f-4*i};};
            for(int i=0;i<6;i++){
                tube(c,tips[i],arc(i),i?1.9f:3.5f,.12f);
                if(i==5)break;
                surface(18,28,2,[&](float u,float t){
                    float w=4*u*(1-u);
                    return mix(c,mix(tips[i],tips[i+1],u),t)+mix(arc(i),arc(i+1),u)*(4*t*(1-t))+V{-5*w*t*t,-6*w*t,16*w*t*t*t};
                });
            }
            surface(14,16,2, [&](float u,float t){return mix(mix(a,b,u)+V{0,2,-7}*(4*u*(1-u)),mix(tips[5],c,u)+arc(5)*(4*u*(1-u)),t);});
        }
        for(int i=0;i<110;i++){
            float f=(i+.5f)/110;
            surface(1,1,5.f+i,[&](float u,float t){return V{145*f,-18*f,45*sinf(2*f)};});
        }
    }
    require(verts.size()<65535,"wing topology");
    Draw d{};d.tex=views.front().Get();d.n=UINT(idx.size());
    d.vb=buffer(UINT(verts.size()*216),D3D11_BIND_VERTEX_BUFFER,verts.data());
    d.ib=buffer(d.n*2,D3D11_BIND_INDEX_BUFFER,idx.data());
    Material m{11,{99,float(style),0}};d.info=buffer(sizeof(m),D3D11_BIND_CONSTANT_BUFFER,&m);
    draws.push_back(d);
}
