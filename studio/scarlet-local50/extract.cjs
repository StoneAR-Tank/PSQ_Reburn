// Offline, read-only extraction. No runtime paths are required by the exported page.
const fs=require('node:fs'), path=require('node:path'), z=require('node:zlib'), crypto=require('node:crypto');
const mod=process.argv[2]||'MO2_ROOT/mods/PSQ Reburn v0.48 - SexLab';
const swf=fs.readFileSync(path.join(mod,'interface/PSQGrowthOverview.swf'));
const digest=b=>crypto.createHash('sha256').update(b).digest('hex');
const manifest={movie:digest(swf),symbols:{},sounds:{}};
const raw=swf[0]===67?z.inflateSync(swf.subarray(8)):swf.subarray(8);
const file=path.join(__dirname,'assets');fs.mkdirSync(file,{recursive:true});
const symbols={},bm={},shapes={},sprites={};
function* tags(data,pos) {
 while(pos<data.length){
  const a=data.readUInt16LE(pos); pos+=2; const k=a>>6; let n=a&63;
  if(n===63){n=data.readUInt32LE(pos);pos+=4;}
  if(!k)break;
  yield [k,data.subarray(pos,pos+n)]; pos+=n;
 }
}
function be(n){const b=Buffer.alloc(4);b.writeUInt32BE(n);return b}
function chunk(kind,body){const b=Buffer.concat([Buffer.from(kind),body]);return Buffer.concat([be(body.length),b,be(z.crc32(b))])}
function extract(b) {
 const w=b.readUInt16LE(3),h=b.readUInt16LE(5),a=z.inflateSync(b.subarray(7));
 if(b[2]!==5||a.length!==w*h*4)throw Error('Expected ARGB32');
 const rgba=Buffer.alloc(w*h*4+h);
 for(let j=0,p=0,q=0;j<h;j++){
  q++;
  for(let x=0;x<w;x++){
   const alpha=a[p++];
   for(let i=0;i<3;i++){const c=a[p++];rgba[q++]=alpha?Math.min(255,Math.round(c*255/alpha)):0}
   rgba[q++]=alpha;
  }
 }
 const png=Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),chunk('IHDR',Buffer.concat([be(w),be(h),Buffer.from([8,6,0,0,0])])),chunk('IDAT',z.deflateSync(rgba,{level:9})),chunk('IEND',Buffer.alloc(0))]);
 return {w,h,png}
}
for(const [k,b] of tags(raw,Math.ceil((5+4*(raw[0]>>3))/8)+4)){
 const id=b.length>=2?b.readUInt16LE(0):null;
 if(k===36)bm[id]=b;
 if(k===32){const off=2+Math.ceil((5+4*(b[2]>>3))/8); if(b[off]!==1||!(b[off+1]&64))throw Error('fill');shapes[id]=b.readUInt16LE(off+2);}
 if(k===39)for(const [op,p] of tags(b,4)){
   if(op===26&&(p[0]&2))sprites[id]=p.readUInt16LE(3);
   if(op===4)sprites[id]=p.readUInt16LE(0);
 }
 if(k===56){
  for(let i=0,p=2;i<id;i++){const e=b.indexOf(0,p+2);const name=b.toString('utf8',p+2,e);symbols[name]=b.readUInt16LE(p);p=e+1;}
 }
 if(k===48&&b.toString('ascii',5,5+b[4])==='PSQ Engraved')fs.writeFileSync(path.join(file,'engraved.bin'),b)
}
for(const [name,id] of Object.entries(symbols)){
 const tag=bm[shapes[sprites[id]]];
 if(!tag||!/^\w+$/.test(name)) throw Error(name+' '+id);
 const {w,h,png}=extract(tag);fs.writeFileSync(path.join(file,name+'.png'),png);
 manifest.symbols[name]={w,h,id,bitmap:tag.readUInt16LE(0),sha256:digest(png)};
}
for(const n of ['open','close','focus','flip','accept','back','tab']){
 const f='sound/fx/psq/velvet/'+n+'.wav',b=fs.readFileSync(path.join(mod,f));
 if(!b.equals(fs.readFileSync(path.join(__dirname,'../panel-audio048/Data',f))))throw Error(n+' cue changed');
 fs.writeFileSync(path.join(file,n+'.wav'),b);manifest.sounds[n]=digest(b);
}
fs.writeFileSync(path.join(file,'inventory.json'),JSON.stringify(manifest,null,2));
console.log(Object.entries(manifest.symbols).map(([n,x])=>n+' '+x.w+'x'+x.h).join(', '));
fs.writeFileSync(path.join(__dirname,'art.html'),'<!doctype html><meta charset=utf-8><style>body{background:#30212b;color:white;display:grid;grid-template-columns:repeat(10,1fr);font:11px sans-serif;text-align:center}img{display:block;margin:auto;height:80px;max-width:130px;object-fit:contain}div{height:104px}</style>'+Object.keys(symbols).map(n=>'<div><img src="assets/'+n+'.png">'+n+'</div>').join(''));
