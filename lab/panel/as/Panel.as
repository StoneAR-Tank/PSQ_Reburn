// Shared renderer and style layer migrated from the v0.46 installer.
function uxPress(id)
{
   var g = highlights[id];
   if(g != undefined)
   {
      g._alpha = 100;
      glowTo(g,g.uxPointer ? 55 : 0);
   }
}
var cellsBuilt = 0;
var cellsKept = 0;
var uxGlyph = {};
var gi = 0;
while(gi < uxChars.length)
{
   uxGlyph["_" + uxChars.charCodeAt(gi)] = 1;
   gi++;
}
var uxIndex = uxLang == "en" ? 1 : (uxLang == "ja" ? 2 : (uxLang == "tw" ? 3 : (uxLang == "ko" ? 4 : 0)));
if(labels == undefined)
{
   labels = {};
}
labels["_" + "关闭菜单"] = ["关闭菜单","Close","閉じる","關閉","메뉴 닫기"][uxIndex];
labels["_" + "法术学习"] = ["法术学习","Spell Learning","呪文習得","法術學習","주문 학습"][uxIndex];
labels["_" + "吸收龙魂"] = ["吸收龙魂","Absorb Souls","ドラゴンソウル吸収","吸收龍魂","용의 영혼 흡수"][uxIndex];
labels["_" + "吸取龙魂"] = ["吸取龙魂","Absorb Souls","ドラゴンソウル吸収","吸取龍魂","용의 영혼 흡수"][uxIndex];
labels["_" + "累计强化"] = ["累计强化","Total upgrades","累計強化","累計強化","누적 강화"][uxIndex];
labels["_" + "消耗魅魔能量"] = ["消耗魅魔能量","Energy cost","消費エネルギー","消耗魅魔能量","소모되는 서큐버스 에너지"][uxIndex];
labels["_" + "强化后剩余"] = ["强化后剩余","Energy after upgrade","強化後の残量","強化後剩餘","강화 후 잔여량"][uxIndex];
labels["_" + "尚缺能量"] = ["尚缺能量","Energy needed","不足エネルギー","尚缺能量","부족한 에너지"][uxIndex];
labels["_" + "确认强化"] = ["确认强化","Confirm","強化する","確認強化","강화 확인"][uxIndex];
labels["_" + "能量不足"] = ["能量不足","Insufficient energy","エネルギー不足","能量不足","에너지 부족"][uxIndex];
labels["_" + "取消"] = ["取消","Cancel","キャンセル","取消","취소"][uxIndex];
labels["_" + "强化生命上限"] = ["强化生命上限","Increase max health","最大体力を強化","強化生命上限","최대 체력 강화"][uxIndex];
labels["_" + "强化法力上限"] = ["强化法力上限","Increase max magicka","最大マジカを強化","強化法力上限","최대 매지카 강화"][uxIndex];
labels["_" + "强化耐力上限"] = ["强化耐力上限","Increase max stamina","最大スタミナを強化","強化耐力上限","최대 지구력 강화"][uxIndex];
labels["_" + "强化负重上限"] = ["强化负重上限","Increase carry weight","所持重量を強化","強化負重上限","최대 소지 무게 강화"][uxIndex];
labels["_" + "强化天赋点"] = ["强化天赋点","Gain a perk point","パークポイントを獲得","強化天賦點","특성 포인트 획득"][uxIndex];
labels["_" + "方向键选择　Enter 确认　Q / E 切换标签　Esc 返回"] = ["方向键选择　Enter 确认　Q / E 切换标签　Esc 返回","Arrows: select   Enter: confirm   Q / E: tabs   Esc: back","矢印：選択　Enter：決定　Q / E：タブ　Esc：戻る","方向鍵選擇　Enter 確認　Q / E 切換標籤　Esc 返回","방향키 선택　Enter 확인　Q / E 탭 전환　Esc 뒤로"][uxIndex];
labels["_" + "方向键选择　A 确认　LB / RB 切换标签　B 返回"] = ["方向键选择　A 确认　LB / RB 切换标签　B 返回","D-pad: select   A: confirm   LB / RB: tabs   B: back","方向キー：選択　A：決定　LB / RB：タブ　B：戻る","方向鍵選擇　A 確認　LB / RB 切換標籤　B 返回","방향 패드 선택　A 확인　LB / RB 탭 전환　B 뒤로"][uxIndex];
var uxClose = labels["_" + "关闭菜单"];
var uxKeys = labels["_" + "方向键选择　Enter 确认　Q / E 切换标签　Esc 返回"];
var uxPad = labels["_" + "方向键选择　A 确认　LB / RB 切换标签　B 返回"];
present = function(ops, focus, page, aspect, roles)
{
   uxHideTip();
   uxNativeText = roles != undefined;
   if(uxNativeText)
   {
      uxKeys = roles[ops.length / 8];
      uxPad = roles[ops.length / 8 + 1];
   }
   if(aspect <= 0)
   {
      aspect = 1280 / 720;
   }
   // kExactFit stretches both coordinates. Fit the complete authored
   // viewport once so that glyphs, bodies and round masks stay proportional.
   _root.sgAspectX = Math.max(1,aspect * 720 / 1280);
   _root.sgAspectY = Math.max(1,1280 / (720 * aspect));
   layoutX = 1;
   layoutY = 1;
   cellsBuilt = 0;
   cellsKept = 0;
   uxRowCells = [];
   uxClickKeys = {};
   var previousPage = displayedPage;
   var reuse = _root.panel != undefined && backdrop.layoutAspect == aspect;
   if(!reuse && _root.panel != undefined)
   {
      _root.panel.removeMovieClip();
   }
   if(_root.backdrop == undefined || backdrop.layoutAspect != aspect)
   {
      if(_root.backdrop != undefined)
      {
         _root.backdrop.removeMovieClip();
      }
      if(_root.sgEdge==undefined){
         var edge=clip(_root,"sgEdge",0,0);
         material(edge,"plumSlate",0,0,1280 * uxStage,720 * uxStage);
         var edgeDim=clip(edge,"shade",0,0);
         box(edgeDim,0,0,1280 * uxStage,720 * uxStage,0x0C0610,79);
         edge.enabled=false;
      }
      var bg = clip(_root,"backdrop",0,0);
      bg.layoutAspect = aspect;
      bg._xscale = 100 * uxStage / layoutX;
      bg._yscale = 100 * uxStage / layoutY;
      material(bg,"plumSlate",0,0,1280 * layoutX,720 * layoutY);
      box(bg,0,0,1280 * layoutX,720 * layoutY,0x100915,81);
      material(bg,"sgSky",0,0,1280 * layoutX,77 * layoutY);
      sgTitle(bg);
      line(bg,31 * layoutX,677 * layoutY,1249 * layoutX,677 * layoutY,0x88384E,38);
   }
   var c = reuse ? _root.panel : clip(_root,"panel",0,0);
   var root = c;
   var fresh = {};
   var occurrences = {};
   if(!reuse)
   {
      cached = {};
      root.homeCells={};
      focusedGlow = -1;
      meters = [];
      uxXp = 0;
      var growth = clip(root,"growthBackground",0,0);
      var details = clip(root,"detailsBackground",0,0);
      sgLeather(growth,27*layoutX,96*layoutY,412*layoutX,572*layoutY);
      material(growth,"sgPage",446*layoutX,91*layoutY,811*layoutX,582*layoutY);
      material(details,"sgPage",33*layoutX,91*layoutY,1214*layoutX,571*layoutY);
      clip(root,"body",0,0);
      var drawer = clip(root,"drawer",0,0);
      clip(drawer,"drawerSurface",0,0);
      var list = clip(drawer,"list",0,0);
      var listMask = clip(drawer,"listMask",0,0);
      list.setMask(listMask);
      clip(root,"drawerToggle",0,0);
      clip(root,"chrome",0,0);
      clip(root,"focusRing",0,0).enabled = false;
   }
   root._xscale = 100 * uxStage / layoutX;
   root._yscale = 100 * uxStage / layoutY;
   root.growthBackground._visible = page == 0;
   root.detailsBackground._visible = page != 0 && page != 6;
   sgSize();
   if(_root.sgGlint != 0)sgSpark();else if(root.dust != undefined)root.dust.removeMovieClip();
   highlights = [];
   uxFocusRects = [];
   displayedPage = page;
   var drawerX = 1280;
   var drawerOpen = false;
   var viewport;
   var shapeSheet=false;
   var heightField;
   var heightRange;
   var activeTab=-1;
   for(var j=0;j<ops.length;j+=8)
   {
      if(ops[j]=="tab" && ops[j+2]<90 && (ops[j+7]=="active" ||
         (uxNativeText && String(roles[j/8]).split("|")[0]=="selectedTab")))activeTab=ops[j+5];
      if(ops[j]=="transformArt" && ops[j+6]=="shape")shapeSheet=true;
      if(ops[j] == "transformSide")root.detailsBackground._visible = false;
      if(page == 6 && ops[j] == "transformSide")
      {
         drawerX = ops[j + 1];
         drawerOpen = ops[j + 3] > 110;
      }
      if(ops[j] == "listViewport")
      {
         viewport = {x:ops[j+1]*layoutX,y:ops[j+2]*layoutY,w:ops[j+3]*layoutX,
                     h:ops[j+4]*layoutY,first:Number(ops[j+6]),stride:Number(ops[j+7])*layoutY};
      }
   }
   var closingDrawer = root.drawerOpen && !drawerOpen && page == previousPage;
   var order = {};
   var list= root.drawer.list;
   if(viewport != undefined)
   {
      list._visible = true;
      uxScrollViewport(root.drawer,viewport,page == previousPage && reuse);
   }
   else if(!closingDrawer)
   {
      list._visible=false;
      list.first=undefined;
   }
   var i = 0;
   while(i < ops.length)
   {
      var k = ops[i];
      if(k == "listViewport")
      {
         i+=8;
         continue;
      }
      var x = ops[i + 1] * layoutX;
      var y = ops[i + 2] * layoutY;
      var w = ops[i + 3] * layoutX;
      var h = ops[i + 4] * layoutY;
      var id = ops[i + 5];
      var a = ops[i + 6];
      var b = ops[i + 7];
      if(a == null || a == undefined || String(a) == "null")a = "";
      if(b == null || b == undefined || String(b) == "null")b = "";
      var metadata = uxNativeText ? String(roles[i / 8]).split("|") : [];
      var role = metadata[0];
      if(shapeSheet && k=="range" && (id==41 || id==44 || id==47 || id<0))role="sgBodyRail";
      if(shapeSheet && k=="tab" && (id==182 || id==183))role=(b=="active" || role=="sgSubOn" || role=="selectedTab")?"selectedTab":"sgBodyTab";
      if(!uxNativeText && k == "tab" && b == "active")role = "selectedTab";
      if(!uxNativeText && (k == "toggleOn" || k == "toggleOff"))role = k;
      if(role == "toggleOn" || role == "toggleOff")k = "option";
      var chrome = k == "header" || (k == "tab" && y < 90 * layoutY);
      var inDrawer = x >= drawerX * layoutX && y >= 96 * layoutY;
      var fixedToggle = page == 6 && id == 160;
      var sidebar = drawerOpen && inDrawer && !fixedToggle;
      var listItem = sidebar && viewport != undefined && String(metadata[1]).indexOf("list:") == 0;
      var canvas = root.body;
      if(chrome)canvas = root.chrome;
      else if(fixedToggle)canvas = root.drawerToggle;
      else if(sidebar && k == "transformSide")canvas = root.drawer.drawerSurface;
      else if(listItem)canvas = list;
      else if(sidebar)canvas = root.drawer;
      if(id >= 0 && k != "emblem" && k != "meter")
         uxFocusRects[id] = {x:x,y:y,w:w,h:h,drawer:sidebar,list:listItem};
      var stable = metadata[1];
      if(id>=0 && uxFocusRects[id]!=undefined)
         uxClickKeys[id]=page+"|"+activeTab+"|"+k+"|"+(stable ? stable : a);
      var anchor = stable ? stable : id >= 0 ? id : x + ":" + y;
      var base = canvas._name + ":" + k + ":" + anchor;
      var ordinal = occurrences[base] == undefined ? 0 : occurrences[base] + 1;
      occurrences[base] = ordinal;
      var key = base + ":" + ordinal;
      var prev = cached[key];
      if(prev == undefined && page == 0 && root.homeCells[key] != undefined){
         prev=root.homeCells[key];
         delete root.homeCells[key];
         prev.mc._visible=true;
      }
      var same = prev != undefined && prev.x == x && prev.y == y && prev.kind == k &&
         prev.id == id && prev.w == w && prev.h == h && prev.role == role;
      if(same && ((prev.a == a && prev.b == b) || uxUpdateDisplay(prev,a,b)))
      {
         prev.a = a;
         prev.b = b;
         cellsKept++;
         fresh[key] = prev;
         if(id >= 0)
         {
            highlights[id] = prev.glow;
         }
      }
      else
      {
         if(prev != undefined)
         {
            prev.mc.removeMovieClip();
         }
         cellsBuilt++;
         var depth = canvas.getNextHighestDepth();
         c = canvas.createEmptyMovieClip("ux" + depth,depth);
         if(k == "paletteChip")
         {
            var chip = clip(c,"chip",x,y);
            box(chip,0,0,w,h,role == "selected" ? 0xFFE1B5 : 11766929,100);
            box(chip,2,2,w - 4,h - 4,Number("0x" + a.substr(1)),100);
            var hi = clip(chip,"glow",0,0);
            box(hi,0,0,w,h,16769497,32);
            highlights[id] = hi;
            wire(chip,hi,id);
            if(id < 0)chip._alpha=58;
         }
         if(k == "scrollThumb")
         {
            uxScroll(c,id,x,y,w,h,Number(a),Number(b));
         }
         if(k == "helpText")
         {
            c.labelField = uxText(c,a,x,y,w,h,17,ivory,"left",true);
         }
         if(k == "header") { }
         else if(String(k).substr(0,2) == "sg")
         {
            sgDecoration(c,k,x,y,w,h,a,b);
         }
         else if(k == "transformPick")
         {
            psqTransformPick(c,id,x,y,w,h,a,b);
            if(id < 0)c._alpha=58;
         }
         else if(k == "potionArt")
         {
            material(c,"psqAlchemy_" + a,x,y,w,h);
            if(a=="cauldron" && b!="")sgBrew(c,x,y,w,h,b);
         }
         else if(k == "potionMeter")
         {
            psqPotionMeter(c,x,y,w,h,a);
         }
         else if(k == "potionButton" || k == "potionDisabled")
         {
            psqPotionButton(c,id,x,y,w,h,a,b,id >= 0);
         }
         else if(k == "transformArt")
         {
            if(a == "portrait")
            {
               var cx = x+w/2;
               material(c,"sgAura",cx-286*layoutX,96*layoutY,572*layoutX,572*layoutY);
               material(c,"sgFigure",cx-283*layoutX,98*layoutY-119*layoutY,566*layoutX,810*layoutY);
            }
            else material(c,"psqTransform_" + a,x,y,w,h);
         }
         else if(k == "transformLink")
         {
            var color = a == "active" ? 15842463 : 10579318;
            var opacity = a == "active" ? 88 : 46;
            var bend = x + (w > x ? 16 : -16);
            var lead = clip(c,"transformLead" + c.getNextHighestDepth(),0,0);
            line(lead,x,y,bend,y,color,opacity);
            line(lead,bend,y,w,h,color,opacity);
            diamond(lead,w,h,a == "active" ? 3 : 2,color);
         }
         else if(k == "transformStage" || k == "transformSide")
         {
            if(k=="transformStage")sgLeather(c,x,y,w,h);
            else material(c,"sgPage",x-5,y-5,w+10,h+10);
         }
         else if(k == "option" || k == "toggleOn" || k == "toggleOff" || k == "tab" || k == "disabled" || k == "range")
         {
            setting(c,k,id,x,y,w,h,a,b,role,stable);
         }
         else if(k == "spellNode" || k == "spellIcon")
         {
            spellTile(c,id,x,y,w,h,a,b);
         }
         else if(k == "spellLink" || k == "spellDivider")
         {
            if(k=="spellDivider")line(c,x,y,x,y+h,8150385,65);
            else {
               var lit=a=="ready" || a=="known";
               var color=a=="ready"?0xFF5D94:a=="known"?0xFFD1D6:0xA77D91;
               if(lit)box(c,x-1.5,y,3,h,color,18);
               line(c,x,y,x,y+h,color,lit?91:50);
            }
         }
         else if(k == "spellName")
         {
            textAt(c,a,x,y,w,27,ivory,"center");
         }
         else if(k == "upgradeIcon")
         {
            upgradeIcon(c,id,x,y,w,h,Number(a));
         }
         else if(k == "purchaseSheet")
         {
            purchaseSheet(c,x,y,w,h,Number(a));
         }
         else if(k == "centerSmall")
         {
            textAt(c,a,x,y,w,17,muted,"center");
         }
         else if(k == "gainHero")
         {
            textAt(c,a,x,y,w,58,15780282,"center");
         }
         else if(k == "rankTitle")
         {
            engravedTitleText(c,uxTranslate(a),x,y,w,35,ivory,"center");
         }
         else if(k == "skillTrack")
         {
            box(c,x,y,w,h,4665405,100);
            box(c,x,y,w * Number(a),h,12421019,100);
         }
         else if(k == "swatch")
         {
            box(c,x,y,w,h,Number("0x" + a.substr(1)),100);
            if(w<=70)textAt(c,a,x-104,y+(h-21)/2,94,15,ivory,"right");
            else textAt(c,a,x,y + h + 6,w,15,ivory,"center");
         }
         else if(k == "title")
         {
            textAt(c,a,x,y,w,33,ivory);
         }
         else if(k == "small")
         {
            textAt(c,a,x,y,w,16,muted);
         }
         else if(k == "head")
         {
            textAt(c,a,x,y,w,22,ivory);
            line(c,x,y + 32,x + w,y + 32,7819620,67);
            line(c,x,y + 32,x + 32 * layoutX,y + 32,13608580,96);
            diamond(c,x + 36 * layoutX,y + 32,2 * layoutX,10856344);
         }
         else if(k == "row")
         {
            line(c,x,y + h + 2,x + w,y + h + 2,7426915,32);
            var split = page == 2 ? 0.67 : 0.6;
            c.labelField = textAt(c,a,x,y,w * split - 4,17,ivory);
            c.valueField = textAt(c,b,x + w * split,y,w * (1 - split),17,pink,"right");
         }
         else if(k == "button")
         {
            setting(c,id < 0 ? "disabled" : "option",id,x,y,w,h,a,b,role == "primary" ? "confirm" : role);
         }
         else if(k == "meter")
         {
            meter(c,id,x,y,w,a,b);
         }
         else if(k == "emblem" && id > 0)
         {
            var cr = Math.min(w,h) / 2;
            var ex = x + w / 2;
            var ey = y + h / 2;
            crestSocket(c,ex,ey,cr + 8);
            var emblemShadow = c.attachMovie("rank" + id,"emblemShadow",c.getNextHighestDepth());
            emblemShadow._x = ex - cr + 1.2;
            emblemShadow._y = ey - cr + 2.4;
            emblemShadow._xscale = emblemShadow._yscale = Math.min(w,h) / 224 * 100;
            iconSilhouette(emblemShadow,78);
            var emblem = c.attachMovie("rank" + id,"emblem",c.getNextHighestDepth());
            emblem._x = ex - cr;
            emblem._y = ey - cr;
            emblem._xscale = emblem._yscale = Math.min(w,h) / 224 * 100;
         }
         fresh[key] = {x:x,y:y,id:id,kind:k,role:role,mc:c,a:a,b:b,w:w,h:h,glow:highlights[id]};
      }
      uxRowCells[i / 8] = fresh[key];
      if(shapeSheet && k=="transformPick" && id==178)heightField=fresh[key].mc.heightField;
      if(k=="range" && id>=0){
         uxFocusRects[id].range=fresh[key].mc.liveRail;
         if(role=="sgBodyRail")uxFocusRects[id].bodyRail=fresh[key].mc.liveRail;
         if(role=="sgBodyRail" && id==41)heightRange=fresh[key].mc.liveRail;
      }
      var layer = canvas._name;
      if(order[layer] == undefined)order[layer] = [];
      order[layer].push(fresh[key].mc);
      i += 8;
   }
   if(heightRange!=undefined){
      // Only bind controls from this draw. Detached cards are never retained on the root.
      heightRange.heightField=heightField;
      if(!heightRange.down && heightRange.livePosition!=heightRange.saved)heightRange.preview(heightRange.saved);
   }
   if(drawerOpen && !root.drawerOpen)uxDisposeClosingDrawer(root.drawer);
   for(var expired in cached)
   {
      if(fresh[expired] == undefined)
      {
         var unused=cached[expired];
         var stale = unused.mc;
         if(previousPage==0 && page!=0 && stale._parent==root.body &&
            (unused.kind=="emblem" || unused.kind=="rankTitle" || unused.kind=="upgradeIcon" ||
             unused.kind=="row" || unused.kind=="head" || unused.kind=="skillTrack" ||
             unused.kind=="small" || unused.kind=="centerSmall")){
            stale._visible=false;
            root.homeCells[expired]=unused;
            continue;
         }
         if(closingDrawer && (stale._parent == root.drawer || stale._parent == root.drawer.drawerSurface || stale._parent == list))
         {
            if(root.drawer.closingClips == undefined)root.drawer.closingClips = [];
            root.drawer.closingClips.push(stale);
         }
         else
         {
            stale.removeMovieClip();
         }
      }
   }
   for(var layer in order)
   {
      var clips = order[layer];
      for(var n=0;n<clips.length;n++)
      {
         if(clips[n].getDepth() != 10+n)clips[n].swapDepths(10+n);
      }
   }
   if(page==0){
      for(var obsolete in root.homeCells)root.homeCells[obsolete].mc.removeMovieClip();
      root.homeCells={};
   }
   cached = fresh;
   if(drawerOpen != root.drawerOpen)
   {
      uxMoveDrawer(root.drawer,drawerOpen,page == previousPage && reuse);
   }
   root.drawerOpen = drawerOpen;
   var rails=uxFocusRects[260]!=undefined || uxFocusRects[261]!=undefined || uxFocusRects[288]!=undefined || uxFocusRects[83].range!=undefined || uxFocusRects[41].range!=undefined;
   if(!reuse || root.hintTab != activeTab || root.hintTRX != rails){root.hintTab=activeTab;root.hintTRX=rails;footer();}
   setFocus(focus);
   if(!reuse && _root.sgMotion != 0){root._alpha=82;uxFadePanel(100);}
   if(page != previousPage && _root.sgMotion != 0)
   {
      var transition = root.body;
      transition._alpha = 85;
      transition._y = 3 * layoutY;
      transition.transitionStart = getTimer();
      transition.onEnterFrame = function()
      {
         this._alpha = 100 - 18*Math.pow(Math.max(0,1-(getTimer()-this.transitionStart)/145),2);
         this._y = 3 * layoutY * Math.pow(Math.max(0,1-(getTimer()-this.transitionStart)/145),2);
         if(this._alpha >= 100)delete this.onEnterFrame;
      };
   }
};

var uxClicks=[];
var uxClickHead=0;
var uxClickKeys={};
function uxPostClick(id,step){
   if(_root.uxUseClickQueue)
      uxClicks.push({id:id,key:uxClickKeys[id],time:getTimer(),step:step==undefined?0:step,range:_root.ratio,scroll:_root.scrollRatio});
   _root.clicked=id;
}
function uxNextClick(){
   var result=-1;
   while(uxClickHead<uxClicks.length){
      var e=uxClicks[uxClickHead++];
      if(e.key!=undefined && uxClickKeys[e.id]==e.key){
         _root.releaseStamp=e.time;
         _root.sgStep=e.step;
         _root.ratio=e.range;
         _root.scrollRatio=e.scroll;
         result=e.id;
         break;
      }
   }
   if(uxClickHead==uxClicks.length){uxClicks=[];uxClickHead=0;_root.clicked=-1;}
   else _root.clicked=uxClicks[uxClickHead].id;
   return result;
}
function uxScrollViewport(drawer,view,animate)
{
   var list=drawer.list;
   var mask=drawer.listMask;
   var clipBounds=view.x+":"+view.y+":"+view.w+":"+view.h;
   if(mask.boundsKey != clipBounds)
   {
      mask.boundsKey=clipBounds;
      mask.clear();
      box(mask,view.x,view.y,view.w,view.h,0xFFFFFF,100);
      list.first=undefined;
      list._y=0;
      delete list.onEnterFrame;
   }
   if(animate && list.first != undefined && view.first != list.first)
   {
      var delta=view.first-list.first;
      list.fromY=Math.max(-2,Math.min(2,delta))*view.stride*0.64;
      list._y=list.fromY;
      list.since=getTimer();
      list.onEnterFrame=function()
      {
         var t=Math.min(1,(getTimer()-this.since)/125);
         this._y=this.fromY*(1-t)*(1-t);
         uxPositionFocus();
         if(t>=1)delete this.onEnterFrame;
      };
   }
   list.first=view.first;
}

function uxDisposeClosingDrawer(drawer)
{
   for(var i=0;i<drawer.closingClips.length;i++)drawer.closingClips[i].removeMovieClip();
   drawer.closingClips = [];
}

function uxMoveDrawer(drawer,open,animate)
{
   delete drawer.onEnterFrame;
   drawer.closingClips = drawer.closingClips == undefined ? [] : drawer.closingClips;
   var offset = 365 * layoutX;
   if(!animate)
   {
      drawer._visible = open;
      drawer._x = open ? 0 : offset;
      if(!open)uxDisposeClosingDrawer(drawer);
      return;
   }
   if(open && !drawer._visible)drawer._x = offset;
   drawer._visible = true;
   drawer.fromX = drawer._x;
   drawer.destX = open ? 0 : offset;
   drawer.transitionStart = getTimer();
   drawer.onEnterFrame = function()
   {
      var t = Math.min(1,(getTimer() - this.transitionStart)/145);
      this._x = this.destX + (this.fromX - this.destX) * (1-t) * (1-t);
      uxPositionFocus();
      if(t >= 1)
      {
         this._visible = this.destX == 0;
         uxDisposeClosingDrawer(this);
         delete this.onEnterFrame;
      }
   };
}

var uxRowCells = [];
function uxPatchValue(index,value)
{
   var cell = uxRowCells[index];
   if(cell == undefined || cell.b == "" || value == "" || !uxUpdateDisplay(cell,cell.a,value))return false;
   cell.b = value;
   return true;
}
function uxUpdateDisplay(cell,a,b)
{
   if(cell.kind == "range" && cell.mc.liveRail != undefined && !cell.mc.liveRail.down)
   {
      if(cell.a != a || String(cell.b).split("|").slice(2).join("|") != String(b).split("|").slice(2).join("|"))return false;
      var position = Math.min(1,Math.max(0,Number(b.split("|")[1])));
      if(!isFinite(position))return false;
      cell.mc.liveRail.saved=position;
      cell.mc.liveRail.preview(position);
      return true;
   }
   if((cell.kind == "row" || cell.kind == "option") && cell.a == a && cell.b != "" && b != "" && cell.mc.valueField != undefined &&
      cell.role != "swatch" && !(String(b).length == 7 && String(b).charAt(0) == "#"))
      return uxReplaceText(cell.mc.valueField,b);
   if(cell.kind == "helpText" && cell.mc.labelField != undefined)
      return uxReplaceText(cell.mc.labelField,a);
   return false;
}

function uxReplaceText(field,text)
{
   var value = uxTranslate(text);
   if(!value.length || field.uxOverflow)return false;
   if(field.embedFonts)
   {
      for(var i=0;i<value.length;i++)
         if(uxGlyph["_" + value.charCodeAt(i)] != 1)return false;
   }
   field.text = value;
   return field.wordWrap || field.textWidth <= field._width - 4;
}


wire = function(slot, g, id)
{
   slot.index = id;
   slot.enabled = id >= 0;
   g._alpha = 0;
   if(!slot.enabled)return;
   slot.onRollOver = function()
   {
      _root.hovered = this.index;
      setFocus(this.index);
   };
   slot.onRollOut = function()
   {
      if(focusedGlow == this.index)
      {
         glowTo(g,100);
      }
   };
   slot.onPress = function()
   {
      var at = getTimer();
      this.down = true;
      uxButtonDepth(this,true);
      if(this.closeKey)uxFadePanel(72);
      _root.pressID = this.index;
      _root.feedbackMs = getTimer() - at;
      if(this.travel != undefined)
      {
         this.track();
      }
   };
   slot.onDragOut = function()
   {
      uxButtonDepth(this,false);
      if(this.closeKey)uxFadePanel(100);
      glowTo(g,100);
   };
   slot.onDragOver = function()
   {
      uxButtonDepth(this,true);
      if(this.closeKey)uxFadePanel(72);
      setFocus(this.index);
   };
   slot.onReleaseOutside = function()
   {
      this.down = false;
      uxButtonDepth(this,false);
      if(this.closeKey)uxFadePanel(100);
      glowTo(g,100);
      if(this.travel != undefined)
      {
         this.preview(this.saved);
      }
      delete this.onMouseMove;
   };
   slot.onRelease = function()
   {
      this.down = false;
      uxButtonDepth(this,false);
      if(this.closeKey)uxFadePanel(100);
      if(this.travel != undefined)
      {
         _root.ratio = this.position();
         this.preview(_root.ratio);
      }
      delete this.onMouseMove;
      _root.releaseStamp = getTimer();
      var advance=0;
      if(this.stepLeft!=undefined){
         if(Math.abs(this._xmouse-this.stepLeft)<14)advance=-1;
         if(Math.abs(this._xmouse-this.stepRight)<14)advance=1;
      }
      uxPostClick(this.index,advance);
   };
};
var uxDrawEngravedBevel = bevelKey;
bevelKey = function(c,w,h,active)
{
   var plateName = "skin" + c.getNextHighestDepth();
   uxDrawEngravedBevel(c,w,h,active);
   if(active && c.enabled != false){
      var tone = new Color(c[plateName]);
      tone.setTransform({ra:100,ga:100,ba:100,aa:100,rb:29,gb:23,bb:26,ab:0});
   }
};
setting = function(c, k, id, x, y, w, h, a, b, role)
{
   if(b == null || b == undefined || String(b) == "null")
   {
      b = "";
   }
   var slot = clip(c,"setting" + c.getNextHighestDepth(),x,y);
   if(id < 0){slot.enabled=false;slot._alpha=58;}
   box(slot,0,0,w,h,k == "tab" ? 9982317 : (role == "selected" ? 7881566 : 6898006),role == "cancel" ? 2 : (role == "selectedTab" || role == "selected" ? 48 : 21));
   slot.closeKey = role == "close";
   if(slot.closeKey)slot.onUnload = function(){
      if(this.down && _root.panel.fadeGoal == 72)uxFadePanel(100);
   };
   if(k == "tab" || k == "option" || k == "toggleOn" || k == "toggleOff")
   {
      bevelKey(slot,w,h,role == "selectedTab" || role == "selected");
   }
   var face = slot.bevel == undefined ? slot : slot.bevel;
   if(role == "danger"){
      box(face,2,2,w-4,h-4,0x731E36,18);
      box(face,1,3,3,h-6,0xFF8298,96);
   }
   if(k == "option")
   {
      box(face,0,h - 1,w,1,11701404,26);
   }
   if(role == "confirm")
   {
      line(face,0,0,w,0,12037785,100);
      line(face,0,h - 1,w,h - 1,8485998,100);
      line(face,0,3,w,3,4804169,90);
   }
   if(k == "tab" && role == "selectedTab")
   {
      line(face,5,h - 2,w / 2 - 6,h - 2,15053704,90);
      line(face,w / 2 + 6,h - 2,w - 5,h - 2,15053704,90);
      diamond(face,w / 2,h - 3,3,14537145);
   }
   if(id >= 0)
   {
      var glow = clip(slot,"glow",0,0);
      highlights[id] = glow;
      box(glow,0,0,w,h,10641539,30);
      box(glow,0,0,3,h,16768487,100);
      slot.index = id;
      wire(slot,highlights[id],id);
   }
   if(k == "tab")
   {
      textAt(slot,a,8,(h - 26) / 2,w - 16,19,id >= 0 ? ivory : muted,"center");
      return undefined;
   }
   if(k == "range")
   {
      var parts = b.split("|");
      var fraction = Math.max(0,Math.min(1,Number(parts[1])));
      textAt(slot,a,12,0,w - 126,16,ivory);
      slot.saved = fraction;
      slot.travel = w - 24;
      slot.position = function()
      {
         return Math.max(0,Math.min(1,(this._xmouse - 12) / this.travel));
      };
      slot.preview = function(f)
      {
         var d = this.indicator;
         if(d == undefined)
         {
            d = clip(this,"indicator",0,0);
            box(d,12,h - 11,w - 24,4,6574429,100);
            var gauge = clip(d,"gauge",12,h - 11);
            box(gauge,0,0,w - 24,4,pink,100);
            var knob = clip(d,"knob",0,h - 9);
            diamond(knob,0,0,5,ivory);
         }
         var lo = Number(parts[2]);
         var hi = Number(parts[3]);
         var step = Number(parts[4]);
         var value = parts[0];
         if(step > 0 && hi > lo)
         {
            var v = Math.min(hi,lo + Math.round(f * (hi - lo) / step) * step);
            f = (v - lo) / (hi - lo);
            value = String(Math.round(v * 100) / 100);
         }
         if(d.lastValue != value)
         {
            if(d.valueField == undefined)
            {
               d.valueField = textAt(d,value,w - 108,0,94,16,pink,"right");
            }
            else
            {
               uxReplaceText(d.valueField,value);
            }
            d.lastValue = value;
         }
         d.gauge._xscale = 100 * f;
         d.knob._x = 12 + (w - 24) * f;
      };
      slot.track = function()
      {
         this.preview(this.position());
         this.onMouseMove = function()
         {
            if(this.down)
            {
               this.preview(this.position());
            }
         };
      };
      slot.preview(fraction);
      return undefined;
   }
   if(role == "selected")
   {
      box(face,5,h - 3,w - 10,2,pink,100);
      if(b == ""){
         textAt(slot,a,8,(h - 24) / 2,w - 16,17,ivory,"center");
         return undefined;
      }
   }
   if(role == "toggleOn" || role == "toggleOff")
   {
      var enabledValue = role == "toggleOn";
      var bw = 62;
      var badgeY = (h - 21) / 2;
      box(face,w - bw - 8,badgeY,bw,21,enabledValue ? 0xBE829C : 0x9C798B,100);
      box(face,w - bw - 7,badgeY + 1,bw - 2,19,enabledValue ? 6635856 : 0x493541,100);
      textAt(slot,a,12,(h - 23) / 2,w - bw - 27,17,ivory);
      textAt(slot,b,w - bw - 8,(h - 21) / 2 + 1,bw,15,enabledValue ? 16766686 : ivory,"center");
      return undefined;
   }
   if(String(b).length == 7 && String(b).charAt(0) == "#")
   {
      var chip = clip(slot,"colorChip",w - 31,(h - 18) / 2);
      box(chip,0,0,20,18,13482177,100);
      box(chip,2,2,16,14,Number("0x" + String(b).substr(1)),100);
      textAt(slot,a,12,(h - 23) / 2,w - 154,17,ivory);
      textAt(slot,b,w - 142,(h - 23) / 2,100,16,pink,"right");
      return undefined;
   }
   
   var split = b == "" ? w - 24 : (w > 350 || displayedPage == 6 && w >= 180 ? w * 0.53 : w - 55);
   textAt(slot,a,11,(h - 23) / 2,split,17,ivory);
   if(b != "")
   {
      c.valueField = textAt(slot,b,split + 15,(h - 23) / 2,w - split - 26,16,pink,"right");
   }
};
meter = function(c, id, x, y, w, label, value)
{
   var labelWidth=w*((uxLang=="ja" && id==1 && String(value).length<=14)?0.59:0.46);
   textAt(c,label,x,y,labelWidth,20,ivory);
   textAt(c,value,x + labelWidth,y + 3,w - labelWidth,16,pink,"right");
   ribbon(c,x,y + 39,w,16,2367786,100);
   var fill = clip(c,"meter" + id,x + 8,y + 43);
   meters[id] = fill;
   if(id == 1)
   {
      var parts = String(value).split("/");
      var amount = parseFloat(String(parts[0]).split(" ").join(""));
      var cap = parseFloat(String(parts[1]).split(" ").join(""));
      fill.fromLabel = parts.length == 2 && !isNaN(amount) && cap > 0;
      if(fill.fromLabel)
      {
         setLiquid(amount / cap);
      }
      fill.span = w - 16;
      fill._y -= 1;
      fill.ink = clip(fill,"fluid",0,0);
      fill.onEnterFrame = function()
      {
         if(getTimer() - liquidStart > liquidDuration + 150)
         {
            liquidDraw(this);
            delete this.onEnterFrame;
         }
         else
         {
            liquidDraw(this);
         }
      };
      liquidDraw(fill);
      return undefined;
   }
   box(fill,0,0,w - 16,8,id == 0 ? 12553315 : 11229565,100);
   fill.travel = w - 16 - 42;
   var glint = clip(fill,"glint",0,1);
   var n = 0;
   while(n < 14)
   {
      box(glint,n * 3,0,3,6,16774377,4 + 3 * (7 - Math.abs(7 - n)));
      n++;
   }
   box(fill,0,0,w - 16,2,id == 0 ? 15844245 : 15575755,100);
   var xp = String(value).split("/");
   var need = parseFloat(String(xp[1]).split(" ").join(""));
   var have = parseFloat(String(xp[0]).split(" ").join(""));
   fill.goal = need > 0 ? Math.min(100,Math.max(0,100 * have / need)) : 100;
   fill.since = getTimer();
   fill.from = uxXp == undefined ? 0 : uxXp;
   fill._xscale = fill.from;
   fill.onEnterFrame = function()
   {
      var f = Math.min(1,(getTimer() - this.since) / 520);
      uxXp = this.from + (this.goal - this.from) * f * (2 - f);
      this._xscale = uxXp;
      if(f >= 1)
      {
         delete this.onEnterFrame;
      }
   };
};
var uxNativeText = false;
function uxTranslate(value)
{
   if(value == null || value == undefined)return "";
   var text = String(value);
   if(uxNativeText || uxLang == "sc")return text;
   var exact = labels["_" + text];
   return exact == undefined ? text : exact;
}
var uxFormats={};
function uxFormat(font,pixels,color,align){
   var key=font+"|"+pixels+"|"+color+"|"+align;
   var fmt=uxFormats[key];
   if(fmt==undefined){
      fmt=new TextFormat(font,pixels,color);
      fmt.align=align;
      uxFormats[key]=fmt;
   }
   return fmt;
}
var uxLabelShadow = new flash.filters.DropShadowFilter(1,90,0x2B0E22,0.8,2,2,0.7,1);
function uxText(c, str, x, y, w, h, size, color, align, wrap)
{
   str = uxTranslate(str);
   if(str.length == 0 || w <= 0)
   {
      return undefined;
   }
   var fieldName = "label" + c.getNextHighestDepth();
   c.createTextField(fieldName,c.getNextHighestDepth(),x - 2,y - 2,w + 4,h + 4);
   var f = c[fieldName];
   f.selectable = false;
   f.mouseWheelEnabled = false;
   if(size >= 20 && !wrap)
   {
      f.filters = [uxLabelShadow];
   }
   var embedded = true;
   var i = 0;
   while(i < str.length)
   {
      if(uxGlyph["_" + str.charCodeAt(i)] != 1)
      {
         embedded = false;
         break;
      }
      i++;
   }
   var pixels = Math.round(size * uxFontScale * 10) / 10;
   var font=embedded ? "PSQ Engraved" : "$EverywhereFont";
   var alignment=align == undefined ? "left" : align;
   var fmt=uxFormat(font,pixels,color,alignment);
   f.embedFonts = true;
   f.multiline = wrap;
   f.wordWrap = wrap;
   f.setNewTextFormat(fmt);
   f.text = str;
   if(!wrap && f.textWidth > w)
   {
      fmt = new TextFormat(font,Math.max(pixels * 0.76,pixels * (w - 2) / f.textWidth),color);
      fmt.align=alignment;
      f.setTextFormat(fmt);
      f.setNewTextFormat(fmt);
   }
   if(!wrap && f.textWidth > w)
   {
      var low = 0;
      var high = str.length;
      while(low < high)
      {
         var mid = Math.ceil((low + high) / 2);
         f.text = str.substr(0,mid) + "…";
         if(f.textWidth <= w)
         {
            low = mid;
         }
         else
         {
            high = mid - 1;
         }
      }
      f.text = str.substr(0,low) + "…";
      f.uxOverflow = true;
      var tip = clip(c,"tip" + c.getNextHighestDepth(),x,y);
      box(tip,0,0,w,h,0,0);
      tip.tipText = str;
      tip.useHandCursor = false;
      if(c.index != undefined)
      {
         c.uxTip = str;
         tip.removeMovieClip();
      }
      else
      {
         tip.onRollOver = function()
         {
            uxShowTip(this.tipText);
         };
         tip.onRollOut = function()
         {
            uxHideTip();
         };
      }
   }
   return f;
}
// Keep the hit rectangle fixed. Only the highlight and one pixel of button
// travel animate. A release is dispatched immediately at any frame rate.
function uxButtonDepth(slot,down)
{
   var light=highlights[slot.index];
   if(light==undefined)return;
   if(light.restY == undefined)light.restY=light._y;
   light._y = light.restY + (down ? 1 : 0);
   glowTo(light,down ? 92 : (light.uxPointer ? 55 : 0));
}
function uxFadePanel(goal)
{
   if(_root.sgMotion == 0)return;
   var p=_root.panel;
   p.fadeFrom=p._alpha;
   p.fadeGoal=goal;
   p.fadeStart=getTimer();
   p.onEnterFrame=function(){
      var left=Math.max(0,1-(getTimer()-this.fadeStart)/100);
      this._alpha=this.fadeGoal+(this.fadeFrom-this.fadeGoal)*left*left;
      if(left==0)delete this.onEnterFrame;
   };
}
function uxHideTip()
{
   if(_root.uxHint != undefined)
   {
      _root.uxHint.removeMovieClip();
   }
}
function uxShowTip(str)
{
   if(_root.sgTips == 0)return;
   uxHideTip();
   var c = clip(_root,"uxHint",0,0);
   c._alpha=0;
   c.since=getTimer();
   c.onEnterFrame=function(){
      this._alpha=100*Math.max(0,Math.min(1,(getTimer()-this.since-240)/95));
      if(this._alpha>=100)delete this.onEnterFrame;
   };
   c._xscale = panel._xscale; c._x = panel._x;
   c._yscale = panel._yscale; c._y = panel._y;
   var w = 850 * layoutX;
   box(c,212 * layoutX,607 * layoutY,w,50,2167582,98);
   uxText(c,str,220 * layoutX,611 * layoutY,w - 16,45,16,ivory,"left",true);
}
var engravedTitleText = textAt;
textAt = function(c, str, x, y, w, size, color, align)
{
   return uxText(c,str,x,y,w,Math.ceil(size * 1.65),size,color,align,false);
};
footer = function()
{
   if(panel == undefined)
   {
      return undefined;
   }
   if(panel.hint != undefined)
   {
      panel.hint.removeMovieClip();
   }
   var hint = panel.createEmptyMovieClip("hint",40000);
   hint._x = 54 * layoutX;
   hint._y = 673 * layoutY;
   textAt(hint,controller ? uxPad : uxKeys,0,0,1160 * layoutX,14,muted);
};
function uxScroll(c, id, x, y, w, h, value, max)
{
   var rail = clip(c,"scroll" + id,x - 3,y);
   box(rail,0,0,w + 6,h,3679023,80);
   var thumb = clip(rail,"thumb",2,0);
   var len = Math.max(22,h * 9 / (9 + max));
   box(thumb,0,0,w + 2,len,12220556,95);
   thumb._y = (h - len) * value / max;
   if(id < 0){rail._alpha=58;rail.enabled=false;return;}
   rail.drag = function()
   {
      var p = Math.max(0,Math.min(1,(this._ymouse - len / 2) / (h - len)));
      thumb._y = p * (h - len);
      _root.scrollRatio = p;
   };
   rail.onPress = function()
   {
      this.drag();
      this.onMouseMove = this.drag;
   };
   rail.onRelease = rail.onReleaseOutside = function()
   {
      this.drag();
      delete this.onMouseMove;
      uxPostClick(id);
      _root.releaseStamp = getTimer();
   };
}
var uxFocus = -1;
var uxFocusRects = [];
function uxPositionFocus()
{
   var ring = panel.focusRing;
   var bounds = uxFocusRects[uxFocus];
   if(ring == undefined)return;
   ring._visible = bounds != undefined;
   if(bounds == undefined)return;
   ring._x = bounds.x + (bounds.drawer ? panel.drawer._x : 0);
   ring._y = bounds.y + (bounds.list ? panel.drawer.list._y : 0);
   if(ring.span == bounds.w && ring.heightPx == bounds.h)return;
   ring.span = bounds.w;
   ring.heightPx = bounds.h;
   ring.clear();
   ring.lineStyle(1.5,0xFFD5E8,95);
   ring.moveTo(1,1);
   ring.lineTo(bounds.w-1,1);
   ring.lineTo(bounds.w-1,bounds.h-1);
   ring.lineTo(1,bounds.h-1);
   ring.lineTo(1,1);
   ring.lineStyle();
}
setFocus = function(id)
{
   uxFocus = id;
   uxPositionFocus();
};
var uxPointerWire = wire;
wire = function(slot,g,id)
{
   uxPointerWire(slot,g,id);
   if(id < 0)return;
   slot.onRollOver = function()
   {
      g.uxPointer = true;
      _root.hovered = this.index;
      glowTo(g,55);
      if(this.uxTip != undefined)uxShowTip(this.uxTip);
   };
   slot.onRollOut = function()
   {
      g.uxPointer = false;
      glowTo(g,0);
      uxHideTip();
   };
};
function psqPotionMeter(c, x, y, w, h, value)
{
   var slot = clip(c,"potionTube" + c.getNextHighestDepth(),x,y);
   material(slot,"psqAlchemy_meter",0,0,w,h);
   var f = Math.max(0,Math.min(1,Number(value)));
   if(f > 0)
   {
      var inside = h * 0.81 * f;
      var top = h * 0.11;
      box(slot,w * 0.345,top,w * 0.29,inside,10558816,90);
      box(slot,w * 0.38,top,w * 0.21,inside,15026081,62);
      box(slot,w * 0.41,top,w * 0.06,inside,16095690,37);
      line(slot,w * 0.345,top + inside,w * 0.635,top + inside,16164817,78);
   }
}
function psqPotionButton(c, id, x, y, w, h, label, value, enabled)
{
   if(value == undefined || value == null || String(value) == "null")
   {
      value = "";
   }
   var slot = clip(c,"potionButton" + c.getNextHighestDepth(),x,y);
   material(slot,enabled ? "psqAlchemy_normal" : "psqAlchemy_disabled",0,0,w,h);
   if(enabled && id >= 0)
   {
      var glow = clip(slot,"glow",0,0);
      material(glow,"psqAlchemy_focus",0,0,w,h);
      highlights[id] = glow;
      wire(slot,glow,id);
   }
   var caption = clip(slot,"caption",0,0);
   var hasValue = value != "";
   var color = enabled ? ivory : muted;
   textAt(caption,label,hasValue ? 13 : 4,(h - 23) / 2,hasValue ? w - 83 : w - 8,17,color,hasValue ? "left" : "center");
   if(hasValue)
   {
      textAt(caption,value,w - 73,(h - 23) / 2,60,16,enabled ? pink : muted,"right");
   }
}
widths[21855] = 48;
widths[26009] = 48;
widths[28322] = 48;
widths[32972] = 48;
widths[35258] = 48;
widths[35373] = 48;
widths[38283] = 48;
widths[39046] = 48;

var psqHeadings = {};
psqHeadings["10級·魅魔女神"] = "psqHeading0";
psqHeadings["9級·魅魔女帝"] = "psqHeading1";
psqHeadings["Absorb dragon souls"] = "psqHeading2";
psqHeadings["Not Yet a Succubus"] = "psqHeading3";
psqHeadings["Rank 1 · Novice Succubus"] = "psqHeading4";
psqHeadings["Rank 10 · Succubus Goddess"] = "psqHeading5";
psqHeadings["Rank 2 · Lesser Succubus"] = "psqHeading6";
psqHeadings["Rank 3 · Junior Succubus"] = "psqHeading7";
psqHeadings["Rank 4 · Adept Succubus"] = "psqHeading8";
psqHeadings["Rank 5 · Greater Succubus"] = "psqHeading9";
psqHeadings["Rank 6 · Succubus Noble"] = "psqHeading10";
psqHeadings["Rank 7 · Succubus Princess"] = "psqHeading11";
psqHeadings["Rank 8 · Succubus Queen"] = "psqHeading12";
psqHeadings["Rank 9 · Succubus Empress"] = "psqHeading13";
psqHeadings["Succubus Panel"] = "psqHeading14";
psqHeadings.サキュバスパネル = "psqHeading15";
psqHeadings.サキュバス未覚醒 = "psqHeading16";
psqHeadings.ドラゴンソウル吸収 = "psqHeading17";
psqHeadings["ランク10・サキュバスの女神"] = "psqHeading18";
psqHeadings["ランク1・初級サキュバス"] = "psqHeading19";
psqHeadings["ランク2・下級サキュバス"] = "psqHeading20";
psqHeadings["ランク3・準中級サキュバス"] = "psqHeading21";
psqHeadings["ランク4・中級サキュバス"] = "psqHeading22";
psqHeadings["ランク5・上級サキュバス"] = "psqHeading23";
psqHeadings["ランク6・サキュバス貴族"] = "psqHeading24";
psqHeadings["ランク7・サキュバスの姫君"] = "psqHeading25";
psqHeadings["ランク8・サキュバスの女王"] = "psqHeading26";
psqHeadings["ランク9・サキュバスの女帝"] = "psqHeading27";
psqHeadings.下等魅魔 = "psqHeading28";
psqHeadings.中等魅魔 = "psqHeading29";
psqHeadings.初级魅魔 = "psqHeading30";
psqHeadings.吸收龍魂 = "psqHeading31";
psqHeadings.吸收龙魂 = "psqHeading32";
psqHeadings.尚未成为魅魔 = "psqHeading33";
psqHeadings.尚未成為魅魔 = "psqHeading34";
psqHeadings.次等魅魔 = "psqHeading35";
psqHeadings["等級：1 初級魅魔"] = "psqHeading36";
psqHeadings["等級：2 下等魅魔"] = "psqHeading37";
psqHeadings["等級：3 次等魅魔"] = "psqHeading38";
psqHeadings["等級：4 中等魅魔"] = "psqHeading39";
psqHeadings["等級：5 高等魅魔"] = "psqHeading40";
psqHeadings["等級：6 魅魔貴族"] = "psqHeading41";
psqHeadings["等級：7 魅魔公主"] = "psqHeading42";
psqHeadings["等級：8 魅魔皇后"] = "psqHeading43";
psqHeadings.高等魅魔 = "psqHeading44";
psqHeadings.魅魔公主 = "psqHeading45";
psqHeadings.魅魔女帝 = "psqHeading46";
psqHeadings.魅魔女神 = "psqHeading47";
psqHeadings.魅魔皇后 = "psqHeading48";
psqHeadings.魅魔贵族 = "psqHeading49";
psqHeadings.魅魔面板 = "psqHeading50";
var psqTypeset = uxText;
uxText = function(c, str, x, y, w, h, size, color, align, wrap)
{
   var points = size;
   if(size >= 13 && size <= 15)
   {
      points = 15;
   }
   else if(size >= 16 && size <= 18)
   {
      points = 17;
   }
   else if(size >= 19 && size <= 21)
   {
      points = 20;
   }
   else if(size >= 32 && size <= 35)
   {
      points = 32;
   }
   return psqTypeset(c,str,x,y,w,h,points,color,align,wrap);
};
engravedTitleText = function(c, str, x, y, w, size, color, align)
{
   var symbol = psqHeadings[str];
   if(symbol != undefined)
   {
      var title = c.attachMovie(symbol,"masthead",c.getNextHighestDepth());
      if(title != undefined)
      {
         var scale = Math.min(100 * size / 96,100 * w / title._width);
         title._xscale = title._yscale = scale;
         title._x = align == "center" ? x + (w - title._width) / 2 : x;
         title._y = y + (43 - title._height) / 2;
         return undefined;
      }
   }
   uxText(c,str,x,y,w,Math.ceil(size * 1.65),size,color,align,false);
};
glowTo = function(g, to)
{
   if(g == undefined)
   {
      return undefined;
   }
   if(g.goal == to && g.onEnterFrame != undefined)
   {
      return undefined;
   }
   g.goal = to;
   if(g._alpha == to)
   {
      delete g.onEnterFrame;
      return undefined;
   }
   g.fromAlpha = g._alpha;
   g.since = getTimer();
   g.onEnterFrame = function()
   {
      var t = Math.min(1,(getTimer() - this.since) / 85);
      var left = 1 - t;
      this._alpha = this.goal + (this.fromAlpha - this.goal) * left * left * left;
      if(t >= 1)
      {
         delete this.onEnterFrame;
      }
   };
};
var psqFluids = {};
function psqLevel(s, now)
{
   if(!(s.duration>0))return s.goal;
   var t = Math.min(1,Math.max(0,(now - s.start) / s.duration));
   if(t == 1)
   {
      return s.goal;
   }
   return s.from + (s.goal - s.from) * t * (2 - t);
}
function psqAimLiquid(s, value)
{
   var now = getTimer();
   var v = Math.max(0,Math.min(1,isNaN(value) ? 0 : value));
   if(s.goal == undefined)
   {
      s.from = v;
      s.goal = v;
      s.start = now;
      s.duration = 1;
   }
   else if(s.goal != v)
   {
      s.from = psqLevel(s,now);
      s.goal = v;
      s.start = now;
      s.duration = 180 + 280 * Math.abs(v - s.from);
   }
}
function psqGlassLiquid(c, key, w, h, value)
{
   var s = psqFluids[key];
   if(s == undefined)
   {
      s = {};
      psqFluids[key] = s;
   }
   psqAimLiquid(s,value);
   s.clip = c;
   c.state = s;
   c.span = w;
   c.depthPx = h;
   c.vertical = key == "tube";
   c.lastPaint = -1000;
   c.ink = clip(c,"liquid",0,0);
   c.onEnterFrame = psqDrawLiquid;
   c.onEnterFrame();
}
function psqDrawLiquid()
{
   var s = this.state;
   var now = getTimer();
   if(_root.sgMotion == 0)s.duration=0;
   var moving = now < s.start + s.duration;
   if(!moving)delete this.onEnterFrame;
   this.lastPaint = now;
   var f = psqLevel(s,now);
   this.shown = f;
   var d = this.ink;
   d.clear();
   if(f <= 0)
   {
      if(!moving)
      {
         delete this.onEnterFrame;
      }
      return undefined;
   }
   var w = this.span;
   var h = this.depthPx;
   var t = now * 0.001;
   if(this.vertical)
   {
      var y = h * (1 - f);
      var amp = Math.min(1.6,y * 0.45,(h - y) * 0.45);
      var a = y + amp * Math.sin(t * 2.6);
      var b = y + amp * Math.sin(t * 2.6 + 2.15);
      var mid = y + amp * (0.6 + 0.35 * Math.cos(t * 2));
      d.beginGradientFill("linear",[6623285,12068195,15293594,12004973,6688311],[99,98,97,98,100],[0,50,111,180,255],{matrixType:"box",x:0,y:0,w:w,h:h,r:0});
      d.moveTo(0,h);
      d.lineTo(0,a);
      d.curveTo(w * 0.24,mid,w * 0.52,y);
      d.curveTo(w * 0.83,y - amp * 0.62,w,b);
      d.lineTo(w,h);
      d.lineTo(0,h);
      d.endFill();
      d.lineStyle(0.8,16759509,85);
      d.moveTo(0,a);
      d.curveTo(w * 0.24,mid,w * 0.52,y);
      d.curveTo(w * 0.83,y - amp * 0.62,w,b);
      d.lineStyle();
      var depth = h - y;
      if(depth > 7)
      {
         var i = 0;
         while(i < 4)
         {
            var path = depth - 6;
            var cy = h - 3 - (t * (9 + i * 2) + i * 39) % path;
            var cx = w * (0.19 + i * 0.18) + Math.sin(t * 1.3 + i) * w * 0.055;
            var radius = 0.65 + i % 3 * 0.28;
            d.beginFill(16762074,20 + 14 * Math.sin((h - cy) * Math.PI / path));
            d.moveTo(cx - radius,cy);
            d.curveTo(cx,cy - 2 * radius,cx + radius,cy);
            d.curveTo(cx,cy + 2 * radius,cx - radius,cy);
            d.endFill();
            i++;
         }
      }
   }
   else
   {
      var span = w * f;
      var end = Math.min(3,span * 0.22,(w - span) * 0.45);
      var face = span - end;
      var steps = Math.max(1,Math.ceil(face / 13));
      if(this.wave == undefined)
      {
         this.wave = [];
      }
      var ys = this.wave;
      var n = 0;
      while(n <= steps)
      {
         var x = face * n / steps;
         ys[n] = 1.45 + 0.64 * Math.sin(x / 21 - t * 2.35) + 0.32 * Math.sin(x / 9 + t * 1.55);
         n++;
      }
      d.beginGradientFill("linear",[16756430,14901145,11415913,7806539,12736387],[100,100,100,100,100],[0,58,135,217,255],{matrixType:"box",x:0,y:0,w:w,h:h,r:1.5708});
      d.moveTo(0,h);
      n = 0;
      while(n <= steps)
      {
         d.lineTo(face * n / steps,ys[n]);
         n++;
      }
      d.curveTo(span,ys[steps] + 0.5,span,h * 0.55);
      d.curveTo(span,h,face,h);
      d.lineTo(0,h);
      d.endFill();
      d.lineStyle(0.7,16764124,78);
      d.moveTo(0,ys[0]);
      n = 1;
      while(n <= steps)
      {
         d.lineTo(face * n / steps,ys[n]);
         n++;
      }
      if(end > 0.3)
      {
         d.curveTo(span,ys[steps] + 0.5,span,h * 0.55);
      }
      if(face > 12)
      {
         d.lineStyle(0.8,16757715,30);
         var k = 0;
         while(k < 3)
         {
            var start = (t * (11 + k * 2) + k * 107) % (w + 28) - 24;
            var left = Math.max(0,start);
            var right = Math.min(face,start + 22);
            if(right > left)
            {
               var cy = h * 0.59 + k * 0.48;
               d.moveTo(left,cy);
               d.curveTo((left + right) / 2,cy - 0.75,right,cy);
            }
            k++;
         }
      }
   }
}
var psqOldMeter = meter;
meter = function(c, id, x, y, w, label, value)
{
   if(id != 0)
   {
      psqOldMeter(c,id,x,y,w,label,value);
      return undefined;
   }
   textAt(c,label,x,y,w * 0.46,20,ivory);
   textAt(c,value,x + w * 0.46,y + 3,w * 0.54,16,pink,"right");
   ribbon(c,x,y + 39,w,16,2367786,100);
   var fill = clip(c,"meter0",x + 8,y + 42);
   meters[0] = fill;
   var words = String(value).split(" ").join("").split(",").join("");
   var pair = words.split("/");
   var limit = Number(pair[1]);
   var ratio = pair.length == 2 && limit > 0 ? Number(pair[0]) / limit : (words.indexOf("·") >= 0 ? 1 : 0);
   fill.fromLabel = pair.length == 2 || words.indexOf("·") >= 0;
   psqGlassLiquid(fill,"xp",w - 16,10,ratio);
};
var psqOldSetMeters = setMeters;
setMeters = function(xp, energy, phaseXP, phaseEnergy)
{
   var xpClip = meters[0];
   meters[0] = undefined;
   psqOldSetMeters(xp,energy,phaseXP,phaseEnergy);
   meters[0] = xpClip;
   if(xpClip.state != undefined && !xpClip.fromLabel && !isNaN(xp))
   {
      psqAimLiquid(xpClip.state,xp);
      xpClip.onEnterFrame = psqDrawLiquid;
   }
};
psqPotionMeter = function(c, x, y, w, h, value)
{
   var slot = clip(c,"potionTube" + c.getNextHighestDepth(),x,y);
   var glass = material(slot,"psqAlchemy_meter",0,0,w,h);
   var well = clip(slot,"well",w*87/233,h*79/690);
   var iw = w*64/233;
   var ih = h*550/690;
   box(well,0,0,iw,ih,0x250E22,96);
   psqGlassLiquid(well,"tube",iw,ih,Math.min(1,Math.max(0,Number(value))));
   var shine=clip(slot,"shine",well._x,well._y);
   box(shine,iw*0.17,0,iw*0.14,ih,0xFFE9EE,17);
   box(shine,iw*0.87,0,iw*0.12,ih,0xFFBDD9,15);
   var maskLayer = clip(slot,"window",well._x,well._y);
   box(maskLayer,0,0,iw,ih,0xFFFFFF,100);
   well.setMask(maskLayer);
};
var psqPresentWithMeters = present;
present = function(ops, focus, page, aspect, roles)
{
   psqPresentWithMeters(ops,focus,page,aspect,roles);
   for(var key in psqFluids)
   {
      var s = psqFluids[key];
      if(s.clip.state != s || s.clip._parent == undefined)
      {
         delete psqFluids[key];
      }
   }
};

spellTile = function(c, id, x, y, w, h, style, label)
{
   var parts = style.split("|");
   var glyph = parts[0];
   var mode = parts[1];
   var active = parts[2] == "active";
   var node = label != null && label != undefined && String(label) != "null" && label != "";
   var slot = clip(c,"spell" + c.getNextHighestDepth(),x,y);
   var cx = w / 2;
   var cy = node ? 20 * layoutY : h / 2;
   var r = node ? Math.min(h * 0.288,w * 0.36) : Math.min(w,h) * 0.43;
   box(slot,0,0,w,h,3417651,1);
   if(glyph != "book")
   {
      spellFrame(slot,cx,cy,r,active,id < 0 && mode == "locked");
   }
   if(glyph == "book")
   {
      iconShadow(slot,cx,cy + 9,r + 1,0.6,65);
   }
   var scale = glyph == "book" ? Math.min(w,h) / 44 : (r - 3) / 20;
   spellGlyph(slot,glyph,cx,cy,scale,id < 0 && mode == "locked");
   if(node)
   {
      var lx = cx + r - 3;
      var ly = cy - r + 4;
      if(mode == "known" || mode == "locked")
      {
         var badgeSpan = Math.max(13 * layoutY,r * 0.8);
         oct(slot,lx,ly,badgeSpan * 0.55,2759204);
         material(slot,"psqSpellGem" + mode,lx - badgeSpan / 2,ly - badgeSpan / 2,badgeSpan,badgeSpan);
      }
      var captionWidth = Math.min(w-6,Math.max(128, String(label).length*8.5) * layoutX);
      box(slot,(w - captionWidth) / 2,h - 21 * layoutY,captionWidth,20 * layoutY,2563625,88);
      textAt(slot,label,3,h - 21 * layoutY,w - 6,15,id < 0 && mode == "locked" ? muted : ivory,"center");
   }
   if(id >= 0)
   {
      var focus = clip(slot,"glow",0,0);
      var fy = node ? h - 1.5 : (glyph == "book" ? h - 4 : cy + r + 4);
      line(focus,cx - r,fy,cx + r,fy,15318696,90);
      focus._alpha = 0;
      highlights[id] = focus;
      wire(slot,focus,id);
      if(active && node){
         var spark=clip(slot,"selectionLight",cx,fy);
         box(spark,-r*0.48,0,r*0.96,1,0xFFBCDB,80);
         spark.since=getTimer();
         spark.onEnterFrame=function(){
            if(_root.sgMotion==0 || _root.sgGlint==0){this._alpha=72;return;}
            this._alpha=70+20*Math.cos((getTimer()-this.since)*0.004);
         };
      }
   }
};

// ---------------------------------------------------------------------------
// v0.5 design layer (Claude). Keyboard + mouse only; controller visuals untouched.
// Same art: only tint, glow, vector marks and text colour are added.
// See PSQ-Claude-review/DESIGN-PLAN-v0.5.md for the item numbers in comments.
// ---------------------------------------------------------------------------
var d5Rose = 0xFF8FB0;
var d5Gold = 0xE8CBA3;
var d5Faint = 0x8C7480;
var d5Bad = 0xF07C95;
var d5TabIdle = 0xD3B9C1;
var d5TabGlow = new flash.filters.GlowFilter(0xFF6F9C,0.42,14,14,1.6,2,false,false);
var d5RingGlow = new flash.filters.GlowFilter(0xFF8FB0,0.62,9,9,2.2,2,false,false);
var d5KnownGlow = new flash.filters.GlowFilter(0xFFB3C6,0.55,8,8,1.4,2,false,false);
var d5Arrows = {};
d5Arrows["方向键"] = 1;
d5Arrows["方向鍵"] = 1;
d5Arrows["矢印"] = 1;
d5Arrows["方向キー"] = 1;
d5Arrows["방향키"] = 1;
d5Arrows.Arrows = 1;
d5Arrows["D-pad"] = 1;

function d5Fields(mc)
{
   var out = [];
   for(var n in mc)
   {
      if(mc[n] instanceof TextField)out.push(mc[n]);
   }
   return out;
}
function d5Trim(s)
{
   var a = 0;
   var b = s.length;
   while(a < b && (s.charAt(a) == " " || s.charAt(a) == "　"))a++;
   while(b > a && (s.charAt(b - 1) == " " || s.charAt(b - 1) == "　"))b--;
   return s.substring(a,b);
}
function d5Digits(s)
{
   if(!s.length)return false;
   for(var i=0;i<s.length;i++)
   {
      var c = s.charCodeAt(i);
      if(c < 48 || c > 57)return false;
   }
   return true;
}
// 113346 -> 113,346 (runs of 5+ digits only, so years/IDs under 10000 stay put).
function d5Group(s)
{
   if(!d5Digits(s) || s.length < 5)return s;
   var out = "";
   var n = 0;
   for(var i=s.length - 1;i>=0;i--)
   {
      out = s.charAt(i) + out;
      n++;
      if(n % 3 == 0 && i > 0)out = "," + out;
   }
   return out;
}
// "113346 / 200000" -> "113,346 / 200,000"; anything else unchanged.
function d5Number(text)
{
   var s = String(text);
   var parts = s.split(" / ");
   if(parts.length == 2 && d5Digits(parts[0]) && d5Digits(parts[1]))return d5Group(parts[0]) + " / " + d5Group(parts[1]);
   return d5Group(s);
}
function d5IsZero(text)
{
   var s = String(text);
   return s == "0" || s == "+0" || s == "0%" || s == "+0%";
}
// Plan 9: dim zero values, group long numbers. Plan 14: requirement rows show met / unmet.
function d5StyleValue(field, value, page)
{
   if(field == undefined)return;
   var s = String(value);
   var grouped = d5Number(s);
   if(grouped != s && field.text == s)
   {
      field.text = grouped;
      if(field.textWidth > field._width - 4)field.text = s;
   }
   var parts = s.split(" / ");
   if(page == 5 && parts.length == 2 && d5Digits(parts[0]) && d5Digits(parts[1]))
   {
      field.textColor = Number(parts[0]) >= Number(parts[1]) ? d5Gold : d5Bad;
   }
   else
   {
      field.textColor = d5IsZero(s) ? d5Faint : pink;
   }
}
var d5Present = present;
present = function(ops, focus, page, aspect, roles)
{
   d5Present(ops,focus,page,aspect,roles);
   for(var i=0;i<uxRowCells.length;i++)
   {
      var cell = uxRowCells[i];
      if(cell == undefined)continue;
      if(cell.kind == "row")d5StyleValue(cell.mc.valueField,cell.b,page);
      else if(cell.kind == "meter")
      {
         var fs = d5Fields(cell.mc);
         for(var j=0;j<fs.length;j++)
         {
            if(fs[j].text == String(cell.b))d5StyleValue(fs[j],cell.b,page);
         }
      }
   }
};

// Round 3: shared art helpers. Cut-corner outline, as bevelKey uses.
var d5LampGlow = new flash.filters.GlowFilter(0xFFC98A,0.8,7,7,2,2,false,false);
var d5ThumbGlow = new flash.filters.GlowFilter(0xFF8FB0,0.7,8,8,1.8,2,false,false);
var d5Rails = {};
var d5LitRail;
function d5Cut(g, x, y, w, h, r)
{
   g.moveTo(x + r,y);
   g.lineTo(x + w - r,y);
   g.lineTo(x + w,y + r);
   g.lineTo(x + w,y + h - r);
   g.lineTo(x + w - r,y + h);
   g.lineTo(x + r,y + h);
   g.lineTo(x,y + h - r);
   g.lineTo(x,y + r);
   g.lineTo(x + r,y);
}
// Sunken slate groove: dark fill, shadowed top-left rim, lit bottom-right rim (the inverse of bevelKey).
function d5Groove(g, x, y, w, h, r)
{
   g.beginFill(0x170E13,100);
   d5Cut(g,x,y,w,h,r);
   g.endFill();
   g.lineStyle(1,0x080507,100);
   g.moveTo(x,y + h - r);
   g.lineTo(x,y + r);
   g.lineTo(x + r,y);
   g.lineTo(x + w - r,y);
   g.lineStyle(1,0x7E5A69,80);
   g.lineTo(x + w,y + r);
   g.lineTo(x + w,y + h - r);
   g.lineTo(x + w - r,y + h);
   g.lineTo(x + r,y + h);
   g.lineTo(x,y + h - r);
   g.lineStyle();
}

// Round 3: on/off switch. "On" is a lit enamel plate with a gold lamp; "Off" is a sunken groove with an unlit lamp.
function d5Switch(slot, w, h, on, text)
{
   var sw = clip(slot,"d5Switch",w - 70,Math.round((h - 20) / 2));
   if(on)bevelKey(sw,62,20,true);
   else d5Groove(sw,0,0,62,20,4);
   var lamp = clip(sw,"lamp",11,10);
   diamond(lamp,0,0,3.5,on ? 0xF6D79A : 0x5E4652);
   if(on)lamp.filters = [d5LampGlow];
   textAt(sw,text,18,0,42,15,on ? 0xFFF3E8 : 0xB79AA7,"center");
}

// Round 3: scroll bar. Sunken groove with gold end diamonds; rose-metal thumb with grip lines. Same hit area and drag logic.
uxScroll = function(c, id, x, y, w, h, value, max)
{
   var rail = clip(c,"scroll" + id,x - 3,y);
   box(rail,0,0,w + 6,h,0x000000,0);
   var gw = w;
   d5Groove(rail,3,0,gw,h,3);
   diamond(rail,3 + gw / 2,0,3,d5Gold);
   diamond(rail,3 + gw / 2,h,3,d5Gold);
   var len = Math.max(22,h * 9 / (9 + max));
   var tw = w + 2;
   var thumb = clip(rail,"thumb",2,0);
   var plate = material(thumb,"roseMetal",0,0,tw,len);
   var edge = clip(thumb,"cutEdge",0,0);
   edge.beginFill(0,100);
   d5Cut(edge,0,0,tw,len,3);
   edge.endFill();
   plate.setMask(edge);
   var rim = clip(thumb,"rim",0,0);
   rim.lineStyle(1,0xB57A90,90);
   rim.moveTo(0,len - 3);
   rim.lineTo(0,3);
   rim.lineTo(3,0);
   rim.lineTo(tw - 3,0);
   rim.lineStyle(1,0x5B3645,96);
   rim.lineTo(tw,3);
   rim.lineTo(tw,len - 3);
   rim.lineTo(tw - 3,len - 1);
   rim.lineTo(3,len - 1);
   rim.lineTo(0,len - 3);
   rim.lineStyle();
   var mid = len / 2;
   for(var g = -1;g <= 1;g++)
   {
      line(rim,3,mid + g * 4,tw - 3,mid + g * 4,0x2A161E,90);
      line(rim,3,mid + g * 4 + 1,tw - 3,mid + g * 4 + 1,0xD9A9B8,55);
   }
   thumb._y = max > 0 ? (h - len) * value / max : 0;
   if(id < 0){rail._alpha=58;rail.enabled=false;return;}
   rail.lit = function(on)
   {
      var tone = new Color(plate);
      tone.setTransform({ra:100,ga:100,ba:100,aa:100,rb:on ? 30 : 0,gb:on ? 22 : 0,bb:on ? 26 : 0,ab:0});
      thumb.filters = on ? [d5ThumbGlow] : [];
   };
   rail.drag = function()
   {
      var p = Math.max(0,Math.min(1,(this._ymouse - len / 2) / (h - len)));
      thumb._y = p * (h - len);
      _root.scrollRatio = p;
   };
   d5Rails[id] = rail;
   rail.onRollOver = function(){this.lit(true);};
   rail.onRollOut = function(){if(!this.onMouseMove && !this.focusLit)this.lit(false);};
   rail.onPress = function()
   {
      this.lit(true);
      this.drag();
      this.onMouseMove = this.drag;
   };
   rail.onRelease = rail.onReleaseOutside = function()
   {
      this.drag();
      delete this.onMouseMove;
      this.lit(this.focusLit || this.hitTest(_root._xmouse,_root._ymouse,false));
      uxPostClick(id);
      _root.releaseStamp = getTimer();
   };
};

// Round 3: purchase confirmation on the same leather card as the growth / cauldron panels.
purchaseSheet = function(c, x, y, w, h, n)
{
   var shade = clip(c,"purchaseDim",0,0);
   box(shade,0,0,1280 * layoutX,720 * layoutY,1117205,86);
   shade.onRelease = function()
   {
   };
   shade.useHandCursor = false;
   box(shade,x + 4,y + 6,w,h,854544,85);
   growthCard(shade,x,y,w,h);
   box(shade,x + 14 * layoutX,y + 14 * layoutY,w - 28 * layoutX,h - 28 * layoutY,0x140B10,38);
   line(shade,x + 37 * layoutX,y + 204 * layoutY,x + w - 37 * layoutX,y + 204 * layoutY,8674672,72);
   diamond(shade,x + w / 2,y + 204 * layoutY,3,d5Gold);
   sigil(shade,n,x + 47 * layoutX,y + 39 * layoutY,1);
};

// Round 3: mouse wheel. Native reads and clears _root.uxWheel each frame (negative = up), so every list scrolls under the wheel.
var d5Wheel = {};
d5Wheel.onMouseWheel = function(delta)
{
   if(!delta)return;
   _root.sgWheelSeen=1;
   var step=delta>0?-1:1;
   var target=scarletTarget();
   var mode=Number(_root.sgWheelMode);
   var now=getTimer();
   var br=uxFocusRects[target].bodyRail;
   if(uxFocusRects[target].range!=undefined && (mode==2 || ((mode==0 || isNaN(mode)) && Math.abs(delta)<1))){
      var amount=mode==2 ? Math.min(1,Math.abs(delta))*0.5 : Math.abs(delta);
      if(this.lastTarget!=target || this.lastStep!=step || this.lastMode!=mode || now-this.lastTime>260)this.partial=0;
      this.lastTime=now;this.lastTarget=target;this.lastStep=step;this.lastMode=mode;
      this.partial+=amount;
      if(this.partial<0.9999)return;
      this.partial=Math.max(0,this.partial-1);
   }else{this.partial=0;this.lastTarget=-1;}
   if(br!=undefined && !_root.sgWheelNative){
      if(!br.down && br.enabled!=false)br.nudge(-step);
      return;
   }
   _root.uxWheel=(_root.uxWheel==undefined?0:_root.uxWheel)+step;
};
Mouse.addListener(d5Wheel);

// Plan 1 + 21: brighter selected tab, softer idle tabs, drawn +/- on slider steppers.
var d5Setting = setting;
setting = function(c, k, id, x, y, w, h, a, b, role)
{
   var depth = c.getNextHighestDepth();
   if(role == "toggleOn" || role == "toggleOff")
   {
      d5Setting(c,k,id,x,y,w,h,a,"",undefined);
      var ts = c["setting" + depth];
      if(ts == undefined)return undefined;
      var lf = d5Fields(ts);
      for(var q=0;q<lf.length;q++)lf[q]._width = Math.max(20,w - 90);
      d5Switch(ts,w,h,role == "toggleOn",b);
      return undefined;
   }
   d5Setting(c,k,id,x,y,w,h,a,b,role);
   var slot = c["setting" + depth];
   if(slot == undefined)return undefined;
   if(k == "tab")
   {
      var tf = d5Fields(slot);
      if(role == "selectedTab")
      {
         slot.filters = [d5TabGlow];
         var tone = new Color(slot);
         tone.setTransform({ra:100,ga:100,ba:100,aa:100,rb:30,gb:12,bb:18,ab:0});
         for(var i=0;i<tf.length;i++)tf[i].textColor = 0xFFFFFF;
         line(slot,10,h - 1,w - 10,h - 1,0xFFC6D3,70);
      }
      else if(id >= 0)
      {
         for(var j=0;j<tf.length;j++)tf[j].textColor = d5TabIdle;
      }
      return undefined;
   }
   // Plan 21: default-value tick (6th "|" field, a 0..1 fraction, sent by native v0.5+).
   if(k == "range")
   {
      var rp = String(b).split("|");
      var df = Number(rp[5]);
      if(rp.length > 5 && !isNaN(df) && df >= 0 && df <= 1)
      {
         var mark = clip(slot,"d5Default",12 + (w - 24) * df,h - 9);
         box(mark,-1,-7,2,11,d5Gold,95);
         diamond(mark,0,-8,2.5,d5Gold);
         if(slot.indicator != undefined)mark.swapDepths(slot.indicator);
      }
      return undefined;
   }
   var sign = String(a);
   if(k == "option" && w <= 40 && (b == undefined || b == null || String(b) == "" || String(b) == "null") &&
      (sign == "−" || sign == "-" || sign == "＋" || sign == "+"))
   {
      var fs = d5Fields(slot);
      for(var n=0;n<fs.length;n++)fs[n]._visible = false;
      var mark = clip(slot,"d5Sign",w / 2,h / 2);
      var arm = Math.max(4,Math.min(w,h) * 0.2);
      box(mark,-arm,-1,arm * 2,2,0xFFE2EA,100);
      if(sign == "＋" || sign == "+")box(mark,-1,-arm,2,arm * 2,0xFFE2EA,100);
   }
   return undefined;
};

// Plan 13: learned glows, locked recedes, available breathes.
var d5SpellTile = spellTile;
spellTile = function(c, id, x, y, w, h, style, label)
{
   var depth = c.getNextHighestDepth();
   d5SpellTile(c,id,x,y,w,h,style,label);
   var slot = c["spell" + depth];
   var node = label != null && label != undefined && String(label) != "null" && label != "";
   if(slot == undefined || !node)return undefined;
   var mode = String(style).split("|")[1];
   if(mode == "known")
   {
      slot.filters = [d5KnownGlow];
   }
   else if(mode == "locked")
   {
      slot._alpha = 72;
   }
   else if(id >= 0)
   {
      var cx = w / 2;
      var cy = 20 * layoutY;
      var r = Math.min(h * 0.288,w * 0.36) + 2;
      var halo = clip(slot,"d5Halo",cx,cy);
      halo.lineStyle(1.2,0xF2A2B8,100);
      var steps = 16;
      for(var s=0;s<steps;s++)
      {
         var a0 = s * 2 * Math.PI / steps;
         var a1 = a0 + Math.PI / steps;
         halo.moveTo(r * Math.cos(a0),r * Math.sin(a0));
         halo.lineTo(r * Math.cos(a1),r * Math.sin(a1));
      }
      halo.lineStyle();
      halo.since = getTimer();
      halo.onEnterFrame = function()
      {
         if(_root.sgMotion==0 || _root.sgGlint==0){this._alpha=72;return;}
         this._alpha = 45 + 35 * (0.5 + 0.5 * Math.sin((getTimer() - this.since) * 0.0039));
      };
   }
   return undefined;
};

// Plan 4: focus ring gets a soft glow and an 80 ms fade when it moves.
var d5PositionFocus = uxPositionFocus;
uxPositionFocus = function()
{
   d5PositionFocus();
   var ring = panel.focusRing;
   // Round 3: a focused scroll bar lights its thumb instead of drawing the focus box.
   var rail = d5Rails[uxFocus];
   if(rail != undefined && rail._parent == undefined)rail = undefined;
   if(d5LitRail != undefined && d5LitRail != rail)
   {
      d5LitRail.focusLit = false;
      if(d5LitRail._parent != undefined)d5LitRail.lit(false);
      d5LitRail = undefined;
   }
   if(rail != undefined)
   {
      rail.focusLit = true;
      rail.lit(true);
      d5LitRail = rail;
      if(ring != undefined)
      {
         delete ring.onEnterFrame;
         ring._alpha = 0;
         ring.d5Id = uxFocus;
      }
      return;
   }
   if(ring == undefined || !ring._visible)return;
   if(ring.d5Glow != true)
   {
      ring.filters = [d5RingGlow];
      ring.d5Glow = true;
   }
   if(ring.d5Id != uxFocus)
   {
      ring.d5Id = uxFocus;
      ring._alpha = 25;
      ring.d5Since = getTimer();
      ring.onEnterFrame = function()
      {
         var t = Math.min(1,(getTimer() - this.d5Since) / 80);
         this._alpha = 25 + 75 * t;
         if(t >= 1)delete this.onEnterFrame;
      };
   }
};

// Plan 5: keyboard footer as key caps. Controller footer keeps the original text.
function d5KeyCap(mc, text, x)
{
   var cap = clip(mc,"cap" + mc.getNextHighestDepth(),x,0);
   var f = textAt(cap,text,0,0,200,13,0xF4E6EA);
   var tw = f == undefined ? 20 : f.textWidth;
   var w = Math.max(24,tw + 14);
   if(f != undefined)
   {
      f._width = w + 4;
      f._x = -2;
      var fmt = f.getTextFormat();
      fmt.align = "center";
      f.setTextFormat(fmt);
   }
   var face = clip(cap,"face",0,0);
   if(f != undefined)face.swapDepths(f.getDepth());
   box(face,0,-2,w,21,0x9C7F8B,100);
   box(face,1,-1,w - 2,19,0x2E2028,100);
   box(face,1,-1,w - 2,1,0xFFFFFF,12);
   return w;
}
var d5Footer = footer;
footer = function()
{
   if(panel == undefined)return undefined;
   if(controller)
   {
      d5Footer();
      return undefined;
   }
   if(panel.hint != undefined)panel.hint.removeMovieClip();
   var hint = panel.createEmptyMovieClip("hint",40000);
   hint._x = 54 * layoutX;
   hint._y = 671 * layoutY;
   var all = String(uxKeys);
   var segs = all.split("　");
   if(segs.length < 2)segs = all.split("   ");
   var cursor = 0;
   for(var i=0;i<segs.length;i++)
   {
      var seg = d5Trim(segs[i]);
      if(!seg.length)continue;
      var key = "";
      var rest = seg;
      var colon = seg.indexOf("：");
      if(colon < 0)colon = seg.indexOf(":");
      if(colon > 0)
      {
         key = d5Trim(seg.substr(0,colon));
         rest = d5Trim(seg.substr(colon + 1));
      }
      else
      {
         for(var word in d5Arrows)
         {
            if(seg.indexOf(word) == 0)
            {
               key = word;
               rest = d5Trim(seg.substr(word.length));
               break;
            }
         }
         if(key == "")
         {
            var n = 0;
            while(n < seg.length && seg.charCodeAt(n) < 128)n++;
            if(n > 0 && n < seg.length)
            {
               key = d5Trim(seg.substr(0,n));
               rest = d5Trim(seg.substr(n));
            }
         }
      }
      if(d5Arrows[key] == 1)key = "↑↓←→";
      if(key != "")cursor += d5KeyCap(hint,key,cursor) + 7;
      var label = textAt(hint,rest,cursor,0,400,14,muted);
      cursor += (label == undefined ? 0 : label.textWidth) + 24;
   }
};
