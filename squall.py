# Score the second movement on the same clock, preserving the original calls and Foley.
from sound import *
import sound as lib
from scipy.io.wavfile import read
N=64*sr
lib.N=N
T=np.arange(N)/sr;lib.T=T
R=np.random.default_rng(694331)
lib.R=R;lib.rand=R.uniform;rand=R.uniform
mats={key:blank() for key in stems}
water,wind,rain,thunder,wild,wood,cloth,music=list(mats.values())
for k,a in mats.items():setattr(lib,dict(insects_birds='wild',human='cloth',wood_rope='wood',score='music').get(k,k),a)
wet=S(37.97,44.42,T)
load=S(30.16,39.5,T)*.37+S(39.2,48,T)*.37+S(45.1,55.7,T)*.26
g=.83+load*.83-.32*S(33,34.8,T)+.48*S(36,39,T)
spectrum(water,82,365,1.83,.016+load*.018,.84)
spectrum(water,390,1320,3.9,.006+load*.007,.92)
spectrum(water,1640,6260,10,.0027+load*.002,.89)
spectrum(wind,55,227,1.43,.020*g,.89)
spectrum(wind,266,805,2.42,.010*g,.97)
spectrum(wind,1250,3450,3.12,.0042*g,.98)
for a,d,p,l in [(30.023,2.6,-.76,.064),(30.23,2.15,.73,.055),(33.11,2,.05,.024),(35.83,3,.41,.041),(37.77,3.1,-.62,.056),(40.59,3.4,.39,.038),(44.1,2.7,-.53,.046),(47.07,3,-.77,.091),(47.26,3.36,.78,.076),(51.23,3.1,-.36,.044),(54.69,2.91,.37,.055),(56.51,2.1,-.4,.076)]:
    burst(wind,a,d,92,463,l,p,.11,.39,5)
    burst(wind,a,d,690,2230,l*.41,p,.13,.31,6)
    burst(wind,a+.05,d,2440,7710,l*.22,p,.139,.31,21)
    t=clock(d);f=305+rand(-114,91)+51*np.sin(t*2)+flutter(t,7)*9
    emit(wind,a,np.sin(2*pi*np.cumsum(f)/sr)*e(t,.18,d*.32)*l*.113,p)
for j in range(162):
    a=rand(29.52,62)
    wash(a,rand(-.94,.94),rand(.25,1.16),rand(.003,.016)*(1+S(32,52,a)),rand(.55,1.16))
for a in [30.57,31.48,32.63,36.71,38.66,40.27,42.11,43.41,44.38,45.69,46.12,47.11,48.02,50.26,52.17,53.25,54.26,56.45,59.37,61.08,63.16]:
    wash(a,rand(-.42,.31),rand(.65,1.31),rand(.017,.041))
spectrum(rain,270,1710,3.5,.0038+.015*wet,.92)
spectrum(rain,1640,4780,5.2,.0028+.012*wet,.99)
spectrum(rain,4400,9600,6,.0008+.0063*wet,.97)
for a in [38.03,38.191,38.54,38.88,39.27,39.62,39.8,39.991]+sorted(rand(40,64,1220)):
    amp=rand(.003,.019)*(.82 if a>40 else 1.47);p=rand(-.91,.91)
    if rand()<.35:
        knock(a,amp,rand(1.65,3.6),p)
    else:
        burst(rain,a,rand(.024,.07),rand(1080,2307),rand(4790,9140),amp,p,.027,.19)
        if a<42:bubbles(a,p,amp,3,.013,730)
for a,amp,p in [(42.382,.91,-.38),(49.09,1,.23),(55.264,.69,-.28)]:
    burst(thunder,a,.64,63,259,.062*amp,p,.046,.32,11)
    burst(thunder,a+.068,.92,164,1056,.044*amp,p,.064,.27,17)
    for j,d in enumerate([0,.12,.22,.446,.63,.907,1.25,1.61,1.87,2.39,2.92]):
        q=rand(-.79,.79);power=amp*rand(.73,1.21)*(1-.62*S(.45,2.93,d))
        burst(thunder,a+d,rand(1.61,3.12),39,99,.079*power,q,.047,.34,6)
        burst(thunder,a+d+.03,rand(1.15,2.61),76,231,.038*power,q,.055,.37,11)
        burst(thunder,a+d+.032,1.73,201,812,.019*power,q,.05,.21,18)
for a,d,s,f in [(30.17,.86,.041,181),(31.1,.41,.039,199),(32.49,.71,.041,217),(33.31,.42,.037,185),(34.68,.59,.039,247),(35.9,.68,.037,205),(44.72,.89,.069,126),(46.71,.87,.063,179),(47.45,.77,.067,157),(49.74,.92,.061,194),(50.52,.83,.066,131),(52.61,.47,.055,236),(53.32,.98,.064,166),(54.91,1.01,.076,168),(55.47,.81,.048,184),(56.41,.87,.071,144),(57.1,1.04,.101,121),(58.69,1.06,.059,96)]:
    creak(a,d,s,f)
for a in [30.08,30.48,31.13,32.24,33.69,34.31,47.26,47.66,48.77,49.3,51.82,55.44,56.98,57.25]:
    burst(cloth,a,.72,329,3018,.027,.1,.109,.31,24)
for a,pwr,k in [(31.32,.031,1.56),(31.39,.029,1.96),(33.43,.041,.89),(33.68,.037,1.19),(34.33,.031,1.25),(47.42,.065,.78),(48.76,.06,.67),(50.04,.054,.79),(55.14,.066,.62),(55.68,.071,.74),(57.22,.072,.81),(57.39,.049,1.13),(58.75,.09,.54)]:
    knock(a,pwr,k)
wash(31.46,.26,.61,.041)
for i,a in enumerate([35.97,37.87,39.94,41.56,43.34,45.23,46.82]):
    wash(a,.13,1.16,.047+i*.003,1.19)
    creak(a+.14,.54,.039+i*.002,238-i*9,.04)
    knock(a+.193,.031,1.21)
    burst(wood,a+.25,.54,412,1841,.017,-.11,.1,.3,32)
    wash(a+.74,-.17,.49,.029+i*.002)
    bubbles(a+.92,-.22,.018,20,.32,422)
for at,p,d,gain in [(47.31,-.29,1.5,.072),(49.436,.38,.63,.072),(55.021,-.18,1.72,.104),(55.28,.28,1.38,.068),(56.82,-.23,1.25,.097),(58.125,.17,1.14,.145),(58.184,.19,1.67,.109),(58.86,-.21,1.17,.103),(59.154,.04,1.29,.087),(61.24,.13,.56,.041),(62.246,-.12,.52,.044),(63.28,-.02,.93,.073)]:
    wash(at,p,d,gain,1.32)
    burst(water,at+.028,d,61,216,gain*.91,p,.056,.38,11)
bubbles(58.139,.11,.078,109,.97,98)
bubbles(59.057,-.16,.064,94,1.16,103)
bubbles(63.516,.26,.071,34,.54,158)
# One short, wet intake of air, with narrow resonant bands in turbulent breath
t=clock(.71);breath=band(len(t),340,1400)+.68*band(len(t),1410,3190)+.57*band(len(t),585,771)
ph=2*pi*np.cumsum(119+42*np.sin(5.87*t)+flutter(t,35)*4)/sr
voice=(np.sin(ph)+.42*np.sin(2*ph+.82)+.26*np.sin(4*ph))*S(0,.103,t)*S(.427,.16,t)
emit(cloth,61.531,(breath*.039+voice*.037)*(e(t,.073,.28)+.32*e(t,.012,.051))*(1+.23*flutter(t,26)),.07)
# Bowed string retains the first movement's terminal pitch and strains downwards.
t=clock(24.7)
f=103.8-6*S(1,6,t)-11*S(6,14,t)-12*S(13,22,t)+flutter(t,5)*.35
ph=2*pi*np.cumsum(f)/sr
bow=np.sin(ph)+.53*np.sin(ph*2+.48)+.25*np.sin(ph*3+1.34)+.12*np.sin(ph*5+.3)+.053*band(len(t),280,1679)
emit(music,29.42,bow*(.011+.009*S(0,5,t)+.005*S(12,18,t))*S(24.39,20.5,t)*(.99+.16*flutter(t,4)),.09)
wood[:]=verb(wood,.5,.125,[(.046,.51),(.094,.29)])
# Blend untrimmed stems through the review boundary. Alternate between open air and the waterline.
sub=S(58.46,59.34,T)*(1-S(60.92,61.36,T))+S(62.78,63.63,T)
dry=1-S(29.45,30,T)
for k,a in mats.items():
    a*=np.sqrt(1-dry)
    a[:,:30*sr]+=stems[k]*np.sqrt(dry[:30*sr])
    if k not in ('score','human','insects_birds'):
        filt=sg.sosfilt(sg.butter(3,490 if k=='water' else 269,fs=sr,output='sos'),a)
        a*=1-sub*.984
        a+=filt*sub*(.85 if k=='water' else .18)
    print(k,size(a),np.max(abs(a)),flush=True)
# Ride the opening and a single breath for small speakers, keep the storm below fatigue.
opening=1+.66*(1-S(7,27,T))
gasp=S(61.23,61.53,T)*S(62.37,61.93,T)
for k,a in mats.items():
    a*=opening
    if k=='human':a*=1+2.85*gasp
    if k=='wood_rope':a*=1+.32*S(30,37,T)
    if k=='rain':a*=1-.25*S(36,41,T)
    if k=='wind':a*=1-.22*S(33,42,T)
    if k=='score':a*=1+.47*S(29,33,T)
    if k in ['wind','water','rain','thunder']:a*=1-.46*gasp
    wav('audio/'+k+'.wav',a)
fade=(.02+.98*S(0,.084,T))*S(64,63.87,T)
mix=sg.sosfilt(sg.butter(2,33,btype='highpass',output='sos',fs=sr),sum(mats.values()),axis=1)*fade
def printmaster(buf):
    gain=10**((-15.91-measure(buf))/20)
    out=.758*np.tanh(buf*gain/.758)
    out*=10**((-16.-measure(out))/20)
    return out,gain
master,gain=printmaster(mix)
wav('audio/master.wav',master)
wav('audio/ambience.wav',.758*np.tanh((mix-music*fade)*gain/.758))
wav('audio/Call_on_the_Meghna.wav',music*fade*.72/np.max(abs(music)))
