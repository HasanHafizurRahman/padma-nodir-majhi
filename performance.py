"""Two Knocks / দুই টোকা. Original timed score. No samples, external instruments or MIDI files.
The three falling notes of the boatman's call (A, F#, E) lean onto a fourth, D.
The pluck model sums two polarizations of stretched strings, with a changing excitation
point, dynamic damping and coupled body resonances. Pitch engravings are relative semitones.
"""
import numpy as np, scipy.signal as s, os, json
from pathlib import Path
from scipy.io import wavfile as wav
os.chdir(Path(__file__).parent)
D=Path('audio/score');D.mkdir(exist_ok=True,parents=True)
sr=48000; N=50*sr; tau=np.pi*2
R=np.random.default_rng(411251);r=R.uniform
def grid(d):return np.arange(round(sr*d))/sr
def env(t,a,b):
 x=np.clip((t-a)/(b-a),0,1);return x*x*(3-2*x)
def shape(t,keys):
 return np.interp(t,*np.array(keys).T)
def pitch(m):return 440.*np.exp2((m-69.)/12)
def lpf(x,hz):return s.sosfilt(s.butter(2,hz,fs=sr,output='sos'),x)
def hpf(x,hz):return s.sosfilt(s.butter(2,hz,fs=sr,btype='high',output='sos'),x)
def noise(t,l,h):
 x=s.sosfilt(s.butter(2,[l,h],btype='bandpass',fs=sr,output='sos'),R.normal(size=t.size))
 return x/max(x.std(),1.e-8)
def drift(t,f):
 t0=np.arange(int(t[-1]*f)+3)/f;return np.interp(t,t0,R.normal(size=t0.size))
def decay(t,a,d):return (1-np.exp(-t/a))*np.exp(-t/d)
def phase(f):return tau/sr*np.cumsum(f)
def peak(x):return max(np.max(abs(x)),1e-12)
def volume(x):return np.sqrt(np.mean(x*x)+1.e-20)
def motion(t,points):
 d=t*0;pressure=t*0;last=0
 for a,b,c in points:
  z=env(t,a,b);d+=(c-last)*z
  pressure+=np.sin(np.pi*z)*min(1,abs(c-last)*.55)
  last=c
 return d,pressure
def blank():return np.zeros((2,N),dtype='f')
picks,openw,flutes,hums,strings,halo=(blank() for _ in range(6))
def put(bus,at,x,p=0):
 i=round(at*sr);j=min(N,i+len(x));a=max(0,i)
 if j>a:bus[:,a:j]+=np.sqrt(np.array([[1-p],[1+p]]))*x[(a-i):(j-i)]
def timbre(x,peaks):
 # Coupled resonances, with a parallel direct bridge path
 z=x.copy()
 for f,q,g in peaks:z+=g*s.lfilter(*s.iirpeak(f,q,fs=sr),x)
 return z
body=[(211,4.3,.58),(318,7,.53),(437,6.3,.26),(572,11,.66),(785,11,.84),(1075,8,.48),(1603,14,.68),(2753,6,.43),(4390,4,.29)]
def pick(at,key,d,level,pan=-.08,turn=(),vib=.027,hard=.65,openstring=False,brush=False):
 t=grid(d); master,slide=motion(t,turn)
 pickAt=r(.136,.235) if not openstring else r(.19,.298)
 warm=env(t,.24,.57);w=tau*(r(4.42,5.77)*t+.069*np.sin(9*t)+.019*drift(t,9))
 bend=master+vib*warm*np.sin(w+r(-1,1))*(1-.86*slide)+.008*drift(t,12)
 bend+=.093*hard*np.exp(-t*26)+.027*np.exp(-t*4)-.018*env(t,.6,1.93)
 freq=pitch(key+bend)
 k=phase(freq)
 # Stiffness affects the shorter string's partials more than the open strings.
 B=r(.000012,.000034)*(1 if openstring else 1.29)
 u=r(.66,1.08)
 gain=1.22 if openstring else 1
 sig=np.zeros_like(t)
 for j in range(1,min(53,int(15600/freq.max()))):
  life=gain*(1.12/(1+.44*(j-1)**.86)+.019)
  length=min(len(t),int((life*6+.04)*sr));a=t[:length]
  # Displacement at the strike, bridge velocity, losses near the nut, mode splitting.
  strength=(np.sin(j*pickAt*np.pi)/np.sin(pickAt*np.pi))/(j**(1.26-.31*hard))
  strength*=r(.79,1.17)*np.exp(-(.033+.068*(1-hard))*(j-1))
  h=j*np.sqrt(1+B*(j*j-1))
  phi=k[:length]*h
  attack=env(a,0,(.0016+.0016*u)/(j**.25))
  stretch=.71+.39*np.exp(-a/.13)
  angle=r(-.23,.23)+.5
  e=attack*np.exp(-a/life)*(1-.31*slide[:length]*(j>2))
  u1=np.sin(phi+angle)
  u2=np.sin(phi*(1.+r(.00057,.0018))+.37+angle)
  sig[:length]+=strength*e*((.71*stretch)*u1+.32*u2)
 # Finger, nail and string noise. A noisy left hand is heard only while moving.
 nail=noise(t,1050,7820)*decay(t,.00017,.0041)*(.14+.23*hard)
 bridge=noise(t,487,2309)*decay(t,.00023,.013)*(.138+.11*hard)
 dry=sig+bridge+nail+noise(t,1707,4981)*slide*.0091*np.exp(-t*2.4)
 y=timbre(dry,body)
 y=lpf(y,5290.+hard*4430)
 y*=env(t,d,d-min(.28,d*.31))
 y*=level/(volume(y[:int(.142*sr)])+.000001)
 dest=openw if openstring else picks
 put(dest,at,y,pan)
 if brush:
  put(dest,at+.0091,.21*np.interp(t*r(.997,.999),t,y)*env(t,d,d-.07),pan*.33+.25)
 if not openstring:
  # Resonance sympathetically excited by the pluck and its ornaments.
  for m in (50,57,62,69,74):
   hz=pitch(m); tl=grid(min(2.15,d+.67));interval=abs((key-m+6)%12-6)
   v=(.032+.067*np.exp(-interval*1.52))*np.sin(tau*hz*tl+1.2)*decay(tl,.038,.73)
   put(halo,at+.011,level*v*env(tl,tl[-1],tl[-1]-.33),r(-.6,.6))
def base(at,key,d,vol,pan=.34,hard=.41):
 pick(at,key,d,vol,pan,(),.009,hard,True,True)
def chord(at,pitches,vol,d=2,delta=.08,pan=.36):
 for i,m in enumerate(pitches):base(at+delta*i+r(.001,.016),m,d*(1-i*.076),vol*(1-.149*i),pan-.109*i,r(.21,.64))
def flute(at,key,d,amp,glide,amplitude,pan=.19):
 t=grid(d);b,tr=motion(t,glide);m=shape(t,amplitude)
 m=m*env(t,0,.081)*env(t,d,d-.16);air=np.sqrt(m)
 jitter=drift(t,82)*.013+drift(t,17)*.019+drift(t,5)*.022
 w=tau*(4.61*t+.108*np.sin(4*t)+.024*drift(t,5))
 vib=.094*np.sin(w+2)*env(t,.27,.89)*(1-.47*tr)
 hz=pitch(key+b+jitter+vib-.328*np.exp(-t*19)-.234*(1-m)*env(t,d-.29,d))
 ph=phase(hz);am=m*(1+.042*np.sin(w)+.026*drift(t,15))
 f=np.sin(ph)+(.109+.36*m)*np.sin(2*ph+.89)+(.018+.18*m*m)*np.sin(3*ph+.32)+.062*m*np.sin(4*ph+.59)+.025*np.sin(5*ph)
 tone=noise(t,764,4648)*(.062+.043*np.cos(ph*.996))+.043*noise(t,3320,7417)
 edge=noise(t,550,1500)*(.132*decay(t,.024,.139)+.046*tr*air)
 x=amp*(am*f+1.29*tone*air+1.13*edge)*env(t,d,d-.041)
 put(flutes,at,x,pan)
 h=grid(.245)
 put(flutes,at-.196,noise(h,920,4331)*amp*.047*np.sin(np.pi*h/.245)**2,pan)
def hum(at,key,d,amp,glide,levels,pan=.08):
 # Nasal murmur with opening and closing lips. A nonuniform glottal cycle excites
 # the nasal and vowel formants independently of the plucked melody.
 t=grid(d);bend,tr=motion(t,glide)
 a=shape(t,levels)*env(t,0,.138)*env(t,d,d-.245)
 vibr=np.sin(tau*(5.11*t+.084*np.sin(4.1*t))+.17*drift(t,13))*.102*env(t,.32,.94)
 freq=pitch(key+bend+vibr*(1-.67*tr)+.036*drift(t,6)+.013*drift(t,96)-.018*t)
 ph=phase(freq);v=env(t,.18,.92)*env(t,d-.43,d-1.12)*(.69-.21*np.sin(3.73*t))
 voice=t*0
 for j in range(1,20):
  nu=freq*j;f0=(1.3-.57*v)*np.exp(-((nu-268)/169)**2)
  f1=(.13+.81*v)*np.exp(-((nu-450-146*v)/146)**2)
  f2=(.095+.28*v)*np.exp(-((nu-1060-88*v)/225)**2)
  f3=.076*np.exp(-((nu-2420)/357)**2)
  val=(.228+.86*f0+f1+f2+f3)/j**.83
  voice+=val*np.sin(ph*j+.48*np.sin(1.23*j)+.09*j)
 voice+=.037*noise(t,400,1977)+.009*noise(t,1931,6208)
 voice*=a*(1+.03*drift(t,22)+.036*np.sin(31*t))
 put(hums,at,voice*amp,pan)
def bow(at,key,d,amp,levels,turn=(),p=0,parts=3):
 # Bowed voices, independent bow envelopes, pressure changes and inharmonicity.
 t=grid(d);b,tr=motion(t,turn);a=shape(t,levels)*env(t,0,.24)*env(t,d,d-.51)
 for j in range(parts):
  w=tau*(r(4.4,5.2)*t+.089*np.sin(t*3.91+j)+r(.18,.88))
  hz=pitch(key+b+(j-.5*(parts-1))*.039+.014*drift(t,7)+.036*drift(t,2)+.059*np.sin(w)*env(t,0,.73))
  u=phase(hz)
  col=a*(1+.12*np.sin(r(1.23,3.1)*t+j)+.041*drift(t,14))
  q=0*t
  for h in range(1,23):
   pos=r(-1,1)
   amp1=(1.05+.17*np.cos(.69*h+2.7*t*.93+pos))*(.11+.73*col)*r(.64,1.22)/h**1.32
   q+=np.sin(h*u+r(-1,1)+.31*pos*np.sin(t*1.14+h))*amp1
  q+=.021*noise(t,189,998)+.018*noise(t,842,3961)
  q=timbre(q,[(127,4,.25),(244,7,.44),(486,5,.19),(825,4,.26)])
  put(strings,at+r(.0,.031),q*amp*col/np.sqrt(parts),p+r(-.34,.34))
def room(x,d,gain,pre,shine):
 # Dual return across water and a soft, frequency-dependent diffuse tail.
 t=grid(d);out=x.copy();src=x*.76+x[::-1]*.24
 for ch in (0,1):
  h=(noise(t,139,shine)*np.exp(-t*7/d)+.63*noise(t,162,1084)*np.exp(-t*5/d))*env(t,pre,pre+.094)*env(t,d,d-.21)
  h/=np.linalg.norm(h)
  for delay,g in [(pre+.009,.67),(pre+.083,.459),(pre+.161,.325),(pre+.288,.231),(pre+.443,.126)]:
   h[round((delay+r(-.006,.006))*sr)]+=g
  out[ch]+=s.oaconvolve(src[ch],h,mode='full')[:N]*gain
 return out
def play():
 # A short brush of the open strings, then space for the taps. First contact
 # with the float is also the point at which the main phrase opens.
 base(0,50,2.59,.026,-.19,.34)
 base(.068,57,2.14,.016,.32,.28)
 pick(.148,62,1.14,.021,.14,[(.14,.36,.25)],.023,.34)
 pick(1.861,69,1.62,.049,-.138,[(.176,.393,1.82),(.412,.687,-.01),(.847,1.21,-1.06)],.037,.57,brush=True)
 pick(2.984,66,1.22,.040,-.089,[(.186,.259,.79),(.279,.424,-.034)],.05,.56)
 pick(3.708,64,1.44,.036,-.121,[(.23,.51,-.18),(.518,.785,-1.34)],.07,.45)
 pick(4.587,62,1.91,.048,-.107,[(.083,.218,.08),(.55,.92,-.01)],.043,.65,brush=True)
 chord(4.517,[38,50,57],.014,2.53,.092,.34)
 bow(.012,50,5.97,.0105,[(0,.1),(1.14,.36),(3.46,.88),(4.44,.59),(4.81,.83),(5.86,0)],p=-.29,parts=2)
 hum(2.277,57,3.43,.021,[(.04,.32,.19),(.35,.6,-.02),(.82,1.11,-2.99),(1.38,1.65,-5.02),(1.97,2.31,-7.01),(2.91,3.38,-7.27)],[(0,0),(.64,.74),(1.34,.62),(1.67,.85),(2,.5),(2.44,1),(2.94,.71),(3.43,0)],.16)
 # Answer on a single breath. The inhalation is hidden in the wind.
 chord(5.36,[45,52,57],.015,2.41,.147)
 flute(5.729,64,3.379,.051,[(.024,.158,1.96),(.375,.67,4.94),(.91,1.141,7.04),(1.26,1.63,5.07),(1.81,2.023,2.82),(2.06,2.257,2.04),(2.39,2.68,.04),(2.76,3.23,-2.14)],[(0,0),(.29,.74),(.71,.97),(.85,.82),(1.11,.63),(1.35,.94),(1.73,.85),(1.99,.43),(2.25,.87),(2.58,.73),(2.86,.6),(3.06,.47),(3.376,0)],.167)
 base(6.499,62,1.95,.017,-.3,.31)
 chord(7.64,[43,50,59],.0164,2.56,.091,.22)
 base(8.397,57,1.68,.011,-.31,.34)
 # Netted fish, basket, pause, then the release. Avoid a pick transient over the landing.
 pick(8.841,62,.64,.022,-.09,[(.11,.284,1.9)],0,.49)
 pick(9.181,66,.495,.031,-.15,[(.102,.23,1.011)],0,.57)
 pick(9.571,69,1.29,.044,-.117,[(.051,.193,-.02),(.32,.627,2.98),(.68,.964,1.92),(.986,1.196,.013)],.051,.64,brush=True)
 chord(9.603,[43,50,55],.0134,2.4,.142,.17)
 pick(10.527,69,.784,.025,-.095,[(.09,.18,-1.95),(.19,.31,-.062)],.019,.37)
 pick(11.467,66,.969,.035,-.097,[(.168,.217,.91),(.24,.427,-.09)],.058,.55)
 pick(12.066,64,.863,.031,-.135,[(.383,.627,-.14)],.048,.49)
 base(12.46,57,1.049,.012,.32,.36)
 pick(12.863,62,.775,.031,-.132,[(.172,.328,.12)],.062,.35)
 hum(9.257,54,4.14,.022,[(.01,.26,1),(.38,.809,4.97),(1.06,1.42,5.14),(1.51,2.06,0),(2.61,2.83,-1.97),(3.31,3.61,-3.98)],[(0,0),(.35,.68),(.93,.91),(1.27,.71),(1.65,.64),(2.13,.45),(2.51,.93),(3.12,.68),(3.69,.46),(4.14,0)],.09)
 bow(8.071,50,5.51,.012,[(0,0),(1.38,.9),(2.7,.6),(3.89,1),(5.3,0)],p=-.29,parts=2)
 # Two overtones left suspended with the returning drips.
 base(13.686,74,.917,.0083,.41,.31)
 base(13.966,81,.736,.0053,.16,.31)
 # As the fish scatter, the bass steals in. The next phrase passes to the 
 # lower strings. Three notes, cut off by the storm.
 bow(14.694,38,6.32,.026,[(0,0),(.51,.37),(1.23,.9),(2.59,.57),(3.87,.87),(4.38,.57),(5,.8),(6.27,.07)],[(1.81,3.95,-.28),(4.45,6.18,-2.02)],-.09)
 bow(15.46,45,4.87,.013,[(0,0),(1.58,.78),(3.06,1),(4.79,.0)],[(1.3,4.43,-.42)],.25,2)
 pick(15.879,57,1.91,.039,-.17,[(.28,.79,1.23),(.88,1.42,-.18)],.086,.46)
 pick(17.077,54,1.75,.031,-.16,[(.227,.84,-1.01)],.061,.66)
 base(17.958,52,1.87,.026,.23)
 # A bow catches as he takes the oar. The last melodic line is carried by air.
 bow(19.071,36,4.48,.023,[(0,0),(.99,.92),(1.96,.36),(2.97,1),(4.38,.08)],[(2.73,4.13,-1.78)],.22)
 bow(19.404,48,4.17,.017,[(0,0),(.901,.68),(1.97,.96),(2.92,.33),(3.582,.91),(4.1,.07)],[(2.11,3.76,-2.03)],-.32)
 hum(19.15,57,5.35,.025,[(0,.79,-.15),(.83,1.36,-2.03),(2.18,2.61,-4.01),(2.97,3.64,-5.08),(3.97,5.19,-7.1)],[(0,0),(.54,.44),(1.38,.76),(2.28,.47),(2.71,.85),(3.92,1),(5.29,0)],.12)
 flute(19.857,69,3.258,.04,[(.046,.37,2.918),(.73,1.16,1.92),(1.23,1.76,-.18),(2.44,3.14,-2.18)],[(0,0),(.53,.78),(.94,1),(1.51,.58),(2.07,.9),(2.42,.72),(3.2,0)],-.18)
 bow(21.37,34,6.68,.037,[(0,0),(.84,.76),(1.27,.32),(2.48,.91),(2.83,.7),(3.73,.37),(4.44,.97),(5.32,1),(6.62,.016)],[(2.39,3.64,-1),(4.19,6.48,-3.47)])
 bow(21.661,53,5.03,.018,[(0,0),(1.46,.58),(2.51,.51),(3.31,.93),(4.9,.0)],[(1.64,3.32,-1.021),(3.52,4.93,-3.02)],-.17)
 pick(23.44,57,1.44,.034,-.23,[(.119,.51,-1.59),(.696,.9,-.91)],.041,.72)
 pick(24.823,53,1.52,.034,-.28,[(.21,.71,-1.097)],.04,.61)
 bow(24.421,45,3.82,.018,[(0,0),(.72,.49),(1.18,.68),(2.21,1),(3.58,0)],[(1.25,3.42,-4.01)],.21,2)
 # After the oar he is alone. Only at dawn, three notes with no D beneath them.
 hum(37.979,57,6.41,.032,[(0,.55,-.52),(.57,1.17,.015),(1.53,1.95,1.84),(2.21,2.59,.026),(3.12,3.76,-2.96),(4.44,5.23,-4.986)],[(0,0),(.8,.47),(1.5,.97),(2.37,.69),(3.01,.47),(3.66,.886),(4.34,.67),(4.92,.59),(5.32,.72),(6.36,.01)],.11)
 bow(38.14,45,6,.009,[(0,0),(1.84,.91),(2.9,.56),(4.09,.93),(5.8,0)],p=-.09,parts=2)
 pick(39.386,69,2.17,.036,-.146,[(.276,.534,1.76),(.61,1.11,-.02),(1.21,1.7,-1.19)],.052,.40,brush=True)
 pick(41.131,66,1.93,.029,-.132,[(.265,.45,.79),(.451,.661,-.048)],.049,.45)
 pick(42.81,64,2.048,.027,-.081,[(.41,.88,-.12),(.96,1.45,-.42)],.044,.31)
 # Only a soft breath in the third note. The tail vanishes ahead of the float.
 flute(42.955,76,1.76,.0085,[(.013,.22,-.02),(.65,1.31,-.18)],[(0,0),(.46,.68),(.86,.33),(1.24,.22),(1.74,0)],.24)
 groups={'plucked_lead':(picks,2.12,.242,.048,4730),'open_strings':(openw,2.4,.25,.022,4152),
 'reed_air':(flutes,2.37,.309,.071,4801),'wordless':(hums,3.29,.391,.079,4202),
 'bowed':(strings,2.18,.257,.044,3160),'resonance':(halo,2.92,.44,.063,3922)}
 total=blank();t=grid(50)
 gate=(1-env(t,26.37,27.59)+env(t,37.48,37.979))*env(t,44.734,43.915)
 for name,(src,dur,mix,predelay,bright) in groups.items():
  a=room(src,dur,mix,predelay,bright)
  a=(hpf(a,32)*gate).astype('f')
  np.save(D/(name+'.npy'),a)
  print(name,round(peak(a),3),round(volume(a),4),flush=True)
  total+=a
 np.save('audio/orchestra.npy',total)
 wav.write('audio/demo.wav',sr,np.int16((total.T/max(.25,peak(total))*.84)*32767))
if __name__=='__main__':play()
