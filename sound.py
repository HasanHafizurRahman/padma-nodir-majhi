"""Original offline Foley, acoustic beds and score. Times are seconds on the 24 fps clock."""
import os,sys,subprocess as sp,re
from pathlib import Path
os.chdir(Path(__file__).resolve().parent)
import numpy as np
from scipy import signal as sg
from scipy.io.wavfile import write
R=np.random.default_rng(932713)
rand=R.uniform
sr=48000
N=sr*30
T=np.arange(N)/sr
pi=np.pi
def S(lo,hi,x):
    a=np.clip((x-lo)/(hi-lo),0,1)
    return a*a*(3-2*a)
def G(t):
    return .38*S(7,7.53,t)*(1-S(7.6,9.4,t))+.28*S(7,10,t)+.41*S(11,22,t)+.20*S(18,26,t)-.48*S(24,25,t)*(1-S(26.6,28,t))
def chop(t):return .181+.34*S(7,14,t)+.38*S(12,28,t)+.23*S(26,33,t)
def clock(d):return np.arange(round(sr*d))/sr
def size(a):return float(np.sqrt(np.mean(a*a)+1e-16))
def band(n,lo,hi):
    a=sg.sosfilt(sg.butter(2,[lo,hi],fs=sr,output='sos',btype='band'),R.normal(size=n))
    return a/size(a)
def flutter(t,rate):
    n=int(rate*len(t)/sr)+4
    a=R.normal(size=n)
    b=np.interp(t,np.arange(n)/rate,a)
    return sg.sosfilt(sg.butter(2,rate*.74,btype='lowpass',output='sos',fs=sr),b)
def blank():return np.zeros((2,N),dtype=np.float32)
def emit(track,start,wave,pan=0):
    a=int(round(sr*start));b=min(a+len(wave),N)
    if b<=max(a,0):return
    if a<0:wave=wave[-a:];a=0
    track[0,a:b]+=wave[:b-a]*np.sqrt(1-pan)
    track[1,a:b]+=wave[:b-a]*np.sqrt(1+pan)
def e(t,att,dec):
    return (1-np.exp(-t/att))*np.exp(-t/dec)*S(t[-1],t[-1]*.89,t)
def burst(track,start,dur,lo,hi,amp,pan=0,att=.05,dec=.28,flutterHz=0):
    t=clock(dur)
    a=band(len(t),lo,hi)*e(t,dur*att,dur*dec)
    if flutterHz:a*=np.clip(1+flutter(t,flutterHz)*.57,.06,2.5)
    emit(track,start,a*amp,pan)
def spectrum(track,low,high,mov,amp,width):
    for p,g in [(0,.74),(-width,.47),(width,.47)]:
        a=band(N,low,high)*(1+.28*np.tanh(flutter(T,mov)))
        emit(track,0,a*amp*g,p)
def verb(track,tail,wet,delays):
    t=clock(tail)
    out=track.copy()
    for c in range(2):
        ir=band(len(t),180,4530)*e(t,.038,.19*tail)*S(.043,.12,t)
        ir/=np.linalg.norm(ir)
        for delay,gain in delays:
            ir[int((delay+rand(-.003,.003))*sr)]+=gain
        out[c]+=sg.fftconvolve(track[c]*.75+track[1-c]*.25,ir)[:N]*wet
    return out
water,wind,rain,thunder,wild,wood,cloth,music=[blank() for _ in range(8)]
g=G(T);ch=chop(T)
# The hull displaces water in low swells under a field of shorter capillary events.
spectrum(water,83,410,1.8,.006+.009*ch,.94)
spectrum(water,400,1330,4,.0023+.0044*ch,.87)
spectrum(water,1900,7300,8,.00078+.0026*ch,.81)
def bubbles(at,p,amp,n,spread,low=156):
    for k in range(n):
        f=np.exp(rand(np.log(low),np.log(2400)))
        d=rand(.009,.029)*(380/f)**.48
        t=clock(d*5.1)
        phase=2*pi*f*(t+rand(.032,.126)*t*t/d)
        pulse=(np.sin(phase)+.14*np.sin(phase*2.05))*e(t,.00074,d)
        pulse*=band(len(t),80,1100)*.13+.78
        emit(water,at+rand(0,spread),pulse*amp*rand(.21,.99)*(375/f)**.55,p)
def wash(at,p,d,amp,firm=1):
    burst(water,at,d,150,510,amp*.79,p,.107,.29,16)
    burst(water,at+d*.023,d*.641,420,2200,amp*.66*firm,p,.105,.20,36)
    burst(water,at+.02,d*.84,2400,7530,amp*.32*firm,p,.09,.21,29)
    bubbles(at,p,amp*1.06,int(23*firm),d*.66)
for i in range(126):
    at=rand(-.4,30)
    wash(at,rand(-.88,.88),rand(.22,.94),rand(.0025,.0115)*(.67+.77*chop(at)),rand(.5,1.1))
for a in [.67,2.65,4.77,5.51,7.46,10.9,24.12,26.34,28.65]:
    wash(a,rand(-.42,.38),rand(.56,1.06),rand(.013,.022))
# Seven seconds of insect sound, quickly swallowed by wind
for j in range(14):
    f=rand(2890,5340)
    p=rand(-1,1)
    start=rand(-.5,1)
    while start<12:
        d=rand(.12,.41);t=clock(d)
        freq=f*(1+rand(.005,.013)*np.sin(t*145)+rand(-.024,.024)*t/d)
        mod=np.maximum(0,np.sin(2*pi*rand(17,29)*t))**1.7
        tone=np.sin(2*pi*np.cumsum(freq)/sr)+.081*band(len(t),3210,6000)
        emit(wild,start,.00363*rand(.22,1.44)*tone*mod*S(0,.023,t)*S(d,d-.054,t)*S(10.1,7,start),p)
        start+=d+rand(.1,1.51)
spectrum(wild,4180,6530,5,.00049*S(9.9,7,T),.98)
# Widely spaced frogs on the bar
for start in [.67,3.33,3.62,6.54,8.83]:
    t=clock(.26)
    a=(1+.73*np.sin(2*pi*31*t))*e(t,.029,.073)
    ph=2*pi*(590*t-194*t*t)
    emit(wild,start,(np.sin(ph)+.56*np.sin(1.96*ph))*.0049*a,-.59)
# Rustle sweeps from left to right. Preserve a little of the hush at 25 s.
spectrum(wind,50,240,1.53,.0018+.021*g,.87)
spectrum(wind,231,783,2.34,.00071+.012*g,.93)
spectrum(wind,876,3700,3.1,.00045+.0063*g,.96)
for at,d,p,power in [(7,1.94,-.77,.040),(7.161,1.66,.59,.031),(9.57,2.53,.22,.013),(12.53,2.4,-.6,.016),(14.92,3.5,.62,.015),(18.57,2.6,-.33,.016),(20.73,4.6,-.19,.022),(26.47,3.94,.45,.025)]:
    burst(wind,at,d,129,548,power,p,.095,.32,4)
    burst(wind,at,d,2100,7690,power*.39,p,.048,.28,15)
    for j in range(38):
        burst(wind,at+rand(0,d*.68),rand(.03,.23),rand(800,2800),rand(4200,9300),rand(.06,.33)*power,p,.157,.28)
spectrum(rain,325,2900,2.9,.0045*S(23.25,30,T),.96)
spectrum(rain,2300,5530,3,.0022*S(24,30,T),.87)
# The float knocking against the curved strakes. Reusable dry mode bank.
def knock(at,power,tone=1,p=-.055):
    t=clock(.4)
    y=band(len(t),610,4490)*e(t,.00032,.004)*.51
    for freq,dec,amp in [(173,.058,.51),(341,.048,1),(481,.029,.61),(824,.038,.34),(1155,.023,.28),(1738,.014,.11)]:
        y+=np.sin(2*pi*freq*tone*t+.8)*e(t,.00123,dec)*amp
    emit(wood,at,y*power,p)
knock(1.49,.060);knock(1.854,.049,1.034)
def creak(at,d,power,pitch,p=0):
    t=clock(d);f=pitch*(1+.137*np.sin(t/d*4.7)+.067*flutter(t,31)+.009*flutter(t,91))
    ph=2*pi*np.cumsum(f)/sr
    buzz=np.sin(ph)+.59*np.sin(ph*1.99)+.23*np.sin(ph*3.99)
    y=(buzz+.46*band(len(t),300,2070))*(1+.47*np.sin(ph*.13))*e(t,d*.14,d*.36)
    emit(wood,at,y*power,p)
for a,d,p,f in [(2.84,.42,.013,251),(4.27,.84,.033,183),(5.73,.46,.016,316),(8.19,.56,.023,208),(11.69,.53,.021,290),(14.42,.73,.021,215),(16.1,.38,.024,245),(18.5,.66,.02,193),(20.8,.75,.018,310),(23.91,.54,.02,211),(25.31,1.13,.048,169),(26.31,.56,.029,212),(28.73,.88,.034,163)]:creak(a,d,p,f)
for a in [4.05,5.8,7.39,9.03,11.65,15.91,17.44,18.61,19.68,25.34,27.31]:
    burst(cloth,a,.62,355,2860,.013,.04,.126,.31,32)
for a in (11.96,13.89,15.52,20.42,21.91,23.56,24.86):
    d=.4 if a>24 else .93
    burst(wood,a,d,315,1560,.021,.02,.12,.53,27)
    burst(wood,a+.12,d,1450,4490,.008,-.07,.07,.45,34)
    if d>.7:
        wash(a+.5,.12,.82,.021,1.31)
        bubbles(a+.63,.145,.015,68,.71,500)
        knock(a+1.067,.014,1.8)
        knock(a+1.12,.012,1.56)
knock(17.016,.041,.84);knock(17.162,.022,1.17)
burst(cloth,17.026,.39,384,2333,.025,-.07)
wash(19.375,.26,.64,.066,1.5)
bubbles(19.385,.23,.042,57,.41,382)
# Distant rolling, diffuse wavefront followed by a more direct second arrival.
for at,gain in [(20.366,.59),(26.782,1)]:
    for d,pan,amp in [(0,-.47,.85),(.203,.31,.7),(.66,-.18,1.0),(1.22,.36,.74),(1.68,-.61,.41),(2.31,.45,.35)]:
        a=at+d
        burst(thunder,a,rand(1.4,3.14),34,96,.067*amp*gain,pan,.065,.32,6)
        burst(thunder,a+.024,rand(1.2,2.7),76,186,.038*amp*gain,pan,.063,.26,9)
        burst(thunder,a+.063,1.9,182,614,.013*amp*gain,pan,.047,.29,12)
wood=verb(wood,.66,.149,[(.052,.6),(.079,.27)])
# A four-note call on one breath, microtonal attacks and sliding releases.
def flute(at,d,freq,from_pitch,tail,amp):
    t=clock(d)
    freqtrack=freq*(1+(.0057+.0063*S(.3,1.12,t))*np.sin(t*2*pi*(4.9+.28*np.sin(t*3)))+.0024*flutter(t,29)+.0018*flutter(t,8))
    freqtrack+=freq*((from_pitch-1)*(1-S(.01,.254,t))+(tail-1)*S(d-.51,d-.028,t))
    phase=2*pi*np.cumsum(freqtrack)/sr
    dyn=S(0,.181,t)*S(d,d-.347,t)*(.873+.132*np.sin(4.91*t+.31)+.061*flutter(t,12))
    air=band(len(t),680,4200)
    tone=np.sin(phase)+(.2+.109*dyn)*np.sin(2*phase+.581)+.092*np.sin(3*phase+1.74)+.031*np.sin(4*phase+.24)
    voice=tone*dyn+.081*air*(.7+.3*np.sin(phase))*np.sqrt(np.maximum(0,dyn))+.162*air*e(t,.049,.077)
    emit(music,at,amp*voice,-.09)
for note in [(12.145,2.15,440,.882,1.081,.046),(14.09,2.01,587.33,.845,.955,.044),(15.944,1.55,523.25,1.06,.953,.041),(17.328,2.37,392,1.147,.907,.039)]:flute(*note)
# Double-strung plucked response with a weak asymmetric bridge resonance.
def dotara(at,freq,amp):
    t=clock(2.3)
    y=band(len(t),800,3310)*e(t,.00045,.019)*.24
    for shift in [1,.9953]:
        for k in range(1,16):
            ph=freq*k*2*pi*shift*(t+.00046*(1-np.exp(-25*t)))*np.sqrt(1+k*k*.00006)
            y+=np.sin(ph+rand(-pi,pi))*e(t,.0019,.63/(k**.64))*np.sin(.65*k)/(k**.91)
    emit(music,at,y*amp,.24)
dotara(19.944,293.66,.028);dotara(20.24,220,.024);dotara(21.767,146.83,.024)
music=verb(music,2.34,.347,[(.081,.54),(.141,.32),(.21,.25)])
# Bass string, nearly subliminal as the breeze drops.
t=clock(7.08)
ph=2*pi*np.cumsum(110-6.2*S(1,7,t)+.294*flutter(t,4.6))/sr
bow=(np.sin(ph)+.41*np.sin(2*ph+.5)+.204*np.sin(3*ph)+.087*np.sin(5*ph)+.037*band(len(t),425,1913))
emit(music,22.92,bow*.012*S(0,2.4,t)*(.93+.16*flutter(t,3)))
wild*=1.42
music*=.89
wood*=.92
stems=dict(water=water,wind=wind,rain=rain,thunder=thunder,insects_birds=wild,wood_rope=wood,human=cloth,score=music)
def wav(name,a):
    write(name,sr,np.round(np.clip(a.T,-1,1)*32767).astype('<i2'))
def measure(x):
    out=sp.run('ffmpeg -nostats -hide_banner -f f32le -ar 48000 -ac 2 -i - -af ebur128=peak=true -f null -'.split(),input=np.asarray(x.T,'<f4').tobytes(),capture_output=True).stderr.decode().split('Summary:')[-1]
    print(out)
    return float(re.search('I:\\s+([-0-9.]+)',out).group(1))
os.makedirs('audio',exist_ok=True)
for k,a in stems.items():
    print(k,round(20*np.log10(size(a)),1),round(np.max(abs(a)),3))
    wav('audio/'+k+'.wav',a)
# Clip the review export gently at the boundary. Source stems continue to their last sample.
fade=(.02+.98*S(0,.084,T))*S(30,29.774,T)
mix=sg.sosfilt(sg.butter(2,33,btype='highpass',output='sos',fs=sr),sum(stems.values()),axis=1)*fade
asl=measure(mix)
gain=10**((-16-asl)/20)
master=.78*np.tanh(mix*gain/.78)
level=measure(master)
master*=10**((-16-level)/20)
print('trim',gain,'max sample',np.max(abs(master)))
wav('audio/master.wav',master)
wav('audio/ambience.wav',.804*np.tanh((mix-music*fade)*gain/.804))
wav('audio/Call_on_the_Meghna.wav',music*fade*.68/np.max(abs(music)))
