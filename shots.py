"""Parallel, resumable native masters. All ranges use absolute frame indices."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import subprocess as sp, sys, time,os
here=Path(__file__).resolve().parent
os.chdir(here)
work=Path(os.getenv('SHOT_DIR','renders'))
work.mkdir(exist_ok=True)
from edit import chunks
END=max(b for _,b in chunks)
cuts=[a for a,b in chunks]+[END]
lo=int(os.getenv('FROM','0'))
hi=int(os.getenv('UNTIL',str(END)))
def shot(arg):
 v,a,b=arg
 dst=work/f'{v}-{a}.mp4'
 if dst.exists():return
 w,h=[(1920,1080),(1080,1920)][v]
 lo=time.monotonic()
 run=sp.Popen([os.getenv('ENGINE','./river'),str(v),str(w),str(a),str(b)],stdout=sp.PIPE)
 tmp=dst.with_suffix('.tmp.mp4')
 sp.run(f'ffmpeg -nostdin -loglevel error -y -filter_threads 1 -threads 1 -f rawvideo -pix_fmt bgra -s {w}x{h} -r 24 -i - -an -vf gblur=sigma=0.48:steps=2:planes=7,scale=out_color_matrix=bt709:out_range=tv,format=yuv420p -c:v libx264 -threads 1 -preset veryfast -level 4.1 -profile:v high -crf 14 -maxrate 27000k -bufsize 40000k -g 48 -colorspace bt709 -color_trc bt709 -color_primaries bt709 -color_range tv -movflags +faststart {tmp}'.split(),stdin=run.stdout,check=True)
 assert run.wait()==0
 assert int(sp.check_output(f'ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 {tmp}'.split()))==b-a
 tmp.rename(dst)
 print(dst,round(time.monotonic()-lo,1),flush=True)
jobs=[(v,a,b) for a,b in chunks for v in [0,1] if lo<=a<hi]
with ThreadPoolExecutor(int(sys.argv[1]) if len(sys.argv)>1 else 7) as pool: list(pool.map(shot,jobs))
if hi<END or os.getenv('NOJOIN'):sys.exit(0)
for v,name in enumerate(['Landscape','Portrait']):
 lst=work/f'{v}.txt'
 lst.write_text(''.join("file '%d-%d.mp4'\n"%(v,a) for a in cuts[:-1]))
 sp.run(f'ffmpeg -loglevel error -y -f concat -safe 0 -i {lst} -c copy -movflags +faststart {work}/{name}.mp4'.split(),check=True)
