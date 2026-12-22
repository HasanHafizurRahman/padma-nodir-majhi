"""Prepare seven location sound buses with the longer source clock and edit handles.
Run mix.py afterwards to cut them to the final picture and balance the eight stems.
"""
from acoustic import *
import acoustic as A
import json
import performance
import scipy.ndimage as nd
from scipy.io.wavfile import read
from performance import timbre,room
from pathlib import Path
A.N=N=performance.N=55*sr
T=A.T=clock(55)
E=Path('audio/edit');E.mkdir(exist_ok=True)
O=Path('audio/stems');O.mkdir(exist_ok=True)
# Read the picture clock, including the overlaps of incoming and outgoing location sound.
c=Path('clock.h').read_text()
def edges(name):return list(map(int,re.search(name+r'\[\]=\{(.*?)\}',c)[1].split(',')))
ed,wr=edges('ed'),edges('world')
assert ed[-1]==1314
def cut(src):
 x=blank()
 pads=[0,.21,.0,.29,.162,.136,.15,.18,.42,.18,.192,0]
 for i in range(len(wr)):
  l=int(pads[i]*sr);r=int(pads[i+1]*sr)
  a=ed[i]*2000-l;b=ed[i+1]*2000+r
  offs=(wr[i]-ed[i])*2000
  frag=src[:,a+offs:b+offs].copy()
  if l:frag[:,:2*l]*=np.sin(pi*.5*S(0,1,np.linspace(0,1,2*l)))
  if r:frag[:,-2*r:]*=np.cos(pi*.5*S(0,1,np.linspace(0,1,2*r)))
  x[:,a:b]+=frag
 return x
def shape(*pairs):return np.interp(T,*np.asarray(pairs).T).astype('f')
def window(a,b,c,d):return S(a,b,T)*S(d,c,T)
def lp(x,f,order=2):return sg.sosfilt(sg.butter(order,f,fs=sr,output='sos'),x).astype('f')
def body(x):return sg.sosfilt(sg.butter(2,32,fs=sr,btype='highpass',output='sos'),x).astype('f')
def le(x):
 log=sp.run('ffmpeg -v info -hide_banner -nostats -threads 1 -f f32le -ar 48000 -ac 2 -i - -af ebur128=peak=true -f null -'.split(),input=np.asarray(x.T,'<f4').tobytes(),capture_output=True,check=True).stderr.decode().split('Summary:')[-1]
 return float(re.search(r'I:\s+([-0-9.]+)',log)[1]),float(re.search(r'Peak:\s+([-0-9.]+)',log)[1])
def save(x,path):
 sp.run(f'ffmpeg -nostdin -v error -threads 1 -f f32le -ar 48000 -ac 2 -i - -af aresample=out_sample_fmt=s32:output_sample_bits=24:dither_method=triangular -c:a pcm_s24le -y {path}'.split(),input=np.asarray(x.T,'<f4').tobytes(),check=True)
def ripple(at,p,gain,n=12,d=.4,base=409):
 # Minnaert-like rising bubble sweeps. A given marking is paired with a two-drip cadence.
 for i in range(n):
  f=rand(590,1980) if i else base
  dt=rand(.01,d) if i else 0.
  time=rand(.011,.024)*(487/f)**.68
  t=clock(7*time)
  ph=2*pi*f*(t+.006*(np.exp(-45*t)-1)+t*t*rand(.31,1.02))
  y=(np.sin(ph)+.141*np.sin(2.04*ph+.41)+.074*band(len(t),1320,4400))*e(t,.0004,time)
  emit(A.water,at+dt,y*gain*(rand(.12,.51) if i else 1.02),p+rand(-.1,.1))
def float_hit(at,force,mult,p,wet=0):
 # Hollow strake, secondary rattle, wetted cork. Both contacts use the same body at dawn.
 t=clock(.63)
 v=np.zeros_like(t)
 for f,d,g in [(122,.124,.237),(218,.077,.93),(347,.057,.43),(458,.046,.52),(573,.033,.684),(861,.042,.36),(1331,.017,.29),(2530,.009,.086)]:
  v+=g*e(t,.00056,d*(1-.18*wet))*np.sin(2*pi*f*mult*(t+.00029*(1-np.exp(-164*t)))+rand(-.27,.11))
 v+=band(len(t),330,4102)*e(t,.00019,.0062)*.62+band(len(t),165,844)*e(t,.00062,.027)*.42
 v+=.118*band(len(t),2646,6882)*e(t,.00024,.009)
 emit(A.wood,at,v*force,p)
 burst(A.wood,at+.023,.16,184,678,force*.19,p,.024,.21,14)
 burst(A.water,at+.009,.231,1023,4466,.079*force,p,.071,.221,18)
 ripple(at+.045,p,.10*force,4,.16)
def make():
 buses={k:cut(np.load('audio/parts/'+k+'.npy',mmap_mode='r')) for k in ['water','wind','rain','thunder','wood_rope','human','insects_birds']}
 water,wind,rain,thunder,wood,person,birds=buses.values()
 A.wood=wood;A.water=water
 # Early room on the sound stage for the wood, the catch and the short hush.
 # Clear out the old tap take and replace the missed wood contacts on the new clock.
 wood*=shape((0,0),(6.77,0),(7.85,.43),(10.92,.26),(12.9,.31),(13.64,.59),(14.02,.42),(16,.17),(17.16,0),(18.72,0),(18.92,.54),(22,.57),(25.23,.68),(31.8,.58),(34.4,.83),(36,.72),(37.27,.98),(38.5,.87),(41.46,.37),(42.64,.24),(44.5,.18),(49.18,.09),(49.3,0),(53,0),(53.5,.31))
 person*=shape((0,0),(6.8,0),(7.8,.41),(13.14,.31),(15.65,.57),(16.2,0),(18.9,.14),(23.8,.64),(36.72,.48),(38,.65),(39.62,.7),(40.03,.84),(40.95,.73),(42.24,.42))
 wind*=shape((0,.13),(6.51,.12),(6.87,.32),(7.6,.23),(8.81,.078),(14.89,.073),(16.92,.053),(17.34,.003),(17.89,.007),(18.42,.22),(19.61,.18),(21.7,.23),(24,.29),(27.71,.32),(31.26,.41),(33.35,.38),(36.46,.5),(38,.41),(39.65,.14),(41.03,.33),(42,.062),(42.88,.43),(47.1,.27),(49.5,.11),(50.64,.18),(53,.48))
 rain*=shape((0,0),(19,0),(21.76,.063),(25,.25),(30,.431),(34,.63),(35.45,.35),(37.1,.67),(38.26,.31),(40.21,.41),(41.72,.19),(42.55,0))
 water*=shape((0,.312),(1.36,.23),(2.38,.324),(5.46,.314),(7.4,.52),(8,.27),(12,.23),(12.92,.57),(13.84,.35),(15.94,.195),(16.128,.59),(16.63,.32),(17.3,.156),(17.72,.071),(18,.12),(18.8,.44),(22.94,.57),(24.36,.61),(28.46,.55),(30.72,.74),(32.28,.71),(33.23,.682),(35.13,.54),(36.3,.41),(37.46,.78),(37.91,.69),(38.29,.41),(39.2,.27),(39.92,.389),(40.62,.41),(41.52,.53),(42.18,.55),(42.71,.6),(44.82,.48),(46.89,.43),(47.97,.39),(49.67,.23),(51.14,.37),(52.78,.69),(54.93,.63))
 # The old jump and final float were on a different action cue.
 water*=1-.84*window(47.174,47.256,48.164,48.57)
 thunder*=shape((0,0),(19.77,0),(21.5,.092),(22.45,.27),(29.65,.18),(30.1,.34),(32.65,.391),(34.54,.23),(35.31,.39),(36.4,.21),(37.72,.19),(39.32,0))
 birds*=shape((0,.831),(2,.78),(5.77,.87),(6.69,.42),(6.98,.18),(41.9,.19),(42.7,1.13),(44.69,.69),(46.28,.47),(47.82,.23),(49.33,.051),(50.83,.044),(52.12,.52),(54.32,.41))
 # A little physical intimacy from the man and the boat.
 for at,f,lev,pan,d in [(1.233,145,.012,.06,.592),(2.815,251,.0071,.19,.372),(4.739,174,.006,-.27,1.092),(8.633,203,.0071,.087,.49),(12.27,166,.009,.12,.92),(15.114,168,.0051,.06,.58),(18.37,191,.013,-.21,1.371),(21.326,136,.013,.039,1.04),(26.12,144,.015,-.09,.759),(32.83,133,.019,.03,1.31),(36.83,102,.022,-.17,.85),(43.055,156,.0096,-.11,1.173),(48.39,121,.005,.11,.71),(52.49,168,.0049,-.16,1.561)]:
  creak(at,d,lev,f,pan)
 for at,p,lev in [(1.14,.149,.0061),(1.728,.23,.0042),(2.739,.177,.0048),(7.78,-.18,.0069),(9.34,.08,.0053),(13.83,.04,.0073),(15.28,.12,.00383),(17.82,.19,.0049)]:
  burst(person,at,.41,321,2064,lev,p,.146,.288,33)
 for at,p,g,m,w in [(17/24,.182,.063,1,0),(26/24,.192,.052,1.022,0),(1199/24,.208,.060,.956,1),(1208/24,.211,.05,.978,1)]:float_hit(at,g,m,p,w)
 for at,vol,p,fr in [(.195,.016,-.25,275),(.49,.021,-.116,457),(1.89,.018,.23,342),(2.71,.01,.24,813),(3.37,.012,.14,644),(6.61,.016,-.31,391),(8.938,.017,.06,316),(11.125,.029,.13,570),(12.695,.025,.15,367),(13.674,.016,.21,706),(14.04,.019,.134,592),(15.044,.017,.204,912),(16.136,.042,.33,514),(16.409,.023,.291,803),(17.042,.014,.134,377),(31.19,.043,.28,152),(33.27,.055,.41,372),(37.917,.067,.151,155),(39.51,.024,-.093,189),(40.57,.023,.018,457),(42.484,.034,-.089,448),(43.179,.024,.219,670),(44.361,.017,-.031,505),(45.88,.011,.239,321),(47.056,.036,-.18,514),(47.328,.021,-.133,803),(48.136,.015,.081,377),(49.16,.0097,.207,521),(51.40,.016,-.16,446),(51.79,.016,.26,975),(53.366,.019,-.266,328),(54.02,.02,-.121,447)]:
  ripple(at,p,vol,9,.32,fr)
 for at,p,vol,n,dt,lo in [(.136,-.216,.011,33,.42,322),(1.9,.269,.008,17,.63,516),(4.036,-.218,.007,21,1.27,353),(8.827,-.26,.011,21,.51,352),(12.88,.15,.013,37,.709,528),(16.13,.18,.018,48,.7,301),(17.317,.149,.007,14,.305,280),(18.08,-.1,.013,34,.573,235),(26.184,-.32,.014,17,.31,187),(37.925,-.12,.051,81,.87,87),(38.53,.219,.022,46,.664,105),(41.78,.31,.031,49,.619,131),(42.271,-.29,.017,24,.45,172),(47.015,-.27,.016,43,.734,301),(51.86,.054,.007,31,1.5,314)]:
  bubbles(at,p,vol,n,dt,lo)
 # The air moves left to right ahead of the front. The fish scatter before the first growl.
 for at,p,d,gain in [(6.61,-.69,1.68,.027),(6.861,.65,1.27,.022),(17.62,-.54,.75,.024),(17.78,.54,.66,.019),(18.67,.41,2.23,.025),(19.76,-.62,2.21,.019),(23.67,-.57,2.36,.018),(23.82,.53,2.2,.026),(28.72,-.62,2.64,.027),(30.97,.49,1.14,.031),(35.73,-.58,1.484,.029),(36.94,.63,1.11,.031)]:
  burst(wind,at,d,69,236,.89*gain,p,.129,.36,9)
  burst(wind,at+.034,d*.93,461,1863,.34*gain,p,.133,.29,11)
  burst(wind,at+.013,d*.71,2208,5488,.136*gain,p,.182,.37,20)
 for at,p,l in [(18.048,-.47,.029),(22.916,.31,.041),(30.572,-.37,.032),(35.011,.67,.022)]:
  for i in range(7):
   d=rand(.074,.36)*i;a=at+d;z=l*rand(.51,1.09)*np.exp(-.78*d)
   burst(thunder,a,rand(1.15,2.86),34,93,z,p+rand(-.21,.19),.049,.329,8)
   burst(thunder,a+.032,rand(1.19,2.13),124,351,z*.447,-p,.079,.441,15)
   if i<3:burst(thunder,a+.031,1.4,481,1505,.115*z,p,.039,.22,12)
 # Strokes, blows, weight shifting, a submerged perspective and the soft end of the thunder.
 for at,d,g,p in [(8.76,.69,.007,.13),(10.682,.52,.011,-.25),(12.815,.76,.012,.23),(16.13,.76,.019,.28),(17.67,.54,.016,.02),(21.073,.89,.017,.31),(24.263,.82,.026,.21),(26.119,.847,.024,.09),(28.2,.86,.02,.02),(30.995,1.28,.046,-.36),(31.19,.96,.031,.34),(33.191,1.09,.036,.37),(34.76,1.68,.049,-.33),(35.09,1.123,.041,.62),(36.59,1.66,.056,-.63),(37.752,1.19,.036,.423),(37.884,.96,.049,.04),(39.747,.66,.027,.17),(40.75,.86,.023,-.26),(41.61,.573,.03,.47),(43.557,.61,.006,-.25),(47.06,.644,.009,-.24),(51.31,.836,.013,.22),(53.139,1.16,.013,-.31)]:
  burst(water,at,d,190,751,.77*g,p,.078,.32,13)
  burst(water,at+.019,d*.67,935,3836,.63*g,-p,.103,.29,19)
  burst(water,at+.047,d*.594,3469,8091,.317*g,p,.097,.316,38)
 # Irregular hollow taps of rain on wood should still be audible on a small speaker.
 for at in [24.21,24.77,25.29,25.547,25.758,26.03,26.59,26.771,27.48]+list(rand(27.5,37.76,121)):
  q=rand(-.68,.7);t=clock(.088);f=rand(481,1186)
  y=(np.sin(2*pi*f*t)+.41*np.sin(2*pi*f*1.7481*t)+.58*band(len(t),491,4881))*e(t,.00021,rand(.004,.011))
  emit(rain,at,y*rand(.0068,.021),q)
 # Sound bridge runs across the time cut, breaking down into drops.
 burst(thunder,41.931,2.08,56,119,.011,.04,.056,.23,6)
 burst(rain,41.81,1.836,1074,4408,.0043,.17,.06,.27,12)
 for at,p,d,g in [(40.917,-.33,.91,.011),(41.639,-.08,.91,.016),(42.018,.276,1.04,.008),(42.21,-.067,1.046,.004)]:
  burst(water,at,d,51,169,g,p,.067,.443,6)
 # Slow, individual wake sounds as the listener recedes from the boat.
 for t,p,n in [(44.02,-.67,2),(45.03,.38,3),(46.823,.51,1),(50.897,-.66,3),(52.041,.42,2)]:
  for q in range(n):
   burst(birds,t+.296*q,.317,349,1433,.0044,p,.281,.19,14)
   burst(birds,t+.296*q+.026,.204,1638,3837,.0026,p,.209,.219,22)
 # Dampen the acoustic horizon under water and briefly isolate the breath.
 mute=window(37.994,38.24,39.31,39.81)+window(41.331,41.934,42.19,42.83)
 for name,x in buses.items():
  if name=='wood_rope':x=room(x,1.17,.115,.034,4156)
  if name=='insects_birds':x=room(x,1.59,.193,.063,5302)
  if name=='water':x=.68*x+.32*lp(x,4788)
  if name in ('water','wind','rain','thunder','wood_rope'):
   x=x*(1-.96*mute)+lp(x,474 if name=='water' else 311,3)*mute*(.6 if name=='water' else .19)
   x*=1-.24*window(39.91,40.037,40.366,40.633)
  if name=='rain':x=.43*x+.57*lp(x,4758)
  if name=='human':x=.74*x+.26*lp(x,3967)
  x=body(x)*S(0,.039,T)*S(55,54.041,T)
  np.save(E/(name+'.npy'),x.astype('f'))
  print(name,round(size(x),4),round(float(np.max(abs(x))),3),flush=True)
def master(bus,path,target):
 # Static gain, gentle peak rounding then a short look-ahead ride. No long release pumping.
 k=10**((target-le(bus)[0])/20);x=bus*k
 x=.98*np.tanh(x/.98)
 x*=10**((target-le(x)[0])/20)
 peaks=nd.maximum_filter1d(abs(x).max(0),size=1519)
 gain=1/np.maximum(1,peaks/.748)
 gain=nd.uniform_filter1d(nd.uniform_filter1d(gain,521),421)
 x*=gain
 x*=10**((target-le(x)[0])/20)
 print(path,le(x),'min_gain',np.min(gain),flush=True)
 save(x,'audio/'+path+'.wav')
 return x
if __name__=='__main__': make()
