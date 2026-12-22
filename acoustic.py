"""Original offline Foley, acoustic beds and score. Times are seconds on the 24 fps clock."""
import os,sys,subprocess as sp,re
from pathlib import Path
os.chdir(Path(__file__).resolve().parent)
import numpy as np
from scipy import signal as sg
from scipy.io.wavfile import write
R=np.random.default_rng(362437)
rand=R.uniform
sr=48000
N=sr*90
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
def knock(at,power,tone=1,p=-.055):
    t=clock(.4)
    y=band(len(t),610,4490)*e(t,.00032,.004)*.51
    for freq,dec,amp in [(173,.058,.51),(341,.048,1),(481,.029,.61),(824,.038,.34),(1155,.023,.28),(1738,.014,.11)]:
        y+=np.sin(2*pi*freq*tone*t+.8)*e(t,.00123,dec)*amp
    emit(wood,at,y*power,p)
def creak(at,d,power,pitch,p=0):
    t=clock(d);f=pitch*(1+.137*np.sin(t/d*4.7)+.067*flutter(t,31)+.009*flutter(t,91))
    ph=2*pi*np.cumsum(f)/sr
    buzz=np.sin(ph)+.59*np.sin(ph*1.99)+.23*np.sin(ph*3.99)
    y=(buzz+.46*band(len(t),300,2070))*(1+.47*np.sin(ph*.13))*e(t,d*.14,d*.36)
    emit(wood,at,y*power,p)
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
def dotara(at,freq,amp):
    t=clock(2.3)
    y=band(len(t),800,3310)*e(t,.00045,.019)*.24
    for shift in [1,.9953]:
        for k in range(1,16):
            ph=freq*k*2*pi*shift*(t+.00046*(1-np.exp(-25*t)))*np.sqrt(1+k*k*.00006)
            y+=np.sin(ph+rand(-pi,pi))*e(t,.0019,.63/(k**.64))*np.sin(.65*k)/(k**.91)
    emit(music,at,y*amp,.24)
def wav(name,a):
    write(name,sr,np.round(np.clip(a.T,-1,1)*32767).astype('<i2'))
def measure(x):
    out=sp.run('ffmpeg -nostats -hide_banner -f f32le -ar 48000 -ac 2 -i - -af ebur128=peak=true -f null -'.split(),input=np.asarray(x.T,'<f4').tobytes(),capture_output=True).stderr.decode().split('Summary:')[-1]
    print(out)
    return float(re.search('I:\\s+([-0-9.]+)',out).group(1))
