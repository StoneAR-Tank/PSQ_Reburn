// Component owned by the standalone offline viewer. The upstream frame buffer is unchanged.
    ComPtr<ID3D11VertexShader> fireVS;
    ComPtr<ID3D11PixelShader> firePS,brightPS,blurXPS,blurYPS,gradePS;
    ComPtr<ID3D11InputLayout> spark;
    ComPtr<ID3D11BlendState> luminous;
    ComPtr<ID3D11DepthStencilState> readDepth;
    ComPtr<ID3D11Buffer> fireBuffer;
    static constexpr UINT maxVertices=350000;
    static constexpr DXGI_FORMAT halfFmt=DXGI_FORMAT_R16G16B16A16_FLOAT;
    struct ColourBuffer{
        ComPtr<ID3D11Texture2D> tex;
        ComPtr<ID3D11RenderTargetView> out;
        ComPtr<ID3D11ShaderResourceView> input;
        int w,h;
    } src,bloom[5];
    ComPtr<ID3D11RenderTargetView> grade;
    Fire fire;
    Etching regalia;
    float time=0,amount=1;
    unsigned parts=63;
    bool fx=true, inspection=false, rigB=false;
    void onStartup(){
        regalia.read();
        auto readPS=[&](int id,auto& s){Reader r(id);hr(dev->CreatePixelShader(r.p,r.size(),nullptr,&s),"Shaders");};
        Reader v(111);hr(dev->CreateVertexShader(v.p,v.size(),nullptr,&fireVS),"FX shader");
        D3D11_INPUT_ELEMENT_DESC fmtFX[]={
          {"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
          {"COLOR",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0},
          {"TEXCOORD",0,DXGI_FORMAT_R32G32B32_FLOAT,0,28,D3D11_INPUT_PER_VERTEX_DATA,0}};
        hr(dev->CreateInputLayout(fmtFX,3,v.p,v.size(),&spark),"Flare layout");
        readPS(112,firePS);readPS(113,brightPS);readPS(114,blurXPS);readPS(115,blurYPS);readPS(116,gradePS);
        D3D11_BUFFER_DESC d{};d.ByteWidth=sizeof(Fire::Vertex)*maxVertices;d.Usage=D3D11_USAGE_DYNAMIC;
        d.BindFlags=D3D11_BIND_VERTEX_BUFFER;d.CPUAccessFlags=D3D11_CPU_ACCESS_WRITE;
        hr(dev->CreateBuffer(&d,nullptr,&fireBuffer),"Effect mesh");
        D3D11_DEPTH_STENCIL_DESC z{};z.DepthEnable=TRUE;z.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ZERO;z.DepthFunc=D3D11_COMPARISON_LESS_EQUAL;
        hr(dev->CreateDepthStencilState(&z,&readDepth));
        D3D11_BLEND_DESC blend{};auto& j=blend.RenderTarget[0];j.BlendEnable=TRUE;
        j.SrcBlend=j.SrcBlendAlpha=D3D11_BLEND_ONE;j.DestBlend=j.DestBlendAlpha=D3D11_BLEND_INV_SRC_ALPHA;
        j.BlendOp=j.BlendOpAlpha=D3D11_BLEND_OP_ADD;
        j.RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_ALL;
        hr(dev->CreateBlendState(&blend,&luminous));
    }
    void onShape(){
        grade.Reset();hr(dev->CreateRenderTargetView(resolve.Get(),nullptr,&grade));
        auto make=[&](ColourBuffer& r,int d){
            r={};r.w=max(1,w/d);r.h=max(1,h/d);
            r.tex=surface(r.w,r.h,halfFmt,D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE,1);
            hr(dev->CreateRenderTargetView(r.tex.Get(),nullptr,&r.out));
            hr(dev->CreateShaderResourceView(r.tex.Get(),nullptr,&r.input));
        };
        make(src,1);for(int i=0;i<5;i++)make(bloom[i],i<3?3:12);
        colour=ms>1?surface(w,h,halfFmt,D3D11_BIND_RENDER_TARGET,ms):src.tex;
    }
    void paintMagic(const Body& a,V eye,V r,V u){
        if(regalia.actual)regalia.draw(fire,a,time,parts,amount);
        else fire.draw(a,time,parts,amount,eye,r,u);
        UINT n=UINT(fire.lines.size());
        if(n==0)return;
        require(n<=maxVertices,"FX load");
        D3D11_MAPPED_SUBRESOURCE ptr{};hr(ctx->Map(fireBuffer.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&ptr));
        memcpy(ptr.pData,fire.lines.data(),sizeof(Fire::Vertex)*n);ctx->Unmap(fireBuffer.Get(),0);
        ctx->OMSetBlendState(luminous.Get(),nullptr,~0u);
        ctx->OMSetDepthStencilState(readDepth.Get(),0);
        ctx->IASetInputLayout(spark.Get());
        UINT stride=sizeof(Fire::Vertex),start=0;ctx->IASetVertexBuffers(0,1,fireBuffer.GetAddressOf(),&stride,&start);
        ctx->VSSetShader(fireVS.Get(),nullptr,0);ctx->PSSetShader(firePS.Get(),nullptr,0);
        ctx->Draw(n,0);
        ctx->OMSetDepthStencilState(nullptr,0);
    }
    void postProcess(){
        if(ms>1)ctx->ResolveSubresource(src.tex.Get(),0,colour.Get(),0,halfFmt);
        ctx->IASetInputLayout(nullptr);ctx->VSSetShader(backVS.Get(),nullptr,0);
        ctx->OMSetBlendState(nullptr,nullptr,~0u);
        auto pass=[&](int out,int i,int j,ID3D11PixelShader* p){
            ID3D11RenderTargetView* dst=out<0?grade.Get():bloom[out].out.Get();
            D3D11_VIEWPORT vp{0,0,float(out<0?w:bloom[out].w),float(out<0?h:bloom[out].h),0,1};
            ctx->RSSetViewports(1,&vp);
            ctx->OMSetRenderTargets(1,&dst,nullptr);
            ID3D11ShaderResourceView* set[]={src.input.Get(),i<0?nullptr:bloom[i].input.Get(),j<0?nullptr:bloom[j].input.Get()};
            ctx->PSSetShaderResources(2,3,set);ctx->PSSetShader(p,nullptr,0);ctx->Draw(3,0);
            ID3D11ShaderResourceView* nil[3]={};ctx->PSSetShaderResources(2,3,nil);ctx->OMSetRenderTargets(0,nullptr,nullptr);
        };
        pass(0,-1,-1,brightPS.Get());pass(1,0,-1,blurXPS.Get());pass(2,1,-1,blurYPS.Get());
        pass(3,2,-1,blurXPS.Get());pass(4,3,-1,blurYPS.Get());pass(-1,2,4,gradePS.Get());
    }
    void frame(const Bank& b,const Stage& world,const Camera& cam,int grid=0){
        ctx->ClearDepthStencilView(zbuf.Get(),D3D11_CLEAR_DEPTH,1,0);
        if(!grid||grid==5)picture(b,world,cam,0,0,w,grid,0);
        else{
            const int views=grid==2?2:3;
            for(int j=0;j<views;j++){
                Camera c=cam;
                if(grid==1){c.az=j==0?90.f:j==1?1.f:-53.f;c.alt=7.4f;c.zoom=min(.91f,cam.zoom);c.pan=0.f;}
                if(grid==6){c.az=j==0?90.f:j==1?0.f:-45.f;c.alt=5.6f;c.zoom=min(1.045f,cam.zoom*.905f);}
                picture(b,world,c,0,w*j/views,w*(j+1)/views-w*j/views,grid,j);
            }
        }
        postProcess();
    }
