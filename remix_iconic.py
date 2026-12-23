import zipfile,json,re,io
from pathlib import Path
from PIL import Image
import cairosvg,numpy as np
from scipy.ndimage import binary_dilation
import sys
base=Path(sys.argv[1]); sz=zipfile.ZipFile(base/'simple-icons-16.41.0.zip'); fz=zipfile.ZipFile(base/'coreui-icons-3.1.0.zip')
logos='apple sony google samsung facebook spotify steam playstation konami sega atari commodore linux android firefox googlechrome discord twitch tiktok whatsapp telegram signal paypal visa mastercard adidas nike puma ea ikea mcdonalds starbucks ferrari bmw asus audi toyota ford intel amd nvidia github docker blender snapchat duolingo soundcloud fedex vimeo dropbox shazam evernote deezer line razer unity unrealengine godotengine notion trello zoom hp dell garmin fitbit proton bandcamp crunchyroll plex imdb panasonic raspberrypi youtube netflix ubuntu'.split()
flags='au nz us gb de se fi ie gr jp br jm bb kz bt za ar ua in ca fr it bs rw'.split(); fn='Australia,New Zealand,USA,UK,Germany,Sweden,Finland,Ireland,Greece,Japan,Brazil,Jamaica,Barbados,Kazakhstan,Bhutan,South Africa,Argentina,Ukraine,India,Canada,France,Italy,Bahamas,Rwanda'.split(',')
assert len(logos)==75 and len(flags)==24,(len(logos),len(flags))
meta=json.loads(sz.read('simple-icons-16.41.0/data/simple-icons.json')); colors={re.sub('[^a-z0-9]','',x['title'].lower()):x['hex'] for x in meta}; colors.update(googlechrome='4285F4',mcdonalds='FFC72C',raspberrypi='A22846',ea='FFFFFF',playstation='003791')
root=Path('art_sources/remix'); root.mkdir(exist_ok=True)
# Preserve the previous catalogue at pack ID 4 for exact record replay.
p=Path('newpacks.h'); old=p.read_text(); names,arr=old.split('static const S newsprites'); names=names.strip().removesuffix(';').removesuffix('}'); arr=arr.strip().removesuffix(';').removesuffix('}')
# Rasterize directly from source, preserving aspect ratio.
def tile(svg,name,logo):
 (root/(name+'.svg')).write_bytes(svg); im=Image.open(io.BytesIO(cairosvg.svg2png(bytestring=svg,output_width=96,output_height=96))).convert('RGBA'); im=im.crop(im.getbbox()); im.thumbnail((24,24),Image.Resampling.LANCZOS); t=Image.new('RGBA',(26,26)); t.alpha_composite(im,((26-im.width)//2,(26-im.height)//2)); a=np.array(t); mask=a[:,:,3]>100; rgb=a[:,:,:3].astype(float); lum=rgb@[.2126,.7152,.0722];
 if logo and np.median(lum[mask])<85: rgb[mask]=[240,240,240] if np.max(np.ptp(rgb[mask],axis=1))<40 else rgb[mask]*.45+140
 if logo and mask.sum()<110:
  edge=binary_dilation(mask)&~mask; rgb[edge]=np.median(rgb[mask],axis=0); mask|=edge
 lum=rgb@[.2126,.7152,.0722]; dark=mask&(lum<65); rgb[dark]+=(65-lum[dark])[:,None]; edge=binary_dilation(mask&(lum<110))&~mask; rgb[edge]=190; mask|=edge; rgb=np.clip(rgb,0,255).astype(np.uint16); v=np.where(mask,np.maximum(((rgb[:,:,0]>>3)<<11)|((rgb[:,:,1]>>2)<<5)|(rgb[:,:,2]>>3),0x841),0); return Image.fromarray(np.dstack((rgb.astype('uint8'),mask.astype('uint8')*255))),v
items=[]
for n in logos:
 svg=sz.read('simple-icons-16.41.0/icons/'+n+'.svg').decode().replace('<svg ','<svg fill="#'+colors.get(n,'777777')+'" ',1); items.append(tile(svg.encode(),n,True))
for c,n in zip(flags,fn):
 raw=fz.read('coreui-icons-3.1.0/src/flag/cif-'+c+'.ts').decode(); dim,body=json.loads(raw[raw.index('[',raw.index('=')):raw.rindex(']')+1]); items.append(tile(f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" viewBox="0 0 {dim}">{body}</svg>'.encode(),c,False))
assert len({v.tobytes() for _,v in items})==99 and all(np.count_nonzero(v)>50 for _,v in items)
Path('iconic26.png').rename('iconic_legacy26.png'); sheet=Image.new('RGBA',(286,234));
for i,(t,v) in enumerate(items): sheet.paste(t,(i%11*26,i//11*26))
sheet.save('iconic26.png'); alias={'googlechrome':'CHROME','unrealengine':'UNREAL','godotengine':'GODOT','raspberrypi':'RASPBERRY','new zealand':'NZ','south africa':'S AFRICA','playstation':'PS','crunchyroll':'CRUNCHY'}
p.write_text(names.replace('[2][99]','[3][99]')+', {'+','.join(json.dumps(alias.get(n.lower(),n.upper())[:10]) for n in logos+fn)+'}};\nstatic const S newsprites'+arr.replace('[2][99]','[3][99]')+', {\n'+',\n'.join('{'+','.join(map(str,v.ravel()))+'}' for _,v in items)+'}};\n')
