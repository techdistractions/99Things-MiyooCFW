from pathlib import Path
import numpy as np, subprocess
p=Path('game_music.h'); s=p.read_text().split('static const signed char *const game_songs[]')[0]
for i,f in enumerate(sorted(Path('imported_music').glob('*.wav')),5):
    raw=subprocess.check_output(['ffmpeg','-v','error','-i',str(f),'-ac','1','-ar','22050','-af','lowpass=f=3500','-f','f32le','-'])
    x=np.frombuffer(raw,dtype='<f4').copy(); x*=0.78/max(np.max(np.abs(x)),0.001); a=np.rint(x*127).clip(-127,127).astype(np.int8)
    s+=f'\nstatic const signed char game_song{i}[]={{\n'+''.join(','.join(map(str,a[j:j+200]))+',\n' for j in range(0,len(a),200))+'};\n'
    print(f.name,len(a)/22050)
s+='static const signed char *const game_songs[]={'+','.join(f'game_song{i}' for i in range(15))+'};\nstatic const unsigned game_lengths[]={'+','.join(f'sizeof(game_song{i})' for i in range(15))+'};\n'
p.write_text(s)
