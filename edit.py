"""Phase 6A final assembly in 24 fps source frame numbers. 44.0 s = 1,056 frames. All outs are exclusive."""
import itertools
from pathlib import Path
# A: 0-3s (72f)   opening curiosity & two knocks
# B: 3-4.08s (26f) pull up net
# C: 4.08-10.5s (154f) catch, amber fish release (~7.5-8s), scatter
# D: 10.5-16s (132f) storm front looms
# E: 16-21.5s (132f) fighting the squall
# F: 21.5-25.75s (102f) oar control & lost paddle
# G: 25.75-29s (78f) capsize & lantern loss
# H: 29-35s (144f) resurface, grip wet rope, wave slip, vanish @ 31s + 4.00s EMPTY HOLD
# I: 35-36.5s (36f) moonlit inverted keel match-cut (no dawn)
# J: 36.5-41s (108f) parting clouds, silver moonlight, birds, fish returns to disappearance spot
# K: 41-44s (72f) opening knock framing: Knock, Knock, pause, THIRD KNOCK -> cut to black @ 43.5s
ranges=[(0,72),(200,226),(293,447),(450,582),(582,714),(714,816),(846,924),(948,1092),(1092,1128),(1134,1242),(1242,1314)]
frames=[t for a,b in ranges for t in range(a,b)]
starts=[0]+list(itertools.accumulate(b-a for a,b in ranges))
count=starts[-1]
assert count==1056
def to_final(s):
 if s==54.75:return count/24
 for (a,b),d in zip(ranges,starts):
  if a-1.e-6<=s*24<b-1.e-6:return s+(d-a)/24
 return None
chunks=[(a,b) for a,b in [
 (0,72),(200,226),(293,344),(344,396),(396,447),
 (450,516),(516,582),(582,648),(648,714),(714,765),(765,816),
 (846,924),(948,996),(996,1044),(1044,1092),
 (1092,1128),(1134,1188),(1188,1242),(1242,1314)
]]
assert [k for a,b in chunks for k in range(a,b)]==frames

if __name__=="__main__":
 import csv
 def array(side):
  return '{'+','.join(str(x[side]) for x in ranges)+'}'
 Path('ranges.h').write_text('constexpr int in4c[]='+array(0)+', out4c[]='+array(1)+';\n')
 with open('edit.csv','w',newline='') as f:
  w=csv.writer(f)
  w.writerow(('cue','original_in','original_out','first_frame','end_exclusive','seconds_start','seconds_end'))
  for j,(a,b) in enumerate(ranges):
   w.writerow([chr(65+j),a,b,starts[j],starts[j+1],round(starts[j]/24,6),round(starts[j+1]/24,6)])
