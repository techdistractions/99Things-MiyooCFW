from PIL import Image
import re
from pathlib import Path
p=Path('.')
# canonical palette indices from original catalogue
idx=[2,13,6,4,6,12,15,1,2,13,14,3,15,7,8,2,1,10,7,3,2,13,2,2,11,14,6,4,3,1,8,5,7,3,9,2,3,5,3,9,5,2,3,2,1,9,11,9,1,5,2,13,3,1,7,8,8,3,8,10,15,8,8,2,1,7,5,15,12,9,2,1,12,7,2,1,7,13,2,15,4,4,5,1,10,7,2,12,3,3,3,2,15,2,8,5,2,4,8]
pal=['#000000','#ffffff','#aaaaaa','#ef4545','#ff806a','#ff992e','#ffe64a','#e8b840','#b77949','#46bd58','#a9e84a','#75e5bb','#48dce9','#74bfff','#477eea','#c47aef']
from PIL import ImageColor
colors=[ImageColor.getrgb(pal[i]) for i in idx]
im=Image.open('original26.png').convert('RGBA'); out=Image.new('RGBA',im.size); vals=[]
for t,base in enumerate(colors):
 x=t%11*26;y=t//11*26; tile=im.crop((x,y,x+26,y+26)); v=[]
 for j in range(26):
  for i in range(26):
   if tile.getpixel((i,j))[3]<100: v.append(0);continue
   edge=lambda a,b: not(0<=a<26 and 0<=b<26) or tile.getpixel((a,b))[3]<100
   f=.72+.34*(25-j)/25
   if edge(i-1,j) or edge(i,j-1): f=1.25
   elif edge(i+1,j) or edge(i,j+1): f=.62
   elif (i+j)%11==0: f=1.13
   rgb=tuple(min(255,int(c*f+ (18 if f>1 else 0))) for c in base);out.putpixel((x+i,y+j),(*rgb,255));v.append(max(1,((rgb[0]>>3)<<11)|((rgb[1]>>2)<<5)|(rgb[2]>>3)))
 vals.append(v)
out.save('remix26.png')
s=Path('assets.h').read_text(); s=s.replace('sprites[2]','sprites[3]'); pos=s.rfind('};');s=s[:pos]+' {\n'+''.join('{'+','.join(map(str,v))+'},\n' for v in vals)+'}\n'+s[pos:];Path('assets.h').write_text(s)
Path('defaultcolors.h').write_text('static const S defaults[99]={'+','.join(str((r>>3)<<11|(g>>2)<<5|b>>3) for r,g,b in colors)+'};\n')
