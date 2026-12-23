import numpy as np
from pathlib import Path
import subprocess
rate=22050
rng=np.random.default_rng(99)
def voice(f,d,kind='bell',end=None):
 t=np.arange(round(rate*d))/rate; p=2*np.pi*(f*t+((end or f)-f)*t*t/(2*d)); env=np.minimum(t/.003,1)*np.exp(-t/(d*.24))*np.minimum((d-t)/.015,1)
 if kind=='bell': w=np.sin(p)+.35*np.sin(2.01*p)*np.exp(-t*18)+.18*np.sin(3.98*p)*np.exp(-t*30)
 elif kind=='crush':
  noise=rng.normal(0,1,len(t)); w=.65*np.sin(p)+.45*np.sin(1.51*p)+.6*noise*np.exp(-t*22)
 elif kind=='hat':
  noise=rng.normal(0,1,len(t)); w=.65*np.r_[0,np.diff(noise)]+.25*np.sin(p*7.13)+.2*np.sin(p*11.7)
 else: w=np.sin(p)+.3*np.sin(2*p)+.15*np.sin(3*p)
 return w*env
def mix(parts):
 a=np.zeros(max(round(s*rate)+len(v) for s,v in parts));
 for s,v in parts:
  i=round(s*rate);a[i:i+len(v)]+=v
 return a
def chord(notes,d=.3,step=.065):return mix([(i*step,voice(f,d)) for i,f in enumerate(notes)])
effects=[voice(1100,.065,'bell',760),chord([660,990],.16,.045),chord([262,392,523,659,784],.27,.065),voice(310,.19,'crush',85),mix([(0,voice(420,.2,'crush',100)),(.035,voice(880,.23)),(.065,voice(1320,.19))]),mix([(0,voice(360,.18,'crush',90)),(.025,voice(680,.25,'hat')), (.055,voice(1568,.22))]),mix([(0,voice(260,.23,'tone',95)),(.055,voice(146,.2,'tone',80))]),chord([523,659,784,1047],.34,.075),chord([392,523,659,784,1047],.38,.085),chord([392,523,659,784,659,784,1047,1319],.45,.10),mix([(0,voice(98,.6,'crush',48)),(.12,chord([147,220,311,440,622],.4,.09))])]
# Arcade percussion and syncopated jazz voicings, original CC0.
def hit(d=.16,f=180):
 t=np.arange(round(rate*d))/rate
 n=rng.normal(0,1,len(t)); n=np.convolve(n,[.2,.6,.2],mode='same')
 return (1.3*np.sin(2*np.pi*(70*t+(f-70)*.025*(1-np.exp(-t/.025))))*np.exp(-t*24)+.65*n*np.exp(-t*38))*np.minimum(t/.0015,1)*np.minimum((d-t)/.012,1)
def stab(notes,d=.23):
 return mix([(0,voice(f,d,'tone')) for f in notes]) / len(notes)**.65
cr= mix([(0,hit()),(.012,voice(640,.14,'crush',150)),(.035,voice(980,.12,'bell',740))])
effects=[mix([(0,hit(.045,320)),(0,voice(1450,.055,'bell',950))]),mix([(0,hit(.09)),(.015,stab([523,659,880],.18))]),mix([(0,hit()),(.04,stab([262,330,392,494])),(.19,stab([294,370,440,523])),(.36,stab([392,494,587,659],.35))]),cr,mix([(0,cr),(.055,stab([659,784,988,1175],.22))]),mix([(0,cr),(.025,voice(720,.32,'hat')), (.09,stab([784,988,1175,1480],.3))]),mix([(0,hit(.22,130)),(.015,stab([147,156,220],.24)),(.08,voice(340,.18,'crush',90))]),mix([(0,hit(.11)),(.025,stab([392,494,587,659])),(.15,stab([440,523,659,784])),(.31,stab([523,659,784,988],.35))]),mix([(0,hit()),(.03,stab([262,330,392,440])),(.19,stab([349,440,523,659])),(.36,stab([392,494,587,698])),(.53,stab([523,659,784,880],.4))]),mix([(0,hit()),(.03,stab([262,330,392,494])),(.18,stab([330,392,494,587])),(.32,hit()),(.35,stab([349,440,523,659])),(.52,stab([392,494,587,698])),(.72,hit()),(.75,stab([523,659,784,988,1175],.55))]),mix([(0,hit(.3,100)),(.04,stab([98,147,196,233],.35)),(.24,hit()),(.27,stab([110,165,220,277],.3)),(.48,hit()),(.51,stab([147,220,294,370],.5))])]
# Gentle compression for more audible body on small speakers.
effects=[np.tanh(a*2.2) for a in effects]
# Preserve the exact P017 music bytes; replace only original CC0 effects.
p=Path('audio_assets.h'); song=p.read_text().split('\n',1)[0]; assert song.startswith('static const signed char song[]')
with p.open('w') as f:
 f.write(song+'\n')
 for i,a in enumerate(effects):
  a=np.rint(a/max(np.max(np.abs(a)),1e-9)*116).astype(int);f.write('static const signed char effect%d[]={%s};\n'%(i,','.join(map(str,a))))
 f.write('static const signed char *effects[]={'+','.join('effect%d'%i for i in range(len(effects)))+'};\nstatic const unsigned effectlen[]={'+','.join('sizeof(effect%d)'%i for i in range(len(effects)))+'};\n')
