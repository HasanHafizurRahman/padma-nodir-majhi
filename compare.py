"""Silent, half-speed inspection edit. Aligned shots from two delivered movies.
Uses wide masters of the same length, and needs no image assets.
Run python3 compare.py <older movie> [newer movie] [output filename].
"""
import os,subprocess as sp,sys
from pathlib import Path
from tempfile import TemporaryDirectory
HERE=Path(__file__).resolve().parent
old=Path(sys.argv[1]).resolve()
rev=Path(sys.argv[2]).resolve() if len(sys.argv)>2 else HERE/'delivery/The_River_Remains_5_Landscape.mp4'
out=Path(sys.argv[3]).resolve() if len(sys.argv)>3 else HERE/'The_River_Remains_5_Motion.mp4'
assert old.is_file() and rev.is_file() and out not in [old,rev]
def font(rel,default):
 f=Path('/usr/share/fonts/truetype/artifacts')/rel
 return f'fontfile={f}' if f.is_file() else f'font={default}'
textface=font('dm-sans/DMSans_700Bold.ttf','Sans')
titleface=font('playfair-display/PlayfairDisplay_400Regular.ttf','Serif')
# Screen frame, end exclusive, then the first and last framing centres.
# Framing follows the same event on two different focal lengths.
shots=[
 ('The catch',222,269,[(856,396,835,381,478),(1020,421,941,393,646)]),
 ('The release',274,333,[(930,394,1090,510,620),(1014,377,1292,518,862)]),
 ('Overboard',757,804,[(978,357,1038,748,808),(988,370,1039,727,918)]),
 ('The reach',832,880,[(1141,654,1107,636,648),(1141,677,1109,644,706)]),
 ('At first light',1019,1051,[(1060,671,1050,632,488),(1060,671,1050,632,488)])]
def labels(x,y,msg,size,font=textface,colour='eeeeec'):
 return f"drawtext={font}:text='{msg}':fontsize={size}:fontcolor=0x{colour}:x={x}:y={y}"
def extract(params,n):
 x,y,xx,yy,w=params
 h=round(w*680/1008/2)*2
 p=f'clip((n/{n-1}-.17)/.65,0,1)'
 ease=f'(({p})*({p})*(3-2*({p})))'
 return f"trim=end_frame={n},setpts=PTS-STARTPTS,crop={w}:{h}:'round({x-w//2}+({xx-x})*{ease})':'round({y-h//2}+({yy-y})*{ease})':exact=1,scale=1008:680:flags=lanczos,setsar=1"
with TemporaryDirectory() as folder:
 path=Path(folder)
 def run(a):sp.run(a,check=True)
 parts=[]
 for i,(name,first,end,pan) in enumerate(shots):
  n=end-first
  cmd=['ffmpeg','-v','error','-nostdin','-y','-filter_complex_threads','1']
  for movie in (old,rev):
   cmd+=['-ss',f'{first/24:.8f}','-threads','2','-i',str(movie)]
  l0,l1=(extract(x,n) for x in pan)
  parts.append(f'p{i}.mp4')
  layers=[labels(38,49,'THE RIVER REMAINS',26,colour='e3b77d'),
          labels('w-tw-39',49,'MOTION STUDY     /     0.5×',26,colour='a6b9bf'),
          labels(36,100,name,73,titleface),
          labels('w-39-tw',126,f'0{i+1}   /   05',33,colour='abc2ca'),
          labels(36,232,'04C     /     Previous',31,colour='b1bfc4'),
          labels(36,1015,'05       /     Revised',31,colour='edbb73')]
  layers+=['drawbox=x=36:y=1882:w=1008:h=3:c=0x324047:t=fill',
           f'drawbox=x=36:y=1882:w={round((i+1)*1008/len(shots))}:h=3:c=0xeab570:t=fill']
  chain=(f'[0:v]{l0}[a];[1:v]{l1}[b];[a]pad=1080:1920:36:292:color=0x09131b[c];[c][b]overlay=36:1076:shortest=1:format=yuv420,'+','.join(layers)+',settb=1/24,setpts=N*2,tpad=stop_mode=clone:stop_duration=0.25,fps=24,format=yuv420p[v]')
  cmd+=['-filter_complex',chain,'-map','[v]','-frames:v',str(n*2),'-an','-c:v','libx264','-threads','2','-pix_fmt','yuv420p','-preset','veryfast','-crf','16.5','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709',str(path/parts[-1])]
  run(cmd)
  print(name,n*2,flush=True)
 cat=path/'join.txt'
 cat.write_text(''.join(f"file '{x}'\n" for x in parts))
 run(['ffmpeg','-v','error','-y','-nostdin','-f','concat','-safe','1','-i',str(cat),'-c','copy','-movflags','+faststart',str(out)])
 count=sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_entries','stream=nb_frames','-of','csv=p=0',str(out)])
 assert int(count)==sum(2*(x[2]-x[1]) for x in shots)
