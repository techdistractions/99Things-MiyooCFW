from pathlib import Path
import re
import numpy as np
from PIL import Image
from scipy.ndimage import binary_dilation
p=Path('newpacks.h'); old=p.read_text(); names=old.split('static const S newsprites')[0]; arrays=[]
for group in ('emoji','iconic'):
 sheet=Image.open(group+'26.png').convert('RGBA'); out=Image.new('RGBA',sheet.size); tiles=[]
 for i in range(99):
  x,y=i%11*26,i//11*26; a=np.array(sheet.crop((x,y,x+26,y+26))); mask=a[:,:,3]>100; rgb=a[:,:,:3].astype(float); lum=rgb@np.array([.2126,.7152,.0722]);
  if group=='iconic' and i<60:
   if np.median(lum[mask])<85: rgb[mask]=[240,240,240] if np.max(np.ptp(rgb[mask],axis=1))<40 else rgb[mask]*.45+140
   # strengthen thin wordmarks with a one-pixel dilation using their native colour
   if mask.sum()<110:
    expanded=binary_dilation(mask)&~mask; rgb[expanded]=np.median(rgb[mask],axis=0); mask|=expanded
  # Brighten only near-black pixels, retaining colour and internal detail.
  lum=rgb@np.array([.2126,.7152,.0722]); dark=mask&(lum<65); rgb[dark]+= (65-lum[dark])[:,None]
  # Light edge around dark outer silhouettes, not around bright artwork.
  lum=rgb@np.array([.2126,.7152,.0722]); edge=binary_dilation(mask&(lum<110))&~mask; rgb[edge]=[190,190,190]; mask|=edge
  rgb=np.clip(rgb,0,255).astype(np.uint16); v=((rgb[:,:,0]>>3)<<11)|((rgb[:,:,1]>>2)<<5)|(rgb[:,:,2]>>3); v=np.where(mask,np.maximum(v,0x841),0); tiles.append(v)
  rgba=np.dstack((rgb.astype('uint8'),mask.astype('uint8')*255)); out.paste(Image.fromarray(rgba),(x,y))
 out.save(group+'26.png'); arrays.append(tiles)
p.write_text(names+'static const S newsprites[2][99][676]={\n'+',\n'.join('{'+',\n'.join('{'+','.join(map(str,t.ravel()))+'}' for t in ts)+'}' for ts in arrays)+'};\n')
