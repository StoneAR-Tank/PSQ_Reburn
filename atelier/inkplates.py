"""Compile only the alpha channels of PSQ's licensed, local V5 maps.
Mipmapped BC3, white RGB for tinting. No external overlays or moving masks.
"""
import numpy as np,struct,io
from PIL import Image
def encode_bc3(alpha):
    h,w=alpha.shape
    m=np.pad(alpha,((0,max(4-h,0)),(0,max(4-w,0))),mode='edge')
    a=m.reshape(max(1,h//4),4,max(1,w//4),4).transpose(0,2,1,3).reshape(-1,16)
    hi=a.max(1);lo=a.min(1)
    x=hi.astype(np.int32);y=lo.astype(np.int32)
    # DXT5 alpha table indices are ordered max, min, six interpolants.
    dist=np.maximum(1,x-y)[:,None]
    n=((x[:,None]-a)*7+dist//2)//dist
    idx=np.where(n==0,0,np.where(n==7,1,n+1)).astype(np.uint64)
    word=np.sum(idx<<(np.arange(16,dtype=np.uint64)*3+16),axis=1)
    word|=hi.astype(np.uint64)|(lo.astype(np.uint64)<<8)
    out=np.empty((len(a),2),'<u8')
    out[:,0]=word
    out[:,1]=0x000000000000ffff
    return out.tobytes()
def compile_mask(p):
    source=Image.open(p)
    assert source.mode=='RGBA' and source.width==source.height and source.width>=64
    assert not (source.width&(source.width-1))
    a=source.getchannel('A')
    n=source.width//2
    a=a.resize((n,n),resample=Image.Resampling.BOX)
    # Raise thin pigment without inventing new strokes or blooming into skin.
    high=a.getextrema()[1]
    assert high>0
    a=a.point([min(255,round((i/high)**.80*255))for i in range(256)])
    expected=np.asarray(a)
    levels=[]
    while True:
        levels.append(encode_bc3(np.asarray(a)))
        if a.width==1:break
        a=a.resize((a.width//2,a.height//2),resample=Image.Resampling.BOX)
    header=struct.pack('<4s7I44xII4s20xI16x',b'DDS ',124,0xa1007,n,n,n*n,0,len(levels),32,4,b'DXT5',0x401008)
    assert len(header)==128
    d=header+b''.join(levels)
    check=np.array(Image.open(io.BytesIO(d)))
    assert check.shape[:2]==expected.shape and np.min(check[:,:,:3])==255
    errors=np.abs(check[:,:,3].astype('i2')-expected)
    assert errors.max()<=19 and not np.any(check[:,:,3][expected==0])
    return d,errors.max()
