"""Decode and audit all four final prints. Compare identical tracks across editions."""
import os,json,hashlib,re,sys,subprocess as sp
from pathlib import Path
import numpy as np
from concurrent.futures import ThreadPoolExecutor
os.chdir(Path(__file__).resolve().parent)
def check(name):
 p='delivery/The_River_Remains_6C_'+name+'.mp4'
 v,a=json.loads(sp.check_output(f'ffprobe -loglevel error -show_streams -of json {p}'.split()))['streams']
 with open(p,'rb') as f: data=f.read(700000)
 assert 0<data.index(b'moov')<data.index(b'mdat')
 assert (v['width'],v['height'])==((1080,1920) if 'Portrait' in name else (1920,1080))
 assert v['codec_name']=='h264' and v['profile']=='High' and v['pix_fmt']=='yuv420p'
 assert v['color_space']==v['color_transfer']==v['color_primaries']=='bt709'
 assert float(v['start_time'])==float(a['start_time'])==0
 assert v['r_frame_rate']==v['avg_frame_rate']=='24/1' and int(v['nb_frames'])==1056
 assert float(v['duration'])==44 and abs(float(a['duration'])-44)<.0001
 assert a['codec_name']=='aac' and a['sample_rate']=='48000' and a['channels']==2
 pts=sp.check_output(f'ffprobe -v error -select_streams v -show_entries packet=pts -of csv=p=0 {p}'.split())
 ticks=sorted(map(int,pts.split()))
 assert len(ticks)==1056 and ticks[0]==0 and len(set(np.diff(ticks)))==1
 result={'width':v['width'],'height':v['height'],'fps':24,'frames':len(ticks),'duration':44,'fast_start':True,'color':'BT.709','audio':'AAC stereo 48 kHz'}
 w,h=(320,180) if 'Landscape' in name else (180,320)
 raw=sp.check_output(f'ffmpeg -xerror -v error -threads 2 -i {p} -filter_threads 1 -an -vf scale={w}:{h}:flags=fast_bilinear,format=gray -f rawvideo -'.split())
 image=np.frombuffer(raw,np.uint8).reshape(1056,h,w)
 delta=[np.mean(abs(image[i].astype(np.int16)-image[i-1])) for i in range(1,1056)]
 # A small monochrome sample can round two different images to black during a fade.
 # Check every ambiguous pair at native size, including both chroma planes.
 # Frames 1044..1055 are the intentional hard cut to pure studio black (43.50-44.00 s).
 same_proxy=[i+1 for i,d in enumerate(delta) if d==0 and i+1<1044]
 result['pairs_checked_at_native_size']=same_proxy
 for i in same_proxy:
  pix=sp.check_output(f'ffmpeg -xerror -v error -threads 2 -ss {(i-1)/24:.9f} -i {p} -filter_threads 1 -an -frames:v 2 -pix_fmt yuv420p -f rawvideo -'.split())
  size=v['width']*v['height']*3//2
  assert len(pix)==size*2 and pix[:size]!=pix[size:], (name,i)
 result['repeated_frames']=0
 assert np.mean(image[1044:])<1
 result['black_tail_mean']=round(float(np.mean(image[1044:])),4)
 result['last_frame_mean']=round(float(np.mean(image[-1])),4)
 result['largest_transitions']=sorted(int(k+1) for k in np.argsort(-np.array(delta))[:12])
 result['decoded_proxy']=hashlib.sha256(raw).hexdigest()
 del raw
 for mode in ['stereo','mono']:
  filt=('pan=mono|c0=0.5*c0+0.5*c1,' if mode=='mono' else '')+'ebur128=peak=true'
  msg=sp.run(f'ffmpeg -hide_banner -nostats -i {p} -vn -af {filt} -f null -'.split(),capture_output=True,check=True).stderr.decode().split('Summary:')[-1]
  peak=float(re.search(r'Peak:\s+([-0-9.]+)',msg)[1])
  level=float(re.search(r'I:\s+([-0-9.]+)',msg)[1])
  assert peak<=-1
  result[mode]=dict(LUFS=level,dBTP=peak)
 assert abs(result['stereo']['LUFS']+(18 if 'ASMR' in name else 16))<.54
 raw=sp.check_output(f'ffmpeg -v error -xerror -i {p} -vn -ac 2 -ar 48000 -f f32le -'.split())
 wave=np.frombuffer(raw,np.float32).reshape(-1,2)[:2112000]
 assert len(wave)==2112000
 result['decoded_audio']=hashlib.sha256(wave.tobytes()).hexdigest()
 mono=wave.mean(axis=1)
 result['mono_loss_dB']=round(float(10*np.log10(np.mean(mono**2)/np.mean(wave**2))),3)
 assert result['mono_loss_dB'] > -2
 result['tap_seconds']=[]
 # Check exact decoded sample counts, silence at head and tail, and abrupt jumps at visual edits.
 from edit import starts
 result['edit_discontinuities']=[round(float(np.max(np.abs(wave[f*2000]-wave[f*2000-1]))),6) for f in starts[1:-1]]
 assert max(result['edit_discontinuities'])<.14
 assert max(abs(mono[:3]))<.012 and max(abs(mono[-120:]))<.002
 banding=round(100*float(np.mean(image[:-24]>253)),6)
 result['bright_luma_over_253_percent']=banding
 assert banding<.5
 for at in [17/24,26/24,998/24,1007/24,1034/24]:
  i=round((at-.016)*48000)
  mark=(i+np.argmax(abs(mono[i:i+3000])))/48000
  result['tap_seconds'].append(round(float(mark),4))
 assert all(abs(t0-t1)<.020 for t0,t1 in zip(result['tap_seconds'],[17/24,26/24,998/24,1007/24,1034/24]))
 print(name,result,flush=True)
 return name,result
with ThreadPoolExecutor(2) as pool:
 result=dict(pool.map(check,['Portrait','Landscape','Portrait_ASMR','Landscape_ASMR']))
for n in ['Portrait','Landscape']:
 assert result[n]['decoded_proxy']==result[n+'_ASMR']['decoded_proxy']
for n in ['','_ASMR']:
 assert result['Portrait'+n]['decoded_audio']==result['Landscape'+n]['decoded_audio']
Path('checks.json').write_text(json.dumps(result,indent=2))

