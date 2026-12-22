"""Final assembly in 24 fps source frame numbers. All outs are exclusive."""
import itertools
from pathlib import Path
ranges=[(0,132),(185,264),(277,447),(467,582),(610,714),(720,816),(816,948),(948,1014),(1014,1056),(1056,1122),(1122,1320)]
frames=[t for a,b in ranges for t in range(a,b)]
starts=[0]+list(itertools.accumulate(b-a for a,b in ranges))
count=starts[-1]
assert count==1200
def to_final(s):
 if s==55:return count/24
 for (a,b),d in zip(ranges,starts):
  if a-1.e-6<=s*24<b-1.e-6:return s+(d-a)/24
 return None
chunks=[(a,b) for a,b in [(0,66),(66,132),(185,264),(277,335),(335,390),(390,447),(467,516),(516,582),(610,648),(648,714),(720,765),(765,816),(816,882),(882,948),(948,1014),(1014,1056),(1056,1122),(1122,1188),(1188,1254),(1254,1320)]]
assert [k for a,b in chunks for k in range(a,b)]==frames

if __name__=="__main__":
 import csv
 def array(side):
  return '{'+','.join(str(x[side]) for x in ranges)+'}'
 Path('ranges.h').write_text('constexpr int in4c[]='+array(0)+', out4c[]='+array(1)+';\n')
 with open('edit.csv','w') as f:
  w=csv.writer(f)
  w.writerow(('cue','original_in','original_out','first_frame','end_exclusive','seconds_start','seconds_end'))
  for j,(a,b) in enumerate(ranges):
   w.writerow([chr(65+j),a,b,starts[j],starts[j+1],round(starts[j]/24,6),round(starts[j+1]/24,6)])
