var cellsBuilt=0;var cellsKept=0;var uxGlyph={};
for(var gi=0;gi<uxChars.length;gi++)uxGlyph["_"+uxChars.charCodeAt(gi)]=1;
var uxIndex=uxLang=="en"?1:uxLang=="ja"?2:uxLang=="tw"?3:0;
if(labels==undefined)labels={};
labels["_"+"关闭菜单"]=["关闭菜单", "Close", "閉じる", "關閉"][uxIndex];
labels["_"+"法术学习"]=["法术学习", "Spell Learning", "呪文習得", "法術學習"][uxIndex];
labels["_"+"吸收龙魂"]=["吸收龙魂", "Absorb Souls", "ドラゴンソウル吸収", "吸收龍魂"][uxIndex];
labels["_"+"吸取龙魂"]=["吸取龙魂", "Absorb Souls", "ドラゴンソウル吸収", "吸取龍魂"][uxIndex];
labels["_"+"累计强化"]=["累计强化", "Total upgrades", "累計強化", "累計強化"][uxIndex];
labels["_"+"消耗魅魔能量"]=["消耗魅魔能量", "Energy cost", "消費エネルギー", "消耗魅魔能量"][uxIndex];
labels["_"+"强化后剩余"]=["强化后剩余", "Energy after upgrade", "強化後の残量", "強化後剩餘"][uxIndex];
labels["_"+"尚缺能量"]=["尚缺能量", "Energy needed", "不足エネルギー", "尚缺能量"][uxIndex];
labels["_"+"确认强化"]=["确认强化", "Confirm", "強化する", "確認強化"][uxIndex];
labels["_"+"能量不足"]=["能量不足", "Insufficient energy", "エネルギー不足", "能量不足"][uxIndex];
labels["_"+"取消"]=["取消", "Cancel", "キャンセル", "取消"][uxIndex];
labels["_"+"强化生命上限"]=["强化生命上限", "Increase max health", "最大体力を強化", "強化生命上限"][uxIndex];
labels["_"+"强化法力上限"]=["强化法力上限", "Increase max magicka", "最大マジカを強化", "強化法力上限"][uxIndex];
labels["_"+"强化耐力上限"]=["强化耐力上限", "Increase max stamina", "最大スタミナを強化", "強化耐力上限"][uxIndex];
labels["_"+"强化负重上限"]=["强化负重上限", "Increase carry weight", "所持重量を強化", "強化負重上限"][uxIndex];
labels["_"+"强化天赋点"]=["强化天赋点", "Gain a perk point", "パークポイントを獲得", "強化天賦點"][uxIndex];
labels["_"+"方向键选择　Enter 确认　Q / E 切换标签　Esc 返回"]=["方向键选择　Enter 确认　Q / E 切换标签　Esc 返回", "Arrows: select   Enter: confirm   Q / E: tabs   Esc: back", "矢印：選択　Enter：決定　Q / E：タブ　Esc：戻る", "方向鍵選擇　Enter 確認　Q / E 切換標籤　Esc 返回"][uxIndex];
labels["_"+"方向键选择　A 确认　LB / RB 切换标签　B 返回"]=["方向键选择　A 确认　LB / RB 切换标签　B 返回", "D-pad: select   A: confirm   LB / RB: tabs   B: back", "方向キー：選択　A：決定　LB / RB：タブ　B：戻る", "方向鍵選擇　A 確認　LB / RB 切換標籤　B 返回"][uxIndex];
var uxClose=labels["_"+"关闭菜单"];var uxKeys=labels["_"+"方向键选择　Enter 确认　Q / E 切换标签　Esc 返回"];var uxPad=labels["_"+"方向键选择　A 确认　LB / RB 切换标签　B 返回"];
present = function(ops, focus, page, aspect)
{
   uxHideTip();
   if(aspect <= 0)
   {
      aspect = 1280 / 720;
   }
   layoutX = Math.max(1,aspect * 720 / 1280);
   layoutY = Math.max(1,1280 / (720 * aspect));
   uxSlide=false;cellsBuilt=0; cellsKept=0;
   var reuse = page == displayedPage && _root.panel != undefined && backdrop.layoutAspect == aspect;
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
      var bg = clip(_root,"backdrop",0,0);
      bg.layoutAspect = aspect;
      bg._xscale = 100 * uxStage / layoutX;
      bg._yscale = 100 * uxStage / layoutY;
      box(bg,0,0,1280 * layoutX,720 * layoutY,1840160,94);
      box(bg,0,0,1280 * layoutX,86 * layoutY,3153968,100);
      material(bg,"plumSlate",0,0,1280 * layoutX,720 * layoutY);
      material(bg,"roseMetal",0,0,1280 * layoutX,86 * layoutY);
      var sky = bg.attachMovie("nightSky","sky",bg.getNextHighestDepth());
      sky._x = 1280 * layoutX - 717;
      sky._y = 0;
      sky._xscale = sky._yscale = 95;
      var crestShadow = bg.attachMovie("titleCrest","crestShadow",bg.getNextHighestDepth());
      crestShadow._x = 43 * layoutX + 1.4;
      crestShadow._y = 9 * layoutY + 2.1;
      crestShadow._xscale = crestShadow._yscale = 76;
      iconSilhouette(crestShadow,80);
      var crest = bg.attachMovie("titleCrest","crest",bg.getNextHighestDepth());
      crest._x = 43 * layoutX;
      crest._y = 9 * layoutY;
      crest._xscale = crest._yscale = 76;
      line(bg,48 * layoutX,86 * layoutY,1232 * layoutX,86 * layoutY,10779784,70);
      line(bg,48 * layoutX,660 * layoutY,1232 * layoutX,660 * layoutY,7758451,62);
   }
   var c = reuse ? _root.panel : clip(_root,"panel",0,0);
   var canvas = c;
   var fresh = {};
   if(!reuse)
   {
      cached = {};
      focusedGlow = -1;
   }
   c._xscale = 100 * uxStage / layoutX;
   c._yscale = 100 * uxStage / layoutY;
   highlights = [];
   if(!reuse){meters=[];uxXp=0;}
   displayedPage = page;
   if(page == 0 && !reuse)
   {
      growthCard(c,50 * layoutX,103 * layoutY,388 * layoutX,545 * layoutY);
      line(c,846 * layoutX,115 * layoutY,846 * layoutX,640 * layoutY,8411503,35);
   }
   else if(!reuse)
   {
      box(c,38 * layoutX,96 * layoutY,1204 * layoutX,552 * layoutY,4335416,50);
   }
   var i = 0;
   for(; i < ops.length; i += 8)
   {
      var k = ops[i];
      var x = ops[i + 1] * layoutX;
      var y = ops[i + 2] * layoutY;
      var w = ops[i + 3] * layoutX;
      var h = ops[i + 4] * layoutY;
      var id = ops[i + 5];
      var a = ops[i + 6];
      var b = ops[i + 7];
      if((id==3 || id==92) && b=="×")a=uxClose;
      if(true)
      {
         var key = "cell" + i;
         var prev = cached[key];
         if(k=="transformSide"){
            uxSlide=reuse && prev!=undefined && prev.x!=x;
            uxSideX=x;
         }
         if(prev != undefined && prev.x == x && prev.y == y && prev.kind == k && prev.id == id && prev.a == a && prev.b == b && prev.w == w && prev.h == h)
         {
            cellsKept++; fresh[key] = prev;
            if(id >= 0)
            {
               highlights[id] = prev.glow;
            }
            continue;
         }
         if(prev != undefined)
         {
            prev.mc.removeMovieClip();
         }
         cellsBuilt++;
         c = canvas.createEmptyMovieClip("ux"+i,100+i);

         if(k=="paletteChip"){
            var chip=clip(c,"chip",x,y);
            box(chip,0,0,w,h,0xb38c91,100);box(chip,2,2,w-4,h-4,Number("0x"+a.substr(1)),100);
            var hi=clip(chip,"glow",0,0);box(hi,0,0,w,h,0xffe1d9,32);highlights[id]=hi;wire(chip,hi,id);
         }
         if(k=="scrollThumb")uxScroll(c,id,x,y,w,h,Number(a),Number(b));
         if(k=="helpText")uxText(c,a,x,y,w,h,17,ivory,"left",true);
      }
      if(k == "header")
      {
         engravedTitleText(c,uxTranslate(a),99 * layoutX,20 * layoutY,208 * layoutX,33,ivory);
      }
      else if(k == "transformPick")
      {
         psqTransformPick(c,id,x,y,w,h,a,b);
      }
      else if(k == "transformArt")
      {
         if(a == "portrait")
         {
            var rings = clip(c,"transformRings" + c.getNextHighestDepth(),x+w/2,y+h*0.48);
            for(var ring=0;ring<3;ring++)
            {
               var radius = w * (0.58 + ring * 0.045);
               rings.lineStyle(ring == 2 ? 1.2 : 0.7,0xB07786,ring == 2 ? 48 : 29);
               rings.moveTo(radius,0);
               for(var tick=1;tick<=56;tick++)
               {
                  var angle=tick*Math.PI/28;
                  rings.lineTo(radius*Math.cos(angle),radius*Math.sin(angle)*1.04);
               }
            }
            rings.lineStyle();
         }
         material(c,"psqTransform_" + a,x,y,w,h);
      }
      else if(k == "transformLink")
      {
         var color = a == "active" ? 0xF1BC9F : 0xA16D76;
         var opacity = a == "active" ? 88 : 46;
         var bend = x + (w > x ? 16 : -16);
         var lead = clip(c,"transformLead" + c.getNextHighestDepth(),0,0);
         line(lead,x,y,bend,y,color,opacity);
         line(lead,bend,y,w,h,color,opacity);
         diamond(lead,w,h,a == "active" ? 3 : 2,color);
      }
      else if(k == "transformStage" || k == "transformSide")
      {
         if(k == "transformStage")
         {
            growthCard(c,x,y,w,h);
            box(c,x+4,y+4,w-8,h-8,0x23131A,36);
         }
         else
         {
            box(c,x,y,w,h,0x21131E,84);
         }
         line(c,x,y,x+w,y,0x956473,85);
         line(c,x,y+h,x+w,y+h,0x956473,85);
         line(c,x,y,x,y+h,0x956473,85);
         line(c,x+w,y,x+w,y+h,0x956473,85);
      }
      else if(k == "option" || k == "toggleOn" || k == "toggleOff" || k == "tab" || k == "disabled" || k == "range")
      {
         setting(c,k,id,x,y,w,h,a,b);
      }
      else if(k == "spellNode" || k == "spellIcon")
      {
         spellTile(c,id,x,y,w,h,a,b);
      }
      else if(k == "spellLink" || k == "spellDivider")
      {
         line(c,x,y,x,y + h,k == "spellLink" ? 10976657 : 8150385,65);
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
         textAt(c,a,x,y + h + 6,w,15,ivory,"center");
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
         textAt(c,a,x,y,w * split - 4,17,ivory);
         textAt(c,b,x + w * split,y,w * (1 - split),17,pink,"right");
      }
      else if(k == "button")
      {
         button(c,id,x,y,w,h,a,b);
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
      if(true)
      {
         if(page==6 && uxSlide && (k=="transformSide" || x>=uxSideX)){
            c._x=15;c.since=getTimer();
            c.onEnterFrame=function(){var t=Math.min(1,(getTimer()-this.since)/145);this._x=15*(1-t)*(1-t);if(t>=1)delete this.onEnterFrame;};
         }
         fresh[key] = {x:x,y:y,id:id,kind:k,mc:c,a:a,b:b,w:w,h:h,glow:highlights[id]};
      }
   }
   if(true)
   {
      for(var expired in cached)
      {
         if(fresh[expired] == undefined)
         {
            cached[expired].mc.removeMovieClip();
         }
      }
      cached = fresh;
   }
   if(!reuse)
   {
      footer();
   }
   setFocus(focus);
   if(!reuse){
      canvas._alpha=85;canvas.transitionStart=getTimer();
      canvas.onEnterFrame=function(){this._alpha=Math.min(100,85+(getTimer()-this.transitionStart)/6);if(this._alpha>=100)delete this.onEnterFrame;};
   }
};
wire = function(slot, g, id)
{
   slot.index = id;
   g._alpha = 0;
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
      this._alpha = 74;
      _root.pressID = this.index;
      _root.feedbackMs = getTimer() - at;
      if(this.travel != undefined)
      {
         this.track();
      }
   };
   slot.onDragOut = function()
   {
      this._alpha = 100;
      glowTo(g,100);
   };
   slot.onDragOver = function()
   {
      this._alpha = 74;
      setFocus(this.index);
   };
   slot.onReleaseOutside = function()
   {
      this.down = false;
      this._alpha = 100;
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
      this._alpha = 100;
      if(this.travel != undefined)
      {
         _root.ratio = this.position();
         this.preview(_root.ratio);
      }
      delete this.onMouseMove;
      _root.releaseStamp = getTimer();
      _root.clicked = this.index;
   };
};
setting = function(c, k, id, x, y, w, h, a, b)
{
   if(b == null || b == undefined || String(b) == "null")
   {
      b = "";
   }
   var slot = clip(c,"setting" + c.getNextHighestDepth(),x,y);
   box(slot,0,0,w,h,k == "tab" ? 9982317 : (b == "◆" ? 7881566 : 6898006),id == 74 ? 2 : (b == "active" || b == "◆" ? 48 : 21));
   if(k == "tab" || k == "option" || k=="toggleOn" || k=="toggleOff")
   {
      bevelKey(slot,w,h,b == "active" || b == "◆");
   }
   if(k == "option")
   {
      box(slot,0,h - 1,w,1,11701404,26);
   }
   if(id == 81)
   {
      line(slot,0,0,w,0,12037785,100);
      line(slot,0,h - 1,w,h - 1,8485998,100);
      line(slot,0,3,w,3,4804169,90);
   }
   if(k == "tab" && b == "active")
   {
      line(slot,5,h - 2,w / 2 - 6,h - 2,15053704,90);
      line(slot,w / 2 + 6,h - 2,w - 5,h - 2,15053704,90);
      diamond(slot,w / 2,h - 3,3,14537145);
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
      textAt(slot,a,8,(h - 26) / 2,w - 16,19,b == "active" ? ivory : muted,"center");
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
         if(d == undefined){
            d=clip(this,"indicator",0,0);
            box(d,12,h-11,w-24,4,6574429,100);
            var gauge=clip(d,"gauge",12,h-11);box(gauge,0,0,w-24,4,pink,100);
            var knob=clip(d,"knob",0,h-9);diamond(knob,0,0,5,ivory);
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
         if(d.lastValue!=value){
            if(d.valueLabel!=undefined)d.valueLabel.removeMovieClip();
            var label=clip(d,"valueLabel",0,0);textAt(label,value,w-108,0,94,16,pink,"right");
            d.lastValue=value;
         }
         d.gauge._xscale=100*f;d.knob._x=12+(w-24)*f;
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
   if(b == "◆")
   {
      box(slot,0,h - 2,w,2,pink,100);
      textAt(slot,a,8,(h - 24) / 2,w - 16,17,ivory,"center");
      return undefined;
   }
   if(k=="toggleOn" || k=="toggleOff")
   {
      var enabledValue = k=="toggleOn";
      var bw = 62;
      box(slot,w - bw - 8,(h - 21) / 2,bw,21,enabledValue ? 6635856 : 2630701,100);
      textAt(slot,a,12,(h - 23) / 2,w - bw - 27,17,ivory);
      textAt(slot,b,w - bw - 8,(h - 21) / 2 + 1,bw,15,enabledValue ? 16766686 : 12892610,"center");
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
   if(k == "disabled")
   {
      slot._alpha = 74;
   }
   var split = b == "" ? w - 24 : (w > 350 || (displayedPage == 6 && w >= 180) ? w * 0.53 : w - 55);
   textAt(slot,a,11,(h - 23) / 2,split,17,ivory);
   if(b != "")
   {
      textAt(slot,b,split + 15,(h - 23) / 2,w - split - 26,16,pink,"right");
   }
};
meter = function(c, id, x, y, w, label, value)
{
   textAt(c,label,x,y,w * 0.46,20,ivory);
   textAt(c,value,x + w * 0.46,y + 3,w * 0.54,16,pink,"right");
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
         if(getTimer()-liquidStart>liquidDuration+150){
            liquidDraw(this);delete this.onEnterFrame;
         }else liquidDraw(this);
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
   var xp=String(value).split("/");
   var need=parseFloat(String(xp[1]).split(" ").join(""));
   var have=parseFloat(String(xp[0]).split(" ").join(""));
   fill.goal=need>0?Math.min(100,Math.max(0,100*have/need)):100;
   fill.since=getTimer();fill.from=uxXp==undefined?0:uxXp;fill._xscale=fill.from;
   fill.onEnterFrame=function(){
      var f=Math.min(1,(getTimer()-this.since)/520);uxXp=this.from+(this.goal-this.from)*f*(2-f);
      this._xscale=uxXp;if(f>=1)delete this.onEnterFrame;
   };
};
function uxTranslate(value){
   var str=String(value);
   if(uxLang=="sc")return str;
   var exact=labels["_"+str];
   if(exact!=undefined)return exact;
   // Translate complete label components around numeric values and separators.
   var out="";var word="";
   for(var i=0;i<=str.length;i++){
      var ch=str.charAt(i);var cp=str.charCodeAt(i);
      if((cp>=0x3400 && cp<=0x9fff)||(cp>=0x3040 && cp<=0x30ff)){word+=ch;continue;}
      if(word.length){
         var known=labels["_"+word];
         out+=known==undefined?word:known;word="";
      }
      out+=ch;
   }
   return out;
}
function uxText(c,str,x,y,w,h,size,color,align,wrap){
   str=uxTranslate(str);
   if(str.length==0 || w<=0)return;
   var fieldName="label"+c.getNextHighestDepth();
   c.createTextField(fieldName,c.getNextHighestDepth(),x-2,y-2,w+4,h+4);
   var f=c[fieldName];f.selectable=false;f.mouseWheelEnabled=false;
   var embedded=true;
   for(var i=0;i<str.length;i++){if(uxGlyph["_"+str.charCodeAt(i)]!=1){embedded=false;break;}}
   var pixels=Math.round(size*uxFontScale*10)/10;
   var fmt=new TextFormat(embedded?"PSQ Engraved":"$EverywhereFont",pixels,color);
   fmt.align=align==undefined?"left":align;f.embedFonts=embedded;
   f.multiline=wrap;f.wordWrap=wrap;f.setNewTextFormat(fmt);f.text=str;
   if(!wrap && f.textWidth>w){
      fmt.size=Math.max(pixels*.76,pixels*(w-2)/f.textWidth);
      f.setTextFormat(fmt);f.setNewTextFormat(fmt);
   }
   if(!wrap && f.textWidth>w){
      var low=0;var high=str.length;
      while(low<high){var mid=Math.ceil((low+high)/2);f.text=str.substr(0,mid)+"…";if(f.textWidth<=w)low=mid;else high=mid-1;}
      f.text=str.substr(0,low)+"…";
      var tip=clip(c,"tip"+c.getNextHighestDepth(),x,y);
      box(tip,0,0,w,h,0,0);tip.tipText=str;tip.useHandCursor=false;
      // Interactive rows already own their mouse handler; use their tooltip there.
      if(c.index!=undefined){c.uxTip=str;tip.removeMovieClip();}
      else {tip.onRollOver=function(){uxShowTip(this.tipText);};tip.onRollOut=function(){uxHideTip();};}
   }
}
function uxHideTip(){if(_root.uxHint!=undefined)_root.uxHint.removeMovieClip();}
function uxShowTip(str){
   uxHideTip();var c=clip(_root,"uxHint",0,0);
   c._xscale=100*uxStage/layoutX;c._yscale=100*uxStage/layoutY;
   var w=850*layoutX;box(c,212*layoutX,607*layoutY,w,50,0x21131e,98);
   uxText(c,str,220*layoutX,611*layoutY,w-16,45,16,ivory,"left",true);
}
var engravedTitleText=textAt;
textAt=function(c,str,x,y,w,size,color,align){uxText(c,str,x,y,w,Math.ceil(size*1.65),size,color,align,false);};
footer=function(){
   if(panel==undefined)return;
   if(panel.hint!=undefined)panel.hint.removeMovieClip();
   var hint=panel.createEmptyMovieClip("hint",40000);hint._x=54*layoutX;hint._y=673*layoutY;
   textAt(hint,controller?uxPad:uxKeys,0,0,1160*layoutX,14,muted);
};
function uxScroll(c,id,x,y,w,h,value,max){
   var rail=clip(c,"scroll"+id,x-3,y);box(rail,0,0,w+6,h,0x38232f,80);
   var thumb=clip(rail,"thumb",2,0);var len=Math.max(22,h*9/(9+max));box(thumb,0,0,w+2,len,0xba788c,95);
   thumb._y=(h-len)*value/max;
   rail.drag=function(){var p=Math.max(0,Math.min(1,(this._ymouse-len/2)/(h-len)));thumb._y=p*(h-len);_root.scrollRatio=p;};
   rail.onPress=function(){this.drag();this.onMouseMove=this.drag;};
   rail.onRelease=rail.onReleaseOutside=function(){this.drag();delete this.onMouseMove;_root.clicked=id;_root.releaseStamp=getTimer();};
}
var uxWire=wire;
wire=function(slot,g,id){
   uxWire(slot,g,id);
   var over=slot.onRollOver;var out=slot.onRollOut;
   slot.onRollOver=function(){over.call(this);if(this.uxTip!=undefined)uxShowTip(this.uxTip);};
   slot.onRollOut=function(){out.call(this);uxHideTip();};
};

var uxSetFocus=setFocus;
setFocus=function(id){uxFocus=id;uxSetFocus(id);};
var uxFinalWire=wire;
wire=function(slot,g,id){
   uxFinalWire(slot,g,id);
   slot.onRollOver=function(){_root.hovered=this.index;if(this.index!=uxFocus)glowTo(g,55);if(this.uxTip!=undefined)uxShowTip(this.uxTip);};
   slot.onRollOut=function(){glowTo(g,this.index==uxFocus?100:0);uxHideTip();};
};
function uxPress(id){
   var g=highlights[id];
   if(g!=undefined){g._alpha=100;glowTo(g,55);}
}
