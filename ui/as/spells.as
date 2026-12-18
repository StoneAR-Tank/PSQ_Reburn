var previousBookGlyph = spellGlyph;
spellGlyph = function(c,glyph,x,y,scale,mutedGlyph){
 if(glyph=="book"){
   previousBookGlyph(c,glyph,x,y,scale,mutedGlyph);
   return;
 }
 var span=39*scale;
 var icon=material(c,"psqSpellGem"+(glyph=="left"?"right":glyph),x-span/2,y-span/2,span,span);
 if(glyph=="left"){icon._x+=span;icon._xscale*=-1;}
 if(mutedGlyph){icon._alpha=57;}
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
   var cy = node ? 23 * layoutY : h / 2;
   var r = node ? Math.min(h * 0.34,w * 0.36) : Math.min(w,h) * 0.43;
   box(slot,0,0,w,h,3417651,1);
   if(glyph != "book")
   {
      spellFrame(slot,cx,cy,r,active,mode == "locked");
   }
   if(glyph == "book")
   {
      iconShadow(slot,cx,cy + 9,r + 1,0.6,65);
   }
   var scale = glyph == "book" ? Math.min(w,h) / 44 : (r - 3) / 20;
   spellGlyph(slot,glyph,cx,cy,scale,mode == "locked");
   if(node)
   {
      var lx = cx + r - 3;
      var ly = cy - r + 4;
      if(mode=="known" || mode=="locked"){
         var badgeSpan=Math.max(13*layoutY,r*.80);
         oct(slot,lx,ly,badgeSpan*.55,0x2A1A24);
         material(slot,"psqSpellGem"+mode,lx-badgeSpan/2,ly-badgeSpan/2,badgeSpan,badgeSpan);
      }
      var captionWidth = Math.min(w,128 * layoutX);
      box(slot,(w - captionWidth) / 2,h - 21 * layoutY,captionWidth,20 * layoutY,2563625,88);
      textAt(slot,label,3,h - 23 * layoutY,w - 6,15,mode == "locked" ? muted : ivory,"center");
   }
   if(id >= 0)
   {
      var focus = clip(slot,"glow",0,0);
      var fy = glyph == "book" ? h - 4 : cy + r + 4;
      line(focus,cx - r,fy,cx + r,fy,15318696,90);
      focus._alpha = 0;
      highlights[id] = focus;
      wire(slot,focus,id);
   }
};
