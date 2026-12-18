function drawerLayerTest(){
    var ops=["transformSide",867,109,365,533,-1,"","",
             "transformPick",1162,133,62,30,160,"收起","chevron",
             "tab",877,116,138,30,161,"部位设置","active",
             "head",919,186,300,34,-1,"胸甲","",
             "listViewport",882,228,335,290,-1,"0","32",
             "option",882,230,335,29,10,"切换胸甲","海伦娜魅魔",
             "disabled",882,262,335,29,-1,"禁用",""];
    var roles=["|","|","selectedTab|","|","|","|list:TransformPart0","|list:test","Keys","Pad"];
    for(var pass=0;pass<2;pass++){
        _root.present(ops,-1,6,16/9,roles);
        var surface=uxRowCells[0].mc._parent;
        var handle=uxRowCells[1].mc._parent;
        var list=panel.drawer.list;
        if(surface!=panel.drawer.drawerSurface || surface.getDepth()>=list.getDepth())return "background covers list";
        if(handle!=panel.drawerToggle || handle.getDepth()<=panel.drawer.getDepth())return "background covers handle";
        if(uxRowCells[5].mc._parent!=list || uxRowCells[6].mc._parent!=list)return "unmasked rows";
        if(highlights[10]._parent.onRelease==undefined || highlights[160]._parent.onRelease==undefined ||
           uxRowCells[6].mc.setting0.onRelease!=undefined)return "drawer action eligibility";
        _root.present(["transformSide",1164,109,68,533,-1,"","",
                       "transformPick",1170,125,54,30,160,"展开","chevron|back"],-1,6,16/9);
        if(uxRowCells[1].mc._parent!=panel.drawerToggle)return "handle hidden while closing";
    }
    return "ok";
}
function refitControls(){
    var drawerResult=drawerLayerTest();
    if(drawerResult!="ok")return drawerResult;
    var ops=["spellNode",30,100,110,64,401,"shock|locked|active","A",
             "disabled",160,100,220,42,-1,"Learn","","toggleOff",30,195,240,42,12,"Filter","Off",
             "row",30,254,380,32,-1,"Energy","5000","option",30,305,240,42,92,"Close",""];
    var roles=["|a","|learn","toggleOff|switch","|value","close|close","Keys","Pad"];
    _root.present(ops,401,5,16/9,roles);
    if(highlights[401]._parent.onRelease==undefined || !highlights[401]._parent.enabled)return "locked detail";
    if(uxFocusRects[-1]!=undefined || uxRowCells[1].mc.setting0.onRelease!=undefined)return "disabled handler";
    var toggle=highlights[12]._parent;
    toggle.onPress();
    if(!toggle.down || _root.pressID!=12)return "off switch press";
    toggle.onRelease();
    if(_root.clicked!=12 || toggle.down)return "switch release";
    var cell=uxRowCells[3];
    if(!uxPatchValue(3,"4900") || cell.b!="4900" || cell.mc.valueField.text!="4900")return "value patch";
    if(uxPatchValue(0,"changed"))return "wrong fast route";
    uxShowTip("A long value");
    if(uxHint._alpha!=0)return "tooltip not delayed";
    uxHideTip();
    var close=highlights[92]._parent;
    close.onPress();
    if(panel.fadeGoal!=72)return "exit fade";
    close.onReleaseOutside();
    if(panel.fadeGoal!=100)return "cancelled exit fade";
    close.onPress();close.onRelease();
    if(panel.fadeGoal!=100 || _root.clicked!=92)return "panel left dim while waiting for close";
    close.onPress();close.onUnload();
    if(panel.fadeGoal!=100)return "replaced close button left panel dim";
    var groups=["button",30,112,300,36,0,"Available","12",
                "button",345,112,300,36,1,"Known","8"];
    _root.present(groups,0,2,16/9,["selected|available","|known","Keys","Pad"]);
    if(uxRowCells[0].mc.valueField.text!="12" || uxRowCells[1].mc.valueField.text!="8")
        return "selected filter count hidden";
    _root.present(ops,42,5,16/9,roles);
    ops[8]="button";ops[13]=42;
    _root.present(ops,42,5,16/9,roles);
    if(highlights[42]._parent.onRelease==undefined)return "reenable";
    ops[8]="disabled";ops[13]=-1;
    _root.present(ops,12,5,16/9,roles);
    if(highlights[42]!=undefined || uxFocusRects[42]!=undefined)return "stale hit";
    var kinds=["button","option","tab","toggleOn","toggleOff","range","paletteChip","transformPick",
               "potionButton","upgradeIcon","spellNode","spellIcon","scrollThumb"];
    var aa=["Confirm","Option","Menu","A","B","Range","#CC7799","Slot","Mix","1","shock|locked","book|ready","0"];
    var bb=["","","","On","Off","3|0.3|0|10|1","","torso|active|Helena","","","Bolt","","9"];
    var rows=[];
    for(var i=0;i<kinds.length;i++){
        rows.push(kinds[i],40+(i%4)*270,100+Math.floor(i/4)*84,245,42,200+i,aa[i],bb[i]);
    }
    _root.present(rows,200,4,16/9);
    for(var i=0;i<kinds.length;i++){
        var id=200+i;
        var control=highlights[id]._parent;
        if(kinds[i]=="upgradeIcon"){
            var holder=uxRowCells[i].mc;
            for(var name in holder)if(holder[name].index==id && holder[name].onRelease!=undefined)control=holder[name];
        }
        if(kinds[i]=="scrollThumb"){
            var cell=uxRowCells[i].mc;
            control=cell["scroll"+id];
        }
        if(uxFocusRects[id]==undefined || control.onRelease==undefined)return "missing control "+kinds[i];
        control.onPress();control.onRelease();
        if(_root.clicked!=id)return "wrong action "+kinds[i];
    }
    _root.uxUseClickQueue=true;
    for(var i=0;i<32;i++){
        var button=200+(i%2);
        highlights[button]._parent.onPress();highlights[button]._parent.onRelease();
    }
    for(var i=0;i<32;i++)if(uxNextClick()!=200+(i%2))return "click order";
    uxPostClick(201);rows[14]="Different option";_root.present(rows,200,4,16/9);
    if(uxNextClick()!=-1)return "stale click";
    _root.uxUseClickQueue=false;
    return "ok";
}
apiMonitor.addCallback("refitControls",_root,refitControls);
function editCost(ops,page,aspect,iterations,fast){
    _root.present(ops,-1,page,aspect);
    var row=0;
    while(row<ops.length && (ops[row]!="row" || !ops[row+7]))row+=8;
    if(row==ops.length)return -1;
    var at=getTimer();
    for(var i=0;i<iterations;i++){
        var value=String(100+i);
        ops[row+7]=value;
        if(fast){
            if(!uxPatchValue(row/8,value))return -2;
            setFocus(-1);
        }else{
            psqProfiledPresent(ops,-1,page,aspect);
        }
    }
    return getTimer()-at;
}
apiMonitor.addCallback("editCost",_root,editCost);
