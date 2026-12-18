#include <cassert>
#include <format>
#include <climits>
#include "../native/PanelSpellTree.h"
#include "../native/PanelRowChanges.h"

int main()
{
    using namespace panel46;
    for(auto grid:{Grid{309,760,7,5},Grid{54,1172,22,2},Grid{54,1172,14,4},
                   Grid{54,1172,12,3},Grid{54,1172,12,4}}){
        assert(grid.x(0)==grid.left);
        for(int i=1;i<grid.count;++i)
            assert(grid.x(i)-grid.x(i-1)-grid.width(i-1)==grid.gap);
        assert(grid.x(grid.count-1)+grid.width(grid.count-1)==grid.left+grid.span);
    }
    State s;
    Report r;
    for(int rank=0;rank<=10;++rank){
        r.rank=rank;r.canStrengthen=rank>=4;
        for(auto page:{Page::home,Page::skills,Page::traits,Page::progress}){
            s.page=page;
            for(const auto& op:layout(r,s)){
                if(!controlKind(op.kind) || op.id<0)continue;
                assert(op.x>=0 && op.y>=0 && op.x+op.w<=1280 && op.y+op.h<=720);
            }
        }
    }
    for(int i=1;i<=5;++i){
        for(bool enough:{false,true}){
            r.energy=enough?5000.f:0.f;
            std::vector<Op> ops;
            purchaseDialog(ops,r,i);
            assert(ops.back().id==(enough?73:-1));
            assert(controlKind(ops.back().kind)==enough);
        }
    }
    spellpanel::Tree tree;
    tree.update=false;tree.select(3);
    assert(tree.selected==3 && !tree.update);
    tree.flip(1);assert(tree.selected==-1 && tree.update);
    const std::vector<Op> before{{"option",0,0,130,40,1,"Test","10"}};
    auto after=before;after[0].b="11";int writes=0;
    assert(WriteRowChanges(before,after,[&](size_t n,const auto&){++writes;return n==7;}));
    assert(writes==1);
}
