function clip(parent, name, x, y)
{
   var c = parent.createEmptyMovieClip(name,parent.getNextHighestDepth());
   c._x = x;
   c._y = y;
   return c;
}
function box(c, x, y, w, h, color, alpha)
{
   c.lineStyle();
   c.beginFill(color,alpha);
   c.moveTo(x,y);
   c.lineTo(x + w,y);
   c.lineTo(x + w,y + h);
   c.lineTo(x,y + h);
   c.lineTo(x,y);
   c.endFill();
}
function line(c, x1, y1, x2, y2, color, alpha)
{
   c.lineStyle(1,color,alpha);
   c.moveTo(x1,y1);
   c.lineTo(x2,y2);
   c.lineStyle();
}
function diamond(c, x, y, r, color)
{
   c.lineStyle(1,color,90);
   c.moveTo(x,y - r);
   c.lineTo(x + r,y);
   c.lineTo(x,y + r);
   c.lineTo(x - r,y);
   c.lineTo(x,y - r);
   c.lineStyle();
}
function rule(c, x, y, w)
{
   line(c,x,y,x + w,y,silver,83);
   diamond(c,x,y,4,silver);
   diamond(c,x + w,y,4,silver);
}
function ribbon(c, x, y, w, h, fill, alpha)
{
   c.lineStyle(1,silver,80);
   c.beginFill(fill,alpha);
   c.moveTo(x + 8,y);
   c.lineTo(x + w - 8,y);
   c.lineTo(x + w,y + h / 2);
   c.lineTo(x + w - 8,y + h);
   c.lineTo(x + 8,y + h);
   c.lineTo(x,y + h / 2);
   c.lineTo(x + 8,y);
   c.endFill();
   c.lineStyle();
}
function textAt(c, str, x, y, w, size, color, align)
{
   str = String(str);
   var holder = clip(c,"text" + c.getNextHighestDepth(),x,y);
   var advance = 0;
   var i = 0;
   while(i < str.length)
   {
      var k = str.charCodeAt(i);
      var width = widths[k];
      if(width != undefined)
      {
         var g = holder.attachMovie("g" + k,"g" + i,holder.getNextHighestDepth());
         if(g != undefined)
         {
            g._x = advance;
            new Color(g).setRGB(color);
         }
         advance += width;
      }
      else
      {
         holder.createTextField("f" + i,holder.getNextHighestDepth(),advance,-1,76,64);
         var f = holder["f" + i];
         f.selectable = false;
         f.text = str.charAt(i);
         var fmt = new TextFormat("$EverywhereFont",48,color);
         f.setTextFormat(fmt);
         advance += Math.max(18,f.textWidth);
      }
      i++;
   }
   var scale = Math.min(size / 48,w / Math.max(1,advance));
   holder._xscale = holder._yscale = scale * 100;
   if(align == "right")
   {
      holder._x += w - advance * scale;
   }
   if(align == "center")
   {
      holder._x += (w - advance * scale) / 2;
   }
}
function footer()
{
   if(displayedPage < 0)
   {
      return undefined;
   }
   if(panel.hint != undefined)
   {
      panel.hint.removeMovieClip();
   }
   var hint = clip(panel,"hint",54,673);
   textAt(hint,controller ? "方向键  选择　　 A  确认　　 B  返回" : "方向键  选择　　 E / Enter  确认　　 Tab / Esc  返回",0,0,1000,17,muted);
}
function SetPlatform(platform, swapButtons)
{
   controller = platform == 1;
   footer();
}
function setFocus(id)
{
   var i = 0;
   while(i < highlights.length)
   {
      if(highlights[i] != undefined)
      {
         highlights[i]._alpha = i == id ? 100 : 21;
      }
      i++;
   }
}
function button(c, id, x, y, w, h, a, b)
{
   var slot = clip(c,"button" + id,x,y);
   box(slot,0,0,w,h,3286575,100);
   var glow = clip(slot,"glow",0,0);
   highlights[id] = glow;
   ribbon(glow,0,0,w,h,11364484,48);
   textAt(slot,a,14,5,w - 61,22,ivory);
   textAt(slot,b,w - 99,6,85,20,pink,"right");
   slot.index = id;
   slot.onRollOver = function()
   {
      _root.hovered = this.index;
   };
   slot.onRelease = function()
   {
      _root.clicked = this.index;
   };
}
function meter(c, id, x, y, w, label, value)
{
   textAt(c,label,x,y,w * 0.46,24,ivory);
   textAt(c,value,x + w * 0.46,y + 3,w * 0.54,19,pink,"right");
   ribbon(c,x,y + 39,w,16,2367786,100);
   var fill = clip(c,"meter" + id,x + 8,y + 43);
   meters[id] = fill;
   box(fill,0,0,w - 16,8,id == 0 ? 12552861 : 9859745,100);
   fill.travel = w - 16 - 42;
   var glint = clip(fill,"glint",0,1);
   var n = 0;
   while(n < 14)
   {
      box(glint,n * 3,0,3,6,16774377,4 + 3 * (7 - Math.abs(7 - n)));
      n++;
   }
   box(fill,0,0,w - 16,2,id == 0 ? 16764378 : 15251437,100);
   fill._xscale = 0;
}
function setMeters(xp, energy, phaseXP, phaseEnergy)
{
   if(meters[0] != undefined)
   {
      meters[0]._xscale = xp * 100;
      meters[0].glint._x = phaseXP * meters[0].travel;
      meters[0].glint._alpha = 100 * Math.sin(phaseXP * Math.PI);
   }
   if(meters[1] != undefined)
   {
      meters[1]._xscale = energy * 100;
      meters[1].glint._x = phaseEnergy * meters[1].travel;
      meters[1].glint._alpha = 100 * Math.sin(phaseEnergy * Math.PI);
   }
}
function present(ops, focus, page)
{
   if(_root.panel != undefined)
   {
      _root.panel.removeMovieClip();
   }
   var c = clip(_root,"panel",0,0);
   highlights = [];
   meters = [];
   displayedPage = page;
   box(c,-2400,-1600,6080,3920,1513245,100);
   box(c,0,0,1280,86,2235942,100);
   var sky = c.attachMovie("nightSky","sky",c.getNextHighestDepth());
   sky._x = 563;
   sky._y = 0;
   sky._xscale = sky._yscale = 95;
   var crest = c.attachMovie("titleCrest","crest",c.getNextHighestDepth());
   crest._x = 43;
   crest._y = 9;
   crest._xscale = crest._yscale = 76;
   rule(c,49,87,1182);
   rule(c,49,660,1182);
   if(page == 0)
   {
      line(c,529,129,529,630,silver,34);
      line(c,872,129,872,630,silver,34);
   }
   var i = 0;
   while(i < ops.length)
   {
      var k = ops[i];
      var x = ops[i + 1];
      var y = ops[i + 2];
      var w = ops[i + 3];
      var h = ops[i + 4];
      var id = ops[i + 5];
      var a = ops[i + 6];
      var b = ops[i + 7];
      if(k == "header")
      {
         textAt(c,a,99,14,290,41,ivory);
         textAt(c,b,327,32,226,22,pink);
      }
      else if(k == "title")
      {
         textAt(c,a,x,y,w,40,ivory);
      }
      else if(k == "small")
      {
         textAt(c,a,x,y,w,20,muted);
      }
      else if(k == "head")
      {
         textAt(c,a,x,y,w,27,ivory);
         line(c,x,y + 45,x + w,y + 45,silver,70);
      }
      else if(k == "row")
      {
         line(c,x,y + h + 2,x + w,y + h + 2,silver,23);
         var split = page == 2 ? 0.67 : 0.6;
         textAt(c,a,x,y,w * split - 4,21,ivory);
         textAt(c,b,x + w * split,y,w * (1 - split),21,pink,"right");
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
         var emblem = c.attachMovie("rank" + id,"emblem",c.getNextHighestDepth());
         emblem._x = x;
         emblem._y = y;
         emblem._xscale = emblem._yscale = w / 224 * 100;
      }
      i += 8;
   }
   footer();
   setFocus(focus);
}
stop();
var clicked = -1;
var hovered = -1;
var highlights = [];
var meters = [];
var controller = false;
var displayedPage = -1;
var ivory = 15853007;
var muted = 12695468;
var pink = 15903426;
var silver = 10261138;
var widths = {};
widths[32] = 12;
widths[33] = 17;
widths[34] = 19;
widths[35] = 28;
widths[36] = 28;
widths[37] = 45;
widths[38] = 38;
widths[40] = 18;
widths[41] = 18;
widths[42] = 23;
widths[43] = 28;
widths[44] = 16;
widths[45] = 17;
widths[46] = 17;
widths[47] = 18;
widths[48] = 27;
widths[49] = 23;
widths[50] = 27;
widths[51] = 27;
widths[52] = 27;
widths[53] = 28;
widths[54] = 27;
widths[55] = 27;
widths[56] = 28;
widths[57] = 27;
widths[58] = 17;
widths[59] = 16;
widths[60] = 28;
widths[61] = 29;
widths[62] = 28;
widths[63] = 22;
widths[65] = 36;
widths[66] = 33;
widths[67] = 34;
widths[68] = 37;
widths[69] = 31;
widths[70] = 30;
widths[71] = 36;
widths[72] = 41;
widths[73] = 19;
widths[74] = 20;
widths[75] = 36;
widths[76] = 30;
widths[77] = 47;
widths[78] = 39;
widths[79] = 38;
widths[80] = 32;
widths[81] = 38;
widths[82] = 35;
widths[83] = 27;
widths[84] = 33;
widths[85] = 39;
widths[86] = 36;
widths[87] = 53;
widths[88] = 35;
widths[89] = 33;
widths[91] = 17;
widths[93] = 17;
widths[95] = 28;
widths[97] = 27;
widths[98] = 31;
widths[99] = 26;
widths[100] = 31;
widths[101] = 27;
widths[102] = 19;
widths[103] = 28;
widths[104] = 33;
widths[105] = 16;
widths[106] = 14;
widths[107] = 31;
widths[108] = 17;
widths[109] = 47;
widths[110] = 33;
widths[111] = 29;
widths[112] = 31;
widths[113] = 30;
widths[114] = 24;
widths[115] = 22;
widths[116] = 18;
widths[117] = 31;
widths[118] = 28;
widths[119] = 42;
widths[120] = 29;
widths[121] = 28;
widths[122] = 25;
widths[123] = 19;
widths[124] = 15;
widths[125] = 18;
widths[183] = 17;
widths[215] = 48;
widths[8212] = 43;
widths[8230] = 48;
widths[8249] = 16;
widths[8250] = 16;
widths[8592] = 48;
widths[8594] = 48;
widths[9670] = 48;
widths[12288] = 48;
widths[12289] = 48;
widths[12290] = 48;
widths[19968] = 48;
widths[19977] = 48;
widths[19978] = 48;
widths[19979] = 48;
widths[19981] = 48;
widths[19982] = 48;
widths[20004] = 48;
widths[20013] = 48;
widths[20020] = 48;
widths[20026] = 48;
widths[20027] = 48;
widths[20043] = 48;
widths[20064] = 48;
widths[20122] = 48;
widths[20135] = 48;
widths[20146] = 48;
widths[20154] = 48;
widths[20182] = 48;
widths[20221] = 48;
widths[20250] = 48;
widths[20256] = 48;
widths[20262] = 48;
widths[20307] = 48;
widths[20445] = 48;
widths[20540] = 48;
widths[20648] = 48;
widths[20808] = 48;
widths[20809] = 48;
widths[20817] = 48;
widths[20837] = 48;
widths[20840] = 48;
widths[20844] = 48;
widths[20849] = 48;
widths[20851] = 48;
widths[20854] = 48;
widths[20861] = 48;
widths[20877] = 48;
widths[20912] = 48;
widths[20919] = 48;
widths[20943] = 48;
widths[21021] = 48;
widths[21033] = 48;
widths[21040] = 48;
widths[21058] = 48;
widths[21069] = 48;
widths[21073] = 48;
widths[21147] = 48;
widths[21152] = 48;
widths[21160] = 48;
widths[21270] = 48;
widths[21319] = 48;
widths[21333] = 48;
widths[21355] = 48;
widths[21364] = 48;
widths[21368] = 48;
widths[21407] = 48;
widths[21452] = 48;
widths[21457] = 48;
widths[21462] = 48;
widths[21464] = 48;
widths[21475] = 48;
widths[21482] = 48;
widths[21484] = 48;
widths[21508] = 48;
widths[21512] = 48;
widths[21518] = 48;
widths[21521] = 48;
widths[21551] = 48;
widths[21560] = 48;
widths[21564] = 48;
widths[21628] = 48;
widths[21629] = 48;
widths[21644] = 48;
widths[21796] = 48;
widths[21830] = 48;
widths[22120] = 48;
widths[22238] = 48;
widths[22269] = 48;
widths[22312] = 48;
widths[22343] = 48;
widths[22362] = 48;
widths[22522] = 48;
widths[22622] = 48;
widths[22686] = 48;
widths[22791] = 48;
widths[22797] = 48;
widths[22806] = 48;
widths[22812] = 48;
widths[22833] = 48;
widths[22842] = 48;
widths[22855] = 48;
widths[22899] = 48;
widths[22987] = 48;
widths[23384] = 48;
widths[23398] = 48;
widths[23578] = 48;
widths[23646] = 48;
widths[24029] = 48;
widths[24050] = 48;
widths[24065] = 48;
widths[24067] = 48;
widths[24093] = 48;
widths[24187] = 48;
widths[24320] = 48;
widths[24335] = 48;
widths[24339] = 48;
widths[24378] = 48;
widths[24403] = 48;
widths[24405] = 48;
widths[24418] = 48;
widths[24459] = 48;
widths[24471] = 48;
widths[24503] = 48;
widths[24535] = 48;
widths[24577] = 48;
widths[24615] = 48;
widths[24674] = 48;
widths[24785] = 48;
widths[24847] = 48;
widths[24863] = 48;
widths[24944] = 48;
widths[25104] = 48;
widths[25110] = 48;
widths[25112] = 48;
widths[25163] = 48;
widths[25165] = 48;
widths[25170] = 48;
widths[25216] = 48;
widths[25239] = 48;
widths[25252] = 48;
widths[25321] = 48;
widths[25345] = 48;
widths[25353] = 48;
widths[25377] = 48;
widths[25442] = 48;
widths[25506] = 48;
widths[25991] = 48;
widths[26032] = 48;
widths[26041] = 48;
widths[26063] = 48;
widths[26080] = 48;
widths[26085] = 48;
widths[26087] = 48;
widths[26102] = 48;
widths[26126] = 48;
widths[26143] = 48;
widths[26222] = 48;
widths[26242] = 48;
widths[26263] = 48;
widths[26292] = 48;
widths[26368] = 48;
widths[26376] = 48;
widths[26377] = 48;
widths[26395] = 48;
widths[26408] = 48;
widths[26410] = 48;
widths[26412] = 48;
widths[26415] = 48;
widths[26434] = 48;
widths[26463] = 48;
widths[26469] = 48;
widths[26495] = 48;
widths[26597] = 48;
widths[26646] = 48;
widths[26684] = 48;
widths[26723] = 48;
widths[26834] = 48;
widths[27010] = 48;
widths[27169] = 48;
widths[27425] = 48;
widths[27442] = 48;
widths[27491] = 48;
widths[27492] = 48;
widths[27494] = 48;
widths[27585] = 48;
widths[27599] = 48;
widths[27602] = 48;
widths[27700] = 48;
widths[27801] = 48;
widths[27809] = 48;
widths[27849] = 48;
widths[27861] = 48;
widths[28040] = 48;
widths[28044] = 48;
widths[28165] = 48;
widths[28216] = 48;
widths[28304] = 48;
widths[28335] = 48;
widths[28385] = 48;
widths[28448] = 48;
widths[28508] = 48;
widths[28779] = 48;
widths[28781] = 48;
widths[28784] = 48;
widths[28789] = 48;
widths[28825] = 48;
widths[28857] = 48;
widths[28860] = 48;
widths[28861] = 48;
widths[28908] = 48;
widths[28976] = 48;
widths[29226] = 48;
widths[29287] = 48;
widths[29289] = 48;
widths[29305] = 48;
widths[29378] = 48;
widths[29417] = 48;
widths[29454] = 48;
widths[29702] = 48;
widths[29983] = 48;
widths[29992] = 48;
widths[30002] = 48;
widths[30041] = 48;
widths[30142] = 48;
widths[30149] = 48;
widths[30340] = 48;
widths[30343] = 48;
widths[30382] = 48;
widths[30422] = 48;
widths[30446] = 48;
widths[30475] = 48;
widths[30519] = 48;
widths[30693] = 48;
widths[30707] = 48;
widths[30784] = 48;
widths[30830] = 48;
widths[31062] = 48;
widths[31070] = 48;
widths[31181] = 48;
widths[31227] = 48;
widths[31243] = 48;
widths[31354] = 48;
widths[31363] = 48;
widths[31561] = 48;
widths[31867] = 48;
widths[31934] = 48;
widths[32032] = 48;
widths[32034] = 48;
widths[32047] = 48;
widths[32418] = 48;
widths[32423] = 48;
widths[32426] = 48;
widths[32451] = 48;
widths[32463] = 48;
widths[32473] = 48;
widths[32479] = 48;
widths[32538] = 48;
widths[32553] = 48;
widths[32622] = 48;
widths[32773] = 48;
widths[32784] = 48;
widths[32791] = 48;
widths[32905] = 48;
widths[33021] = 48;
widths[33033] = 48;
widths[33104] = 48;
widths[33258] = 48;
widths[33310] = 48;
widths[33647] = 48;
widths[33713] = 48;
widths[33719] = 48;
widths[34255] = 48;
widths[34382] = 48;
widths[34432] = 48;
widths[34880] = 48;
widths[34892] = 48;
widths[34917] = 48;
widths[35013] = 48;
widths[35028] = 48;
widths[35064] = 48;
widths[35199] = 48;
widths[35201] = 48;
widths[35272] = 48;
widths[35299] = 48;
widths[35745] = 48;
widths[35748] = 48;
widths[35760] = 48;
widths[35828] = 48;
widths[35834] = 48;
widths[35835] = 48;
widths[36127] = 48;
widths[36133] = 48;
widths[36149] = 48;
widths[36196] = 48;
widths[36317] = 48;
widths[36523] = 48;
widths[36527] = 48;
widths[36716] = 48;
widths[36731] = 48;
widths[36733] = 48;
widths[36798] = 48;
widths[36816] = 48;
widths[36820] = 48;
widths[36828] = 48;
widths[36861] = 48;
widths[36866] = 48;
widths[36873] = 48;
widths[36890] = 48;
widths[36895] = 48;
widths[36896] = 48;
widths[36951] = 48;
widths[37096] = 48;
widths[37325] = 48;
widths[37326] = 48;
widths[37327] = 48;
widths[37329] = 48;
widths[38145] = 48;
widths[38190] = 48;
widths[38203] = 48;
widths[38271] = 48;
widths[38378] = 48;
widths[38381] = 48;
widths[38388] = 48;
widths[38468] = 48;
widths[38480] = 48;
widths[38500] = 48;
widths[38543] = 48;
widths[38656] = 48;
widths[38684] = 48;
widths[38754] = 48;
widths[38887] = 48;
widths[39029] = 48;
widths[39033] = 48;
widths[39039] = 48;
widths[39069] = 48;
widths[39118] = 48;
widths[39135] = 48;
widths[39564] = 48;
widths[39640] = 48;
widths[39746] = 48;
widths[39749] = 48;
widths[39764] = 48;
widths[40479] = 48;
widths[40483] = 48;
widths[40857] = 48;
widths[65292] = 48;
