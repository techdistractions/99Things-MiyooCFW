import zipfile,re,json,io, pathlib
from PIL import Image
import cairosvg
base=pathlib.Path('..'); ez=zipfile.ZipFile(base/'assets.zip'); sz=zipfile.ZipFile(base/'simple-icons-16.41.0.zip'); fz=zipfile.ZipFile(base/'coreui-icons-3.1.0.zip')
e={p.split('/')[1].lower():p for p in ez.namelist() if p.endswith('.svg') and '/Flat/' in p}
emoji='Dog,Cat,Mouse,Hamster,Rabbit,Fox,Bear,Panda,Koala,Tiger,Lion,Cow,Pig,Frog,Monkey,Chicken,Penguin,Owl,Butterfly,Octopus,Apple,Banana,Grapes,Watermelon,Strawberry,Peach,Pineapple,Avocado,Carrot,Corn,Broccoli,Mushroom,Bread,Cheese wedge,Hamburger,Pizza,Hot dog,Popcorn,Doughnut,Cupcake,Watch,Mobile phone,Laptop,Camera,Telephone,Television,Radio,Light bulb,Flashlight,Key,Lock,Scissors,Hammer,Wrench,Magnet,Paintbrush,Pencil,Book,Backpack,Umbrella,Glasses,Toothbrush,Soap,Broom,Gift,Automobile,Taxi,Bus,Ambulance,Fire engine,Police car,Bicycle,Motorcycle,Airplane,Helicopter,Rocket,Sailboat,Sun,Moon,Star,Cloud,Rainbow,Snowflake,Fire,Tree,Flower,Cactus,Soccer ball,Basketball,Baseball,Tennis,Bowling,Skateboard,Trophy,Guitar,Grinning face,Robot,Alien,Clown face'.split(',')
# exact directory variants
alias={'lock':'locked','apple':'red apple','corn':'ear of corn','moon':'crescent moon','tree':'deciduous tree','flower':'blossom','book':'closed book','gift':'wrapped gift','bear':'bear','mouse':'mouse','tennis':'tennis','glasses':'glasses'}
logos='apple sony google samsung facebook instagram youtube netflix spotify steam playstation konami squareenix sega atari commodore linux ubuntu debian android firefox googlechrome opera brave discord reddit twitch tiktok whatsapp telegram signal paypal visa mastercard adidas nike puma ea ikea mcdonalds burgerking starbucks cocacola panasonic ferrari bmw asus audi toyota honda ford tesla volkswagen intel amd nvidia raspberrypi github docker blender'.split()
flags='au nz us gb ca fr de it es pt nl be ch at se no dk fi is ie pl gr tr jp cn kr in id th vn sg my ph br ar mx za eg ke'.split()
assert len(emoji)==99 and len(logos)==60 and len(flags)==39,(len(emoji),len(logos),len(flags))
meta=json.loads(sz.read('simple-icons-16.41.0/data/simple-icons.json')); print(type(meta)); print(str(meta)[:300])
for n in emoji:
 k=alias.get(n.lower(),n.lower());
 if k not in e: print('missing emoji',n,k)
for n in logos:
 if 'simple-icons-16.41.0/icons/'+n+'.svg' not in sz.namelist(): print('missing logo',n)
import xml.etree.ElementTree as ET
import hashlib
from collections import Counter
colors={re.sub('[^a-z0-9]','',x['title'].lower()):x['hex'] for x in meta}
# Simple Icons slugs sometimes differ from titles; derive by matching title or explicit mapping.
colors.update({'googlechrome':'4285F4','cocacola':'D00013','mcdonalds':'FFC72C','burgerking':'D62300','ea':'000000','playstation':'003791','squareenix':'000000','raspberrypi':'A22846','github':'181717'})
flag_names='Australia,New Zealand,USA,UK,Canada,France,Germany,Italy,Spain,Portugal,Netherlands,Belgium,Switzerland,Austria,Sweden,Norway,Denmark,Finland,Iceland,Ireland,Poland,Greece,Turkey,Japan,China,South Korea,India,Indonesia,Thailand,Vietnam,Singapore,Malaysia,Philippines,Brazil,Argentina,Mexico,South Africa,Egypt,Kenya'.split(',')
root=pathlib.Path('art_sources'); root.mkdir(exist_ok=True)
def tile(svg, name, group):
 (root/(group+'_'+name.replace(' ','_')+'.svg')).write_bytes(svg)
 im=Image.open(io.BytesIO(cairosvg.svg2png(bytestring=svg,output_width=96,output_height=96))).convert('RGBA'); im=im.crop(im.getbbox()); im.thumbnail((24,24),Image.Resampling.LANCZOS)
 t=Image.new('RGBA',(26,26)); t.alpha_composite(im,((26-im.width)//2,(26-im.height)//2)); return t
et=[tile(ez.read(e[alias.get(n.lower(),n.lower())]),n,'emoji') for n in emoji]
it=[]
for n in logos:
 svg=sz.read('simple-icons-16.41.0/icons/'+n+'.svg').decode(); color=colors.get(n,'777777'); svg=svg.replace('<svg ','<svg fill="#'+color+'" ',1); it.append(tile(svg.encode(),n,'logo'))
for code,n in zip(flags,flag_names):
 raw=fz.read('coreui-icons-3.1.0/src/flag/cif-'+code+'.ts').decode(); dim,body=json.loads(raw[raw.index('[' ,raw.index('=')):raw.rindex(']')+1]); svg=f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" viewBox="0 0 {dim}">{body}</svg>'; it.append(tile(svg.encode(),n,'flag'))
# preserve near-black visible pixels as nonzero RGB565 (zero is transparency).
def vals(t): return [max(0x0841,((r>>3)<<11)|((g>>2)<<5)|(b>>3)) if a>100 else 0 for r,g,b,a in t.getdata()]
for group,ts in [('emoji',et),('iconic',it)]:
 assert len(ts)==99 and len({tuple(vals(t)) for t in ts})==99
 sheet=Image.new('RGBA',(286,234));
 for i,t in enumerate(ts): sheet.alpha_composite(t,(i%11*26,i//11*26))
 sheet.save(group+'26.png')
# retain old data exactly, append separate arrays to avoid rewriting existing sprite definitions
names2=[emoji,logos+flag_names]; aliases={'cheese wedge':'CHEESE','mobile phone':'MOBILE','grinning face':'GRIN','clown face':'CLOWN','googlechrome':'CHROME','raspberrypi':'RASPBERRY','south africa':'S AFRICA','south korea':'S KOREA','new zealand':'NZ','switzerland':'SWISS','philippines':'PHILIPPINE','squareenix':'SQUARE ENIX','volkswagen':'VW','mercedesbenz':'MERCEDES','light bulb':'LIGHT BULB'}
with open('newpacks.h','w') as f:
 f.write('static const char *newnames[2][99]={'+','.join('{'+','.join(json.dumps(aliases.get(n.lower(),n.upper())[:10]) for n in ns)+'}' for ns in names2)+'};\n')
 f.write('static const S newsprites[2][99][676]={\n'+',\n'.join('{'+',\n'.join('{'+','.join(map(str,vals(t)))+'}' for t in ts)+'}' for ts in [et,it])+'};\n')
(root/'simple-icons-LICENSE.md').write_bytes(sz.read('simple-icons-16.41.0/LICENSE.md')); (root/'coreui-LICENSE').write_bytes(fz.read('coreui-icons-3.1.0/LICENSE'))
(root/'README.txt').write_text('Fluent Emoji Flat: https://github.com/microsoft/fluentui-emoji (MIT; original license not included in supplied archive). Simple Icons 16.41.0 and CoreUI Icons 3.1.0: see included licenses. Brand marks remain subject to trademark rights.\n')
