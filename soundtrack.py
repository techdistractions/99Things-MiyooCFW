import numpy as np
from scipy.signal import butter,sosfilt
from pathlib import Path
SR=22050
tracks=[('Funky Things',116),('Pixel Lounge',108),('Cosmic Search',120),('Puzzle Disco',124),('Industrial Things',126)]
with open('game_music.h','w') as out:
 for k,(name,bpm) in enumerate(tracks):
  beat=60/bpm; N=round(32*4*beat*SR); mix=np.zeros(N); rng=np.random.default_rng(290+k)
  def add(at,dur,note,gain,kind):
   t=np.arange(round(dur*SR))/SR; f=440*2**((note-69)/12); p=2*np.pi*f*t
   e=np.minimum(1,t/.012)*np.minimum(1,(dur-t)/.035)
   if kind=='bass': z=(np.sin(p)+.32*np.sin(2*p)+.12*np.sin(3*p))*np.exp(-t*2)
   elif kind=='kick': z=np.sin(2*np.pi*(48*t+55*(1-np.exp(-35*t))/35))*np.exp(-t*14)
   elif kind=='snare': z=(.5*np.sin(2*np.pi*160*t)+.5*rng.normal(size=len(t)))*np.exp(-t*23)
   else: z=(np.sin(p+.65*np.sin(2*p)*np.exp(-t*4))+.2*np.sin(2*p))*np.exp(-t*(2 if kind=='lead' else .7))
   np.add.at(mix,(round(at*SR)+np.arange(len(t)))%N,z*e*gain)
  roots=([45,41,48,43] if k!=4 else [40,40,43,38]); patterns=[[0,.75,1.5,2.5,3.25],[0,1.5,2,3.5],[0,1,2.5,3],[0,.5,1.5,2,2.5,3.5],[0,.5,1,1.75,2,2.5,3,3.5]]
  for b in range(32):
   root=roots[(b//2)%4]; at=b*4*beat; minor=(root in [45,40,38]); chord=[0,3 if minor else 4,7,10 if minor else 11]
   for j,p in enumerate(patterns[k]): add(at+p*beat,beat*.43,root+([0,12,7,0,10,7,0,12][j] if k!=4 else [0,0,12,0,7,0,0,12][j]),.30,'bass')
   for p in ([0,1,2,3] if k>=3 else [0,2,2.75]): add(at+p*beat,.25,36,.32,'kick')
   for p in [1,3]: add(at+p*beat,.17,40,.12,'snare')
   for p in ([.5,2.5] if k!=2 else [0]):
    for n in chord: add(at+p*beat,beat*(1.3 if k==2 else .65),root+12+n,.055,'chord')
   if b%8>=4:
    for j,p in enumerate([.5,1.5,2.75]): add(at+p*beat,beat*.65,root+12+chord[(j+b)%4],.10,'lead')
  sos=butter(2,1800,fs=SR,output='sos'); mix=sosfilt(sos,np.tile(mix,2))[N:]; q=np.round(mix/max(abs(mix))*100).astype(np.int8)
  out.write('static const signed char game_song%d[]={\n'%k)
  for i in range(0,N,100): out.write(','.join(map(str,q[i:i+100]))+',\n')
  out.write('};\n')
 out.write('static const signed char *const game_songs[]={'+','.join('game_song%d'%i for i in range(5))+'};\nstatic const unsigned game_lengths[]={'+','.join('sizeof(game_song%d)'%i for i in range(5))+'};\n')
