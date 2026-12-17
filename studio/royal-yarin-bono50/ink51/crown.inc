    // Three physical orders: an open rose tracery, a rotating engraved band and a freestanding crown.
    // All motifs are procedural curves. UVs and intersections remain stable while rewinding the clock.
    void coronet(float now,float height,float alpha,float size,float flatten,float emboss){
        if(alpha<.001f||size<.025f)return;
        const float z=height,boost=alpha*(.58f+.42f*scale);
        float ringAngle=now*.49f,offset=.21f*cosf(1.64f*now);
        auto P=[&](float angle,float radius,float lift=0.f){
            V p=polar(angle,radius*size,z+lift*flatten);
            p.z+=flatten*(p.y*.032f*cosf(now)-p.x*.041f*sinf(now+.33f));
            return p;
        };
        auto circle=[&](float radius,float h,float width,V tone,int d=1,float gap=0.f,float rate=.65f){
            int n=(radius>40?256:192);
            V q=P(0,radius,h);
            for(int j=1;j<=n;j++){
                float a=tau*j/n;V p=P(a,radius,h);
                float gate=.5f-.5f*cosf((a-ringAngle)*d);
                if(gate>gap){
                    float v=.68f+.44f*powf(.5f+.5f*cosf(4*a+now*rate*8),8);
                    line(q,p,width*size,tone*(boost*v*behind(p)),.20f*boost);
                }
                q=p;
            }
        };
        // Dark channel and twin gold milled edges give a readable silhouette against the dress.
        for(int i=0;i<256;i++){
            float a=tau*i/256,b=tau*(i+1)/256;
            V p=P(a,51.9f),q=P(b,51.9f);
            float op=alpha*behind(p);
            quad(P(a,44),P(a,52),P(b,52),P(b,44),V{.111f,.012f,.062f}*op,.52f*op);
            quad(P(a,51.65f,-2.68f),P(b,51.65f,-2.68f),P(b,51.65f,2.68f),P(a,51.65f,2.68f),V{.14f,.012f,.06f}*op,.64f*op);
        }
        circle(23.4f,.04f,.21f,rose*.96f);
        circle(26.3f,.08f,.112f,gold*.97f,8,.18f);
        circle(40.8f,-.1f,.19f,petal*1.32f);
        circle(42.2f,-.1f,.27f,sun*.94f,8,.10f);
        circle(44.25f,0,.168f,gold*1.3f);
        circle(50.89f,.45f,.12f,pearl*1.34f);
        for(int s:{-1,1}){
            circle(51.9f,2.69f*s,.28f,rose*1.53f);
            circle(52.28f,3.3f*s,.095f,gold*1.43f);
            circle(54,3.17f*s,.17f,petal,16,.32f);
        }
        if(emboss>.012f)circle(62.6f,.4f,.12f,rose*.76f,8,.64f,-1.f);
        // Each carved petal is a mirror pair of scrolls with a thin heart-shaped vein.
        for(int j=0;j<8;j++){
            float a=tau*j/8.f-.41f*now+offset;float gain=boost*behind(P(a,36));
            float h=.63f;
            for(int d:{-1,1}){
                auto pt=[&](float v,float r,float s=0.f){return P(a+v*d,r,h+s);};
                arc(pt(0,23.5f),pt(.505f,27,1),pt(.315f,40,2),pt(0,43),.26f*size,rose*(1.13f*gain),18,.16f*gain);
                arc(pt(0,25),pt(.31f,28,.85f),pt(.275f,35,2),pt(0,39.7f),.15f*size,gold*gain,14);
                arc(pt(0,30),pt(.183f,25),pt(.216f,34),pt(0,36.3f),.21f*size,ivory*(1.17f*gain),16);
                arc(pt(.31f,32),pt(.201f,41),pt(.498f,41),pt(.393f,31),.125f*size,sun*gain,12);
                line(pt(.393f,26),pt(.393f,36),.13f*size,pearl*gain);
            }
            glimmer(P(a,23.62f,1),1.8f*size,ivory*gain,now*.25f);
        }
        // Radial engraved runic band, each character is a little branch, never font text.
        for(int j=0;j<96;j++){
            float a=j*tau/96+ringAngle;
            float r=46.9f,h=.36f;
            V base=P(a,r);
            float b=boost*behind(base);
            V color=mix(gold,pearl,.38f)*b*(.71f+.4f*powf(.5f+.5f*cosf(6.f*a-now*7.5f),4));
            int key=(j*13+j/6*7+j%9)%17;
            auto letter=[&](float x,float y){return P(a+x*.019f,r+y*1.98f,h);};
            if(!(j%6)){
                glimmer(base,2.23f*size,ivory*b,.57f+now*.26f);
            }else{
                line(letter(-.38f,-1),letter(.01f,1.14f),.115f*size,color);
                float q=(key&1)?.72f:-.7f;
                line(letter(-.9f,q),letter(.84f,-q),.125f*size,color);
                if(key&2)line(letter(-.38f,-1),letter(.84f,-q),.114f*size,color);
                if(key&4)line(letter(-.91f,q),letter(.01f,1.14f),.12f*size,color);
                if(key&8)line(letter(.85f,.81f),letter(.62f,-.74f),.134f*size,color);
            }
            // The face at eye level has a continuous chevron rhythm.
            float e=a+.0302f;
            V pigment=rose*(b*.875f);
            line(P(a,51.98f,-2.26f),P(e,51.98f,2.27f),.138f*size,pigment);
            line(P(e,51.98f,2.27f),P(a+tau/96,51.98f,-2.26f),.112f*size,gold*(b*.78f));
            if(j%3==0)line(P(a,51.8f,-1.8f),P(a,51.8f,1.96f),.162f*size,pearl*b);
        }
        // Eight pointed arches with suspended rubies, thorns and a two-lobed heart on each axis.
        for(int j=0;j<16;j++){
            float a=tau*j/16.f-ringAngle*.70f+.26f;
            const bool tall=!(j%2);
            float b=behind(P(a,55))*boost*(.45f+.55f*emboss);
            float peak=(tall?11.7f:6.f)*emboss;
            float lift=(.8f+.25f*cosf(3*now+4*a))*emboss;
            auto crest=[&](float k,float r,float high){return P(a+k,r,high+lift);};
            for(int s:{-1,1}){
                float sg=float(s);
                auto arm=[&](float d,float r,float h){return crest(sg*d,r,h);};
                arc(arm(.197f,52,2.9f),arm(.074f,58,0),arm(.029f,55.5f,peak*.71f),arm(0,56,peak+2),.224f*size,gold*(b*1.24f),14,.3f*b);
                arc(arm(.195f,52,-2.5f),arm(.071f,55,-2),arm(.058f,56,-peak*.31f),arm(0,55.9f,-peak*.65f),.176f*size,rose*(b*1.28f),10);
                arc(arm(.015f,55,peak+1),arm(.08f,54,peak*.68f),arm(.09f,55,peak*1.13f),arm(.18f,54,peak*.51f),.144f*size,petal*(b*1.18f),10);
                line(arm(0,55.8f,4),arm(.050f,55.8f,0),.179f*size,pearl*b);
                line(arm(0,55.8f,-4),arm(.050f,55.8f,0),.161f*size,sun*b);
                V point=arm(.055f,55.2f,0);
                quad(arm(0,56,3.61f),point,arm(0,56,-3.66f),arm(0,57.6f,0),mix(petal,ivory,s<0?.06f:.52f)*b,.57f*b);
                if(tall){
                    arc(arm(0,57,peak*.48f),arm(.153f,58,peak*1.14f),arm(.071f,62.8f,peak*.32f),arm(0,60,0),.187f*size,rose*b,15);
                    line(arm(.022f,57.7f,-.42f),arm(0,68,0),.21f*size,ivory*b,.21f*b,.15f);
                    arc(arm(.16f,57,0),arm(.11f,62,1),arm(.031f,58.8f,.45f),arm(0,66,.1f),.16f*size,gold*b,8);
                }
            }
            glow(crest(0,55,0),6.f*size,petal*(.89f*b));
            glimmer(crest(0,56,peak+2),size*(tall?3.1f:1.7f),ivory*(b*1.2f),now*.21f);
            if(tall)glimmer(crest(0,68,0),2.4f*size,pearl*b,.6f);
        }
        // Arcing tracers pass from the engraving to the next active seal.
        for(int i=0;i<4;i++){
            float a=now*(i%2?1.88f:-2.46f)+i*tau/4;
            float r=i%2?60.2f:27.2f,h=i%2?2.9f:-.81f;
            V last=P(a,r,h);
            float lighting=behind(last)*boost;
            glimmer(last,size*3.17f,pearl*(lighting*1.63f),.02f);
            for(int j=1;j<=46;j++){
                float u=j/46.f;
                V p=P(a+u*(i%2?-1.13f:1.21f),r+u*1.2f,h-3*flatten*u);
                line(last,p,.28f*size,rose*((1-u)*boost*behind(p)));
                last=p;
            }
        }
    }
