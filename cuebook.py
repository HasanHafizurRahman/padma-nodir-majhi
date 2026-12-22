"""Phase 6A production cues in presentation time (44.0 s = 1,056 frames). Last row is exclusive end."""
import csv
from edit import starts as ed, count
rows=[]
def cue(t,image,ear):
 n=round(t*24)
 rows.append((round(t,6),n,round(t*48000),image,ear))
for i,(t,name) in enumerate(zip(ed,[
 'Moonlit float & two knocks',
 'Net pull-up',
 'Catch, amber fish release & scatter',
 'Kalbaishakhi storm wall',
 'Fighting the squall',
 'Oar control & lost paddle',
 'Capsize & extinguished lantern',
 'Rope grip, disappearance & 4 s empty-water hold',
 'Moonlit inverted keel (no dawn)',
 'Parting clouds, birds & returning amber-tailed fish',
 'Three knocks & cut to black'])):
 cue(t/24,chr(65+i)+' • '+name,'')
for t,image,ear in [
 (0,'Struggling glint beneath moonlit water; net disturbs surface','Lonely plucked string & humming (Phase 6C target)'),
 (17/24,'Float touches wood','First knock'),
 (26/24,'Second contact','Rebound'),
 (1.861,'Hand steadies the float','Stops third knock'),
 (2.984,'Releases the float','Bhatiyali phrase continues'),
 (3.15,'Pulls up the wet net; droplets sparkle on lantern','Wet twine and sparkling drips'),
 (4.175,'First fish caught','Wicker basket'),
 (5.225,'Notices small amber-tailed fish','Delicate flute cue (Phase 6C target)'),
 (6.845,'Hesitation pause above the basket','Breath pause'),
 (7.4875,'Releases amber-tailed fish','Cadence'),
 (8.000,'Amber-tailed fish enters water','Paired drips'),
 (8.950,'Amber-tailed fish turns briefly back toward his hand','Soft pluck'),
 (9.425,'Fish scatter; gust whips gamcha','Humming stops mid-phrase (Phase 6C target)'),
 (10.500,'Storm wall looms','Low bowed strings enter'),
 (13.280,'Lightning behind the rain','Distant thunder'),
 (15.180,'Lifts the oar','Wood under strain'),
 (16.500,'Fights the broad channel','Oar strokes and wash'),
 (20.710,'Cloud flashes','Delayed thunder'),
 (23.280,'Water over the side','Crack and low roll'),
 (24.375,'Paddle slips free','Music falls away'),
 (27.010,'Hull begins to roll','Straining wood and surge'),
 (28.170,'Lantern extinguished','Bright band gone'),
 (28.375,'Body hits river','Heavy water displacement'),
 (29.025,'Resurfaces','Water opens'),
 (29.560,'Fingers grip the wet rope','Rope snaps taut'),
 (29.840,'Head lifts above swell','Desperate inhalation'),
 (30.380,'Wave lifts the hull','Straining rope; fingers slip'),
 (31.000,'Hand disappears beneath water','Total musical silence; river only'),
 (32.100,'Wave 1 passes over empty water','Empty swell'),
 (33.720,'Wave 2 passes over empty water','Empty swell; he does not return'),
 (35.000,'Match cut to moonlit inverted keel','Rain breaks into drops (no dawn)'),
 (36.500,'Storm retreats; silver moonlight parts clouds','Humming permanently missing (Phase 6C target)'),
 (38.850,'Amber-tailed fish returns under floating rope','Soft river current'),
 (998/24,'Float touches inverted hull','Hollow knock 1'),
 (1007/24,'Second contact','Hollow knock 2'),
 (1034/24,'Nobody stops it','THIRD hollow knock'),
 (1044/24,'Hard cut to black','River continues flowing'),
 (44.000,'End exclusive','Silence')]:
 cue(t,image,ear)
assert all(0<=r[1]<=count and abs(r[2]-r[1]*2000)<=1000 for r in rows)
with open('cues.csv','w',newline='',encoding='utf8') as f:
 w=csv.writer(f);w.writerow(['seconds','nearest_frame','sample_48k','picture','sound']);w.writerows(sorted(rows))
