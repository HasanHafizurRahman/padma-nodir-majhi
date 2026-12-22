"""Shape the single breath and print from the eight 16-bit dialogue-free stems."""
from pathlib import Path
import numpy as np, scipy.signal as sg, subprocess as sp, re
from scipy.io.wavfile import read,write
sr=48000
def save(k,a): write('audio/'+k+'.wav',sr,np.round(np.clip(a.T,-1,1)*32767).astype('<i2'))
def get(k): return read('audio/'+k+'.wav')[1].T.astype(float)/32767
def ramp(a,b,t):
 x=np.clip((t-a)/(b-a),0,1)
 return x*x*(3-2*x)
def level(x):
 msg=sp.run('ffmpeg -nostats -hide_banner -f f32le -ar 48000 -ac 2 -i - -af ebur128=peak=true -f null -'.split(),input=np.asarray(x.T,'<f4').tobytes(),capture_output=True,check=True).stderr.decode().split('Summary:')[-1]
 return float(re.search(r'I:\s+([-0-9.]+)',msg).group(1))
h=get('human')
i=round(61.531*sr)
j=i+round(.71*sr)
t=np.arange(j-i)/sr
# Move from an open vowel into the constricted tail of the inhalation.
g=np.random.default_rng(961553)
n=g.normal(size=t.shape)
def band(lo,hi):
 a=sg.sosfilt(sg.butter(2,[lo,hi],fs=sr,btype='band',output='sos'),n)
 return a/a.std()
f=ramp(.03,.38,t)
a=(.65*band(754,1081)+.47*band(1230,1610))*(1-f)+f*(.54*band(327,674)+.45*band(1900,2320))
a+=.43*band(340,3470)+.22*band(3102,5657)
phase=2*np.pi*np.cumsum(106+51*np.sin(7.3*t)+np.interp(t,t[::950],g.normal(0,3,len(t[::950]))))/sr
voiced=sum(np.sin(p*phase)*w for p,w in enumerate([0,.9,.73,.44,.28,.38,.21,.11,.16,.14,.08,.07]))
a+=voiced*ramp(.002,.096,t)*ramp(.384,.157,t)*.97
env=(.025*np.exp(-((t-.048)/.039)**2)+.072*np.exp(-((t-.181)/.112)**2)+.032*np.exp(-((t-.379)/.187)**2))
a*=env*ramp(0,.021,t)*ramp(.702,.61,t)
h[:,i:j]=np.array([[.97],[1.03]])*a
save('human',h)
total=get('human')
for k in ['water','insects_birds','wood_rope','wind','rain','thunder']:total+=get(k)
t=np.arange(total.shape[1])/sr
fade=(.02+.98*ramp(0,.084,t))*ramp(64,63.87,t)
def mix(x):return sg.sosfilt(sg.butter(2,33,btype='highpass',output='sos',fs=sr),x,axis=1)*fade
amb=mix(total)
full=mix(total+get('score'))
gain=10**((-15.91-level(full))/20)
out=.758*np.tanh(full*gain/.758)
out*=10**((-16.-level(out))/20)
save('master',out)
save('ambience',.758*np.tanh(amb*gain/.758))
