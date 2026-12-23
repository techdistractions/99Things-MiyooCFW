from PIL import Image
from pathlib import Path
p=Path(__file__).parent
names='Clothes Hanger|Umbrella|Moon|Flower|Star|Magnifying Glass|Music Note|Snowflake|Glasses|Socks|T-Shirt|Lollipop|Bow|Key|Gingerbread Man|Anchor|Hand Pointer|Alien Head|Trumpet|Bike|Wrench|Globe|Cassette|Satellite Dish|UFO|Floppy Disk|Cheese|Popsicle|Strawberry|Envelope|Chocolate Bar|Ice-cream Cone|Bell|Medic Case|Clover|Scissors|Heart|Lolly|Candy Cane|Battery|Pumpkin|Speaker|Cherry|Spade|Chequered Flag|Fern|Bottle|Tree|Dice|House|Sword|Bird|Crab|Swan|Trophy|Teddy Bear|Coffee Cup|Ladybug|Dog|Bug|Butterfly|Bow and Arrow|Barrel|Stockpot|Bone|Podium|L-Piece Tetromino|T-Piece Tetromino|I-Piece Tetromino|Skew Tetromino|Robot|Clock|Diamond|Crown|Tombstone|Cross|Medal|Spaceship|Monitor|Grapes|Hot Bowl|Leg Ham|Pizza|Chef Hat|Martini|Money Bag|Fork and Spoon|Bubbles|Boxing Glove|Lucky 7|Lego Block|Hook|Octopus|Keyboard|Boot|Oven Glove|Bat|Worm|Paw Print'.upper().split('|')
orig=Image.open(p/'original26.png').convert('RGBA'); src=Image.open(p/'alternative_source.png').convert('RGB')
# Generated sheet has variable row heights; crop below number labels and inside dividers.
xs=[5,136,264,394,522,647,771,898,1023,1144,1268,1383]; ys=[4,125,241,356,470,583,687,792,910,1023]
alt=Image.new('RGBA',(286,234)); an=[]
alt_names='Star|Heart|Diamond|Spade|Clover|Moon|Sun|Cloud|Lightning|Flame|Snowflake|Raindrops|Water Drop|Leaf|Tree|Palm|Cactus|Mushroom|Flower|Four Leaf Clover|Apple|Cherries|Bananas|Grapes|Strawberry|Watermelon|Carrot|Corn|Burger|Pizza|Drumstick|Fish|Bone|Paw Print|Cat|Dog|Rabbit|Bird|Butterfly|Bee|Ladybug|Spider|Crab|Turtle|Snake|Frog|Dinosaur|Skull|Key|Lock|Chest|Coin|Ring|Crown|Trophy|Medal|Shield|Sword|Axe|Hammer|Wrench|Gear|Screwdriver|Scissors|Paperclip|Pin|Book|Envelope|Pencil|Paintbrush|Palette|Music Note|Headphones|Speaker|Clapperboard|Camera|Gamepad|Monitor|Laptop|Television|Radio|Floppy Disk|Disc|Phone|Clock|Hourglass|Calendar|Battery|Rocket|UFO|Plane|Car|Bus|Train|Sailboat|Bike|Traffic Cone|Anchor|Globe'.upper().split('|')
# actual visual grid is 11 columns; use measured row boundaries and remove label area only at upper left.
for i in range(99):
 x=i%11;y=i//11; im=src.crop((xs[x]+4,ys[y]+4,xs[x+1]-4,ys[y+1]-4)).convert('RGBA'); pix=im.load()
 for j in range(im.height):
  for k in range(im.width):
   r,g,b,a=pix[k,j]; pix[k,j]=(r,g,b,0 if max(r,g,b)<40 or (j<24 and k<40) else 255)
 bb=im.getbbox(); im=im.crop(bb); im.thumbnail((24,24),Image.Resampling.LANCZOS); alt.alpha_composite(im,(x*26+(26-im.width)//2,y*26+(26-im.height)//2))
alt.save(p/'alternative26.png')
assert len(names)==len(alt_names)==99
with open(p/'assets.h','w') as f:
 f.write('static const char *names[2][99]={'+','.join('{'+','.join('"'+n+'"' for n in ns)+'}' for ns in [names,alt_names])+'};\n')
 f.write('static const S sprites[2][99][676]={\n')
 for sheet in [orig,alt]:
  f.write('{\n')
  for i in range(99):
   tile=sheet.crop((i%11*26,i//11*26,i%11*26+26,i//11*26+26)); vals=[((r>>3)<<11)|((g>>2)<<5)|(b>>3) if a>100 else 0 for r,g,b,a in tile.getdata()]; assert any(vals),i; f.write('{'+','.join(map(str,vals))+'},\n')
  f.write('},\n')
 f.write('};\n')
