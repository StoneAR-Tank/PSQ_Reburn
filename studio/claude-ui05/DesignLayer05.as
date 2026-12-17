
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
   _root.uxWheel = (_root.uxWheel == undefined ? 0 : _root.uxWheel) + (delta > 0 ? -1 : 1);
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
      var cy = 23 * layoutY;
      var r = Math.min(h * 0.34,w * 0.36) + 5;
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
