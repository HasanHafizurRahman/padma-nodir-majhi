from pathlib import Path
import csv,json,math
r=list(csv.DictReader(open('blocking.csv')))
assert len(r)==2400 and all(not any(not math.isfinite(float(z)) for key,z in x.items() if key!='view') for x in r)
d=lambda row,key:float(row[key])
report={}
for i,w,h in [(0,1920,1080),(1200,1080,1920)]:
 rows=r[i:i+1200]
 assert all(row['frame']==str(n) for n,row in enumerate(rows))
 for row in rows:
  for prefix in ['stern','bow','swimmer']:
   x,y=(float(row[prefix+'_'+key+'_px']) for key in ['x','y'])
   if prefix=='swimmer' and x==-1 and y==-1:continue
   assert (.035*w)<x<(.965*w) and (.035*h)<y<(.965*h),(row,prefix,x,y)
 def gap(row):
  return math.hypot(float(row['hand_x_px'])-float(row['float_x_px']),float(row['hand_y_px'])-float(row['float_y_px']))
 closest=min(rows[835:875],key=gap)
 a,b=rows[893],rows[894]
 def shift(p):
  return round(math.dist([float(a[p+'_'+q+'_px']) for q in 'xy'],[float(b[p+'_'+q+'_px']) for q in 'xy']),2)
 def spread(lo,hi):
  return round(max(float(x['local_crest_m'])-float(x['local_trough_m']) for x in rows[lo:hi]),3)
 assert all(shift(p)<10 for p in ['bow','stern','boat'])
 report[rows[0]['view']]={'nearest_palm_to_float_centres_px':round(gap(closest),2),'nearest_frame':int(closest['frame']),'match_cut_offset_px':{p:shift(p) for p in ('stern','boat','bow')},'largest_sampled_near_boat_height_range_m':{'opening':spread(0,132),'oar':spread(496,600),'capsize':spread(696,828),'after_knocks':spread(1090,1176)},'highest_eye_m':round(max(float(x['eye_y_m']) for x in rows),2),'whole_boat_inside_frame':True,'last_two_knocks_f': [1079,1088]}
 assert all(abs(float(row['world_seconds'])-(79+(j/24)))<.00001 for j,row in enumerate(rows[936:]))
for v,h in zip(r[:1200],r[1200:]):
 assert all(v[key]==h[key] for key in ['height_m','trim_slope','roll_rad','lamp','local_crest_m','local_trough_m','world_seconds'])
print(json.dumps(report,indent=2))
Path("continuity.json").write_text(json.dumps(report,indent=2)+'\n')
