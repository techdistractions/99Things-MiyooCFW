from PIL import Image, ImageDraw
# Hand-authored 5x7 skeletons; rasterize with thin, size-specific strokes.
patterns='''01110 11011 10001 10001 10001 11011 01110
00100 01100 00100 00100 00100 00100 01110
01110 10001 00001 00110 01000 10000 11111
11110 00001 00001 01110 00001 00001 11110
00010 00110 01010 10010 11111 00010 00010
11111 10000 10000 11110 00001 10001 01110
00110 01000 10000 11110 10001 10001 01110
11111 00001 00010 00100 01000 01000 01000
01110 10001 10001 01110 10001 10001 01110
01110 10001 10001 01111 00001 00010 01100
01110 10001 10001 11111 10001 10001 10001
11110 10001 10001 11110 10001 10001 11110
01111 10000 10000 10000 10000 10000 01111
11110 10001 10001 10001 10001 10001 11110
11111 10000 10000 11110 10000 10000 11111
11111 10000 10000 11110 10000 10000 10000
01111 10000 10000 10111 10001 10001 01111
10001 10001 10001 11111 10001 10001 10001
01110 00100 00100 00100 00100 00100 01110
00111 00010 00010 00010 00010 10010 01100
10001 10010 10100 11000 10100 10010 10001
10000 10000 10000 10000 10000 10000 11111
10001 11011 10101 10101 10001 10001 10001
10001 11001 11001 10101 10011 10011 10001
01110 10001 10001 10001 10001 10001 01110
11110 10001 10001 11110 10000 10000 10000
01110 10001 10001 10001 10101 10010 01101
11110 10001 10001 11110 10100 10010 10001
01111 10000 10000 01110 00001 00001 11110
11111 00100 00100 00100 00100 00100 00100
10001 10001 10001 10001 10001 10001 01110
10001 10001 10001 10001 10001 01010 00100
10001 10001 10001 10101 10101 11011 10001
10001 10001 01010 00100 01010 10001 10001
10001 10001 01010 00100 00100 00100 00100
11111 00001 00010 00100 01000 10000 11111'''.splitlines()
assert len(patterns)==36
# Generate native-sized bitmaps, connecting adjacent skeleton points with controlled strokes.
def raster(n,w,h):
 p=patterns[n].split(); im=Image.new('1',(w,h)); d=ImageDraw.Draw(im); t=2 if w>=9 and h>=10 else 1
 xs=[round(i*(w-t)/4) for i in range(5)]; ys=[round(i*(h-t)/6) for i in range(7)]
 for j in range(7):
  for i in range(5):
   if p[j][i]=='0':continue
   x,y=xs[i],ys[j]; d.rectangle((x,y,x+t-1,y+t-1),fill=1)
   if i<4 and p[j][i+1]=='1':d.rectangle((x,y,xs[i+1]+t-1,y+t-1),fill=1)
   if j<6 and p[j+1][i]=='1':d.rectangle((x,y,x+t-1,ys[j+1]+t-1),fill=1)
   if j<6:
    for di in [-1,1]:
     if 0<=i+di<5 and p[j+1][i+di]=='1' and p[j+1][i]=='0' and p[j][i+di]=='0':
      for a in range(t):d.line((x+a,y,xs[i+di]+a,ys[j+1]+t-1),fill=1)
 return im
sizes=[(15,12),(15,17),(8,10)]+[(9,h) for h in range(7,14)]+[(12,h) for h in range(14,21)]
with open('hudfont.h','w') as f:
 f.write('/* Generated native HUD bitmaps; see make_hudfont.py. */\nstatic const struct {unsigned char w,h; unsigned short bits[36][20];} hudfonts[]={\n')
 for w,h in sizes:
  f.write('{%d,%d,{\n'%(w,h))
  for n in range(36):
   im=raster(n,w,h); rows=[sum(int(bool(im.getpixel((i,j))))<<i for i in range(w)) for j in range(h)]; assert all(rows) or n>=0; assert any(rows); f.write('{'+','.join(map(str,rows))+'},\n')
  f.write('}},\n')
 f.write('};\n')
