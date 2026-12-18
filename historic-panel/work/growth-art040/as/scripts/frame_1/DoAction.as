var growthOriginalSpellGlyph = spellGlyph;
sigil = function(c,n,x,y,size)
{
 var span=42*size;
 material(c,"psqGrowthArt"+n,x-span/2,y-span/2,span,span);
};
spellGlyph = function(c,glyph,x,y,scale,mutedGlyph)
{
 if(glyph=="book"){
  var span=43*scale;
  var book=material(c,"psqGrowthArt7",x-span/2,y-span/2,span,span);
  if(mutedGlyph) book._alpha=55;
 }else{
  growthOriginalSpellGlyph(c,glyph,x,y,scale,mutedGlyph);
 }
};
crestSocket = function(c,x,y,r)
{
 var plate=clip(c,"crestBacking",x,y);
 plate.beginFill(0x211320,97);
 medallionDisk(plate,r*.93,0);
 material(c,"psqGrowthArt8",x-r,y-r,2*r,2*r);
};
