"""Recheck all world-space segments, object grips and fish screen positions."""
import math,csv,collections,json
from pathlib import Path
scenes=collections.defaultdict(dict)
for r in csv.DictReader(open("performance.csv")):
 point=tuple(float(r[m]) for m in ('x','y','z','clearance','pixel_x','pixel_y'))
 assert all(map(math.isfinite,point))
 scenes[int(r['format']),int(r['frame'])][r['point']]=point
def gap(a,b):return math.dist(a[:3],b[:3])
def screen(a,b):return math.dist(a[-2:],b[-2:])
facts={}
for v,name,width,height in [(0,'landscape',1920,1080),(1,'portrait',1080,1920)]:
 lengths=[];oar=[];near=[];jaw=[];flight=[];shoulder=[];grip=[];landing={}
 frames=0
 for (gate,frame),p in scenes.items():
  if gate!=v:continue
  frames+=1
  for j in ['0','1']:
   for start,end,target in [('shoulder','elbow',.314),('elbow','hand',.386),('leg','knee',.429),('knee','foot',.424)]:
    lengths.append((abs(gap(p[start+j],p[end+j])-target),frame,start+j))
  if 'shaft' in p:
    a,b=p['shaft'],p['blade']
    for f,t in [(0,.586),(1,.071)]:
     goal=tuple(x+(y-x)*t/2.13 for x,y in zip(a,b))
     oar.append((gap(p['hand'+str(f)],goal),frame))
  if 'float' in p:
   near.append((screen(p['float'],p['hand0']),frame))
  if 780<=frame<799:
   for k in ['hand0','hand1','head','hip','foot0','foot1']:
    if k not in landing and p[k][3]<0: landing[k]=frame
  if 'release' in p:
   x,y=p['release'][-2:];flight.append((min(x,width-x,y,height-y),frame))
   if 283<=frame<=308:grip.append((gap(p['release'],p['hand0']),frame))
  if 'catch' in p and 246<=frame<=257:jaw.append((gap(p['catch'],p['hand0']),frame))
  if gate==1:
   for k,a in p.items():
    assert math.dist(a[:3],scenes[0,frame][k][:3])<.001
 report={'pose_frames':frames,'max_length_error_mm':round(1000*max(lengths)[0],3),'where':max(lengths)[1:],
 'largest_paddle_contact_error_mm':round(1000*max(oar)[0],3),'paddle_peak_frame':max(oar)[1],
 'palm_to_catch_centre_max_m':round(max(jaw)[0],3),'palm_to_released_fish_centre_max_m':round(max(grip)[0],3),
 'min_fish_centre_edge_margin_px':round(min(flight)[0],2),'closest_palm_float_centres_px':round(min(near)[0],2),
 'closest_frame':min(near)[1],'first_frames_below_water':landing}
 facts[name]=report
 print(name,report)
 assert report['max_length_error_mm'] < 1
 assert report['largest_paddle_contact_error_mm'] < 2
 assert report['min_fish_centre_edge_margin_px'] > 100
 assert report['palm_to_catch_centre_max_m'] < .08
 assert report['palm_to_released_fish_centre_max_m'] < .105
 assert report['closest_frame'] == 858
 assert max(landing['hand0'],landing['hand1']) < landing['head'] < landing['hip'] < min(landing['foot0'],landing['foot1'])
Path('mechanics.json').write_text(json.dumps(facts,indent=2)+'\n')
