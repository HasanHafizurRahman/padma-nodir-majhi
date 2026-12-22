"""4C. Sound edit on the new timeline. All automation times in seconds."""
from arrangement import le,save,master
from pathlib import Path
from edit import ranges,starts,count
from scipy import signal as sig
import numpy as np
import os
os.chdir(Path(__file__).resolve().parent)
sr=48000
N=count*2000
T=np.arange(N,dtype='f')/sr
music_dir=Path('audio/score')
shelf=Path('audio/stems')
shelf.mkdir(exist_ok=True,parents=True)
rng=np.random.default_rng(146819)
r=rng.uniform
pi=np.pi
def S(a,b,t):
 w=np.clip((t-a)/(b-a),0,1)
 return w*w*(3-2*w)
def win(a,b,c,d):return S(a,b,T)*S(d,c,T)
def fade(*p):return np.interp(T,*np.array(p).T).astype('f')
def filt(x,f,kind='lowpass',n=2):
 return sig.sosfilt(sig.butter(n,f,fs=sr,btype=kind,output='sos'),x).astype('f')
def peak(x,hz,q,gain):
 y=sig.lfilter(*sig.iirpeak(hz,q,fs=sr),x)
 return x+(10**(gain/20)-1)*y.astype('f')
def air(n,lo,hi):
 x=filt(rng.normal(size=n),[lo,hi],'bandpass')
 return x/max(.0001,x.std())
def grid(d):return np.arange(round(d*sr))/sr
def e(t,a,d):return (1-np.exp(-t/a))*np.exp(-t/d)*S(t[-1],.88*t[-1],t)
def inject(x,at,u,pan=0):
 start=int(round(at*sr)); end=min(start+len(u),N)
 if end>start:x[:,start:end]+=np.sqrt(np.array([[1-pan],[1+pan]]))*u[:end-start]
def hiss(x,at,d,f,k,mag,pan,att=.12,dec=.32,flutter=13):
 t=grid(d); a=air(len(t),f,k)*e(t,d*att,d*dec)
 b=np.arange(0,d+1/float(flutter),1/float(flutter))
 a*=np.interp(t,b,r(.33,1.43,len(b)))
 inject(x,at,a*mag,pan)
def body(x,at,gain,f0,pan,damp=1):
 t=grid(.432)
 y=0.
 for h,g,k in [(1.,1,.091),(1.47,.61,.076),(2.86,.49,.042),(4.81,.23,.036),(6.4,.09,.017)]:
  y+=np.sin(2*pi*f0*h*(t-.00031*np.exp(-t*176))+r(-.2,.3))*e(t,.00089,k*damp)*g
 y+=.22*air(len(t),681,3500)*e(t,.0003,.012)
 inject(x,at,y*gain,pan)
def beads(x,at,count,d,mag,pan,lo=350):
 for i in range(count):
  dt=r(0,d) if i else 0
  f=lo if i==0 else r(.7,4.8)*lo
  t=grid(.112);sweep=r(.43,1.04)
  y=np.sin(2*pi*f*(t+t*t*sweep-.003*(1-np.exp(-97*t))))*e(t,.00041,r(.005,.019)*(520/f)**.62)
  inject(x,at+dt,mag*y*(1. if not i else r(.08,.62)*(1-.57*dt/d)),pan+r(-.072,.072))
def trim(key):
 # Overlap handles on the source beds. Let the gust reach the ear ahead of the sky change.
 src=np.load('audio/edit/'+key+'.npy',mmap_mode='r')
 assert src.shape==(2,sr*55)
 dst=np.zeros((2,N),'f')
 pads=[0,.224,.102,.293,.246,.084,0,0,0,0,0,0]
 for i,((a,b),at) in enumerate(zip(ranges,starts)):
  l=round(sr*pads[i]);h=round(sr*pads[i+1])
  piece=src[:,2000*a-l:2000*b+h].copy()
  if l:piece[:,:2*l]*=np.sin(pi*.5*S(0,1,np.linspace(0,1,2*l)))
  if h:piece[:,-2*h:]*=np.cos(pi*.5*S(0,1,np.linspace(0,1,2*h)))
  dst[:,2000*at-l:2000*(at+b-a)+h]+=piece
 return dst
def orchestra():
 bus=np.zeros((2,N),'f')
 # Each instrument has its own automation. Do not splice sustained notes across picture cuts.
 for name,gain in [('plucked_lead',.975),('wordless',.71),('open_strings',.97),('bowed',.941),('resonance',1.02),('reed_air',.769)]:
  x=np.load(music_dir/(name+'.npy'))
  if name=='plucked_lead':
   x=.72*x+.28*filt(x,2030)
   x=peak(peak(x,1800,1.06,-1.46),570,.74,-.74)
   x*=1-.10*win(1.735,1.835,2.268,2.538)+.104*win(8.75,9.01,13.5,13.71)
  if name=='wordless':
   x=.61*x+.39*filt(x,1436)
   x*=1-.14*S(37,38,T)
  if name=='reed_air':
   x=peak(x,620,.87,-1.47)
   x*=1-.09*win(5.54,5.82,6.95,7.42)
  if name=='bowed':x=peak(x,138,1.05,-1.09)
  bus+=gain*x
 bus*=fade((0,1),(4,1.018),(7,1),(11,1),(13.36,.87),(14.26,1.03),(16.02,1.21),(20.9,1.33),(23.71,1.21),(25,1.23),(27.5,1.01),(37.38,.94),(38.16,1.08),(39.5,1.055),(43,1.11),(44.5,.99))
 bus=filt(bus,34,'highpass')
 bus*=S(0,.003,T)*(1-win(27.475,27.59,37.835,37.979))*S(44.741,44.614,T)
 return bus
def contact():
 # Perspective shifts are performed on the physical buses before the two masters split.
 wood=trim('wood_rope')*.936
 wood*=1-.13*win(.552,.688,1.18,1.43)-.19*win(44.58,44.87,45.61,45.97)
 wood*=1-.48*win(29.19,29.56,31.26,32.02)
 # Woven basket, a falling net weight, three strokes of diminishing purchase, a loose blade.
 for at,g,f,p,d in [(6.577,.009,377,.08,.57),(8.562,.012,361,.05,.61),(10.976,.021,192,-.08,.51),(11.128,.011,242,-.08,.5),(17.515,.014,279,.15,.9),(20.581,.012,184,-.13,.86),(21.382,.021,174,-.06,1.3),(23.44,.024,192,.09,.89),(27.619,.038,289,.17,1.08),(28.157,.024,153,.33,.6),(30.16,.017,127,-.16,1.2),(31.911,.019,227,.12,.84),(33.543,.029,151,-.13,1.22)]:
  body(wood,at,g*(.61 if at==33.543 else 1),f,p,d)
 for at in [6.48,8.40,10.94,11.22,11.82,17.49,19.374,27.47,31.82]:
  hiss(wood,at,.31,331,2091,.0057,.083,.026,.30,43)
 for j in range(12):
  hiss(wood,10.98+r(.0,.18),r(.04,.15),1040,3870,.0052,-.18,.008,.2,55)
 # A rim under load. A rising, broken pitch follows the torque until the boat rolls.
 for start,d,vol,pan in [(20.08,.61,.005,-.19),(21.264,.56,.005,.23),(23.27,.41,.006,.14),(26.86,.59,.008,-.15),(30.245,1.321,.014,-.23),(31.78,.85,.012,.19)]:
  t=grid(d);j=t/d
  f=(173+66*j-43*S(.69,1,j))*(1+.017*np.sin(33*t)+.011*air(len(t),3.1,21.1))
  phase=2*pi*np.cumsum(f)/sr
  a=(.46+.54*np.sin(2*pi*(t*19.8+4.8*t*t))**2)*np.sin(np.pi*j)**1.6
  sig0=np.sin(phase)+.317*np.sin(phase*1.89+.32)+.19*np.sin(phase*2.91)+.48*air(len(t),741,2056)
  inject(wood,start,sig0*a*vol,pan)
 # Gaps in the water let the small action sounds carry the beat.
 water=trim('water')
 water*=fade((0,.83),(1.58,.83),(3.14,.9),(5.72,.72),(7,.91),(8.54,.86),(10.2,.68),(11.5,.74),(12.79,.8),(13.292,.68),(13.6,.74),(14.703,.87),(15.614,.9),(17.2,.62),(19,.67),(20.63,.56),(21.44,.85),(22.4,.62),(23.46,.80),(24.67,.67),(25.75,.82),(26.36,.71),(26.78,.66),(27.59,.36),(28.11,.94),(28.95,.46),(29.82,.85),(30.11,.96),(30.63,.71),(31.48,.49),(31.94,.68),(32.31,.57),(32.691,.28),(32.88,1.04),(33.04,.84),(34.72,.83),(34.981,.52),(35.41,.46),(35.98,.71),(36.56,.81),(37.48,.812),(38.1,.76),(40.03,.84),(42.04,.58),(42.94,.51),(43.4,.68),(44.81,.55),(45.55,.66),(46.21,.84),(47.64,.62),(49.66,.8))
 # Across the surface. Let the two fish entries share the same pair of bubbles.
 # Ease back the foreground on the return. Let the river continue underneath.
 water*=1-.48*win(41.85,42.025,42.353,42.66)-.37*win(43.31,43.335,43.46,43.828)
 water*=1-.24*win(45.87,46.077,49.26,49.73)
 water*=1-.35*win(10.821,10.948,11.2,11.32)
 for at,p,g in [(.043,-.45,.009),(.409,-.15,.008),(6.58,.02,.012),(8.474,.021,.012),(10.98,-.078,.012),(13.375,.34,.019),(21.367,-.094,.014),(23.434,.14,.017),(28.15,.19,.019),(30.06,-.23,.022),(32.89,.06,.043),(35.809,.23,.019),(36.64,.17,.017),(37.61,.083,.012),(39.12,-.07,.007),(42.18,.32,.009),(42.8125,.03,.008),(43.335,.154,.012),(46.03,.29,.008),(48.05,.18,.007)]:
  for f,h,a in [(154,724,.73),(791,3188,.67),(3271,5843,.27)]:
   hiss(water,at,.56,f,h,g*a,p,.042 if at>37 else .025,.262,21)
  beads(water,at+.024,10,.25,g*.65,p,540)
 for at,pan in [(13.375,.31),(43.335,.18)]:
  beads(water,at+.052,6,.169,.022,pan,533)
  beads(water,at+.307,5,.181,.018,pan-.071,809)
 for j in range(2):
  for at in [.012,.367,.69]:
   hiss(water,at+.021*j,.62,1700,4855,.0028,-.56+.95*at,.11,.29,26)
 # The ear follows him through the surface. One very low, tumbling sheet of water.
 t=grid(.996)
 ph=2*pi*(41*t+2.13*(1-np.exp(-t*33)))
 inject(water,32.864,.032*(np.sin(ph)+.53*np.sin(ph*2.07))*e(t,.0072,.176),.05)
 for at,f,g in [(32.948,132,.024),(33.082,173,.014),(33.267,245,.018),(33.696,203,.015),(34.043,148,.012),(36.873,265,.015),(37.084,317,.012),(37.431,417,.014)]:
  beads(water,at,11,.395,g,r(-.21,.21),f)
 for at,p,g in [(6.74,.25,.007),(8.59,.12,.009),(9.67,.11,.01),(10.93,-.07,.01),(12.88,.21,.006),(35.83,.23,.011),(37.64,.16,.012),(38.142,-.08,.016),(39.779,.182,.007),(44.157,.19,.008),(46.32,.14,.012)]:
  beads(water,at,6,.57,g,p,r(384,671))
 # Two timed puffs before the gust enters. Rain is strongest during the failed turn.
 wind=trim('wind')*.798
 for at,d,pan,g in [(3.98,1.49,-.65,.0066),(4.702,1.27,-.54,.017),(5.022,1.67,.57,.019),(14.77,1.274,.63,.012),(19.74,1.58,-.58,.016),(23.714,1.339,.52,.014),(28.323,1.717,-.53,.013),(31.67,1.132,.41,.021),(40.38,2.117,-.658,.005),(46.371,2.71,.51,.007)]:
  hiss(wind,at,d,93,393,g,pan,.144,.32,5.4)
  hiss(wind,at+.044,d,517,1587,.417*g,pan,.172,.24,11)
 wind*=1-.62*win(27.1,27.535,27.88,28.21)-.58*win(32.31,32.718,32.889,33.19)-.61*win(34.826,35.096,35.563,36.12)
 rain=trim('rain')*.756
 rain=.66*rain+.34*filt(rain,3540)
 rain*=1-.66*win(27.13,27.575,27.913,28.255)-.48*win(30.37,30.74,31.64,32.04)-.66*win(32.39,32.751,33.063,33.301)
 thunder=trim('thunder')*.745
 thunder*=1-.49*win(26.954,27.51,27.805,28.27)-.22*win(30.587,31.04,32.392,32.732)
 for at,f,pan,mag in [(19.356,69,.513,.011),(25.813,61,-.234,.017),(27.887,79,.23,.015),(30.06,54,.084,.022)]:
  hiss(thunder,at,2.29,38,108,mag,pan,.02,.221,9)
  hiss(thunder,at+.034,1.68,134,470,mag*.43,pan,.04,.3,12)
 # Leave the catch in the throat, with no spoken sound. Use a suction noise plus an airy tail.
 human=trim('human')*.98
 human*=1-.955*win(34.901,35.019,35.748,35.916)
 t=grid(.82)
 # Broken inhalation with weak low, irregular glottal pulses. No syllable at the end.
 a=S(.005,.049,t)*S(.607,.127,t)*(.87+.14*S(.034,.098,t)+.13*np.sin(t*32))
 a*=1-.31*S(.142,.174,t)*S(.248,.195,t)
 a+=.133*S(.397,.454,t)*S(.765,.499,t)
 g=S(.026,.231,t)
 throat=.33*air(len(t),360,690)+.17*air(len(t),1062,2416)+.33*air(len(t),672,3089)
 inhale=.51*air(len(t),496,1362)+.37*air(len(t),1197,1812)+.27*air(len(t),1090,4247)
 breath=(throat*g+inhale*(1-g))*(1+.082*air(len(t),36,75))
 ph=2*pi*np.cumsum(119+42*np.sin(t*8.7)+7*air(len(t),22,39))/sr
 h=(.49*np.sin(ph)+.38*np.sin(2*ph)+.284*np.sin(3*ph)+.21*np.sin(4*ph)+.21*np.sin(6*ph))
 breath+=h*.63*S(.012,.051,t)*S(.211,.106,t)
 inject(human,35.002,breath*a*.0227,.092)
 hiss(human,34.95,.253,380,1651,.016,.14,.083,.195,34)
 birds=trim('insects_birds')*.81
 birds*=1-.41*win(37.81,38.211,39.71,40.572)-.56*win(43.63,44.51,45.49,46.185)
 for at,pan,d in [(39.347,-.52,.282),(40.126,.494,.319),(41.845,-.34,.256),(43.837,.31,.299),(45.84,-.33,.29),(46.75,.31,.284)]:
  for j in range(2):
   hiss(birds,at+d*j,.28,216,1149,.0043,pan+.097*j,.27,.25,14)
   hiss(birds,at+d*j+.011,.218,1361,4382,.0037,pan+.119*j,.33,.24,21)
 # A last drop as the camera clears the terns. Avoid a third wood contact.
 beads(water,48.631,5,.28,.011,-.273,501)
 for p in [-.73,.73]:
  hiss(water,37.77,12.19,94,607,.0015,p,.077,.88,6)
  hiss(water,37.914,11.81,617,1956,.00081,p,.039,.93,11)
  hiss(wind,44.44,5.55,163,721,.00172,p,.218,.52,4.37)
 # The plank travelling with the crest has a small transient just before the wrist falls.
 hiss(water,35.839,.38,414,1709,.0112,.205,.018,.253,29)
 for chan in [water,wood,wind,rain,thunder,birds,human]:chan*=S(0,.011,T)*S(50,49.159,T)
 for title,track in [('wood_rope',wood),('water',water),('rain',rain),('wind',wind),('thunder',thunder),('human',human),('insects_birds',birds)]:
  track=filt(track,33,'highpass')
  np.save('audio/edit/'+title+'_C.npy',track)
def mix():
 music=orchestra()
 scene=np.zeros_like(music)
 level={'wood_rope':1.,'water':.91,'wind':.93,'rain':.95,'thunder':.95,'human':1.,'insects_birds':1.}
 for name,v in level.items():
  x=np.load('audio/edit/'+name+'_C.npy')*v
  save(x,shelf/(name+'.wav'))
  scene+=x
 save(music,shelf/'music.wav')
 for name,x in [('music',music),('scene',scene)]:
  print(name,*np.round(20*np.log10(np.maximum(1.e-6,np.mean(x.reshape(2,50,sr)**2,axis=(0,2))**.5))).astype(int),flush=True)
 master(music,'Two_Knocks_4C',-17.5)
 master(scene,'ambience',-18.)
 master(music+scene,'master',-16.)
if __name__=='__main__':
 if os.getenv('REMIX','0')!='1':contact()
 mix()
