#include <tuple>
struct HUD{
    using Ink=D2D1::ColorF;
    using Rect=D2D1_RECT_F;
    ID2D1RenderTarget* t=nullptr;
    ComPtr<ID2D1SolidColorBrush> brush;
    IDWriteFactory* factory=nullptr;
    map<tuple<int,int,int,int>,ComPtr<IDWriteTextFormat>> fonts;
    float w=0,h=0,scale=1,mx=-1,my=-1,tx0=0,tx1=0;
    float mix0=0,mix1=0;
    struct Hit{Rect r;int key;};
    vector<Hit> keys;
    const Ink paper{0xfff5f9u},gold{0xfac7dbu},dusk{0x211324u},ash{0xd9d5e2u},rose{0xff9bc6u};
    static Ink opacity(Ink a,float v){a.a=v;return a;}
    ID2D1SolidColorBrush* ink(Ink c){brush->SetColor(c);return brush.Get();}
    static bool inside(Rect a,float x,float y){return x>=a.left&&x<=a.right&&y>=a.top&&y<=a.bottom;}
    void box(float x,float y,float dx,float dy,Ink c,float r=0,bool line=false){
        auto rect=D2D1::RoundedRect(D2D1::RectF(x,y,x+dx,y+dy),r,r);
        if(line)t->DrawRoundedRectangle(rect,ink(c),1);
        else t->FillRoundedRectangle(rect,ink(c));
    }
    void line(float x,float y,float ex,float ey,Ink c,float thick=1){
        t->DrawLine({x,y},{ex,ey},ink(c),thick);
    }
    void dot(float x,float y,float r,Ink c){t->FillEllipse(D2D1::Ellipse({x,y},r,r),ink(c));}
    void gradient(float from,float to,float opacity){
        D2D1_GRADIENT_STOP stops[]={{0,Ink(0x181425u,opacity)},{1,Ink(0x181425u,0)}};
        ComPtr<ID2D1GradientStopCollection> colors;
        hr(t->CreateGradientStopCollection(stops,2,&colors));
        ComPtr<ID2D1LinearGradientBrush> g;
        hr(t->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties({0,from},{0,to}),colors.Get(),&g));
        t->FillRectangle(D2D1::RectF(0,min(from,to),w,max(from,to)),g.Get());
    }
    void write(const wstring& s,float x,float y,float width,float size,Ink color,int weight=0,int align=0,int face=0){
        auto& f=fonts[make_tuple(int(size*10),weight,align,face)];
        if(!f){
            auto fam=face==1?L"Georgia":face==2?L"Consolas":face==3?L"Segoe UI":L"Microsoft YaHei UI";
            hr(factory->CreateTextFormat(fam,nullptr,weight?DWRITE_FONT_WEIGHT_SEMI_BOLD:DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,size,L"zh-CN",&f),"UI font");
            f->SetTextAlignment(align==1?DWRITE_TEXT_ALIGNMENT_CENTER:align==2?DWRITE_TEXT_ALIGNMENT_TRAILING:DWRITE_TEXT_ALIGNMENT_LEADING);
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        t->DrawText(s.c_str(),UINT32(s.size()),f.Get(),D2D1::RectF(x,y-size*1.06f,x+width,y+size*1.06f),ink(color),D2D1_DRAW_TEXT_OPTIONS_NONE,DWRITE_MEASURING_MODE_NATURAL);
    }
    #include "desk.inc"
    #include "plate.inc"
};
