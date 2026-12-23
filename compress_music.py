from pathlib import Path
import re, subprocess
p=Path('audio_assets.h'); first,rest=p.read_text().split('\n',1)
Path('menu_song.pcm').write_bytes(bytes(int(v)&255 for v in re.search(r'\{(.*)\}',first)[1].split(',')))
p.write_text(rest)
names=['game_song%d'%i for i in range(15)]+['menu_song']
subprocess.run(['cc','-O2','encode_adpcm.c','-o','encode_adpcm'],check=True)
lengths=[]
with open('game_music.S','w') as a,open('game_music_fast.h','w') as h:
 a.write('.section .rodata\n')
 for name in names:
  src=Path(name+'.pcm'); n=src.stat().st_size; lengths.append(n)
  subprocess.run(['./encode_adpcm',str(src),name+'.adp'],check=True)
  a.write(f'.balign 4\n.global {name}\n{name}:\n.incbin "{name}.adp"\n')
  h.write(f'extern const unsigned char {name}[];\n')
 h.write('static const unsigned char *const game_songs[]={'+','.join(names[:-1])+'};\n')
 h.write('static const unsigned game_lengths[]={'+','.join(map(str,lengths[:-1]))+'};\n')
 h.write(f'#define MENU_LENGTH {lengths[-1]}U\n')
Path('encode_adpcm').unlink()
