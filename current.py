"""Sound design for a mid-channel squall, the crossing and first light."""
from acoustic import *
import acoustic as A
os.makedirs('audio/parts',exist_ok=True)
parts={}
for k in ['water','wind','rain','thunder','wood_rope','human','insects_birds']:
 sample=sp.check_output(('ffmpeg -loglevel error -nostdin -i stems/'+k+'.flac -f f32le -').split())
 a=blank()
 a[:,:64*sr]=np.frombuffer(sample,dtype='<f4').reshape(-1,2).T
 parts[k]=a
water,wind,rain,thunder,wood,human,birds=parts.values()
A.water=water;A.wood=wood
# Keep the banks distant from the microphone. Soften the continuous noise beds,
# leaving an acoustic foreground for distinct wave patterns, rigging and the score.
storm=S(29.6,43,T)
wood*=1-.124*storm-.21*S(50,54,T)*S(60,58,T)
birds*=.39
wind*=.77-.21*storm
rain*=.79
water*=.83-.17*storm+.22*S(56.9,58,T)
thunder*=1.11
for a in parts.values(): a[:,int(63.635*sr):int(64*sr)]*=S(64,63.635,T[int(63.635*sr):int(64*sr)])
# Bow slaps detected from the measured acceleration of the actual hull.
data=np.loadtxt('motion.csv',delimiter=',',skiprows=1)
h=data[:,2]+1.1*data[:,3]
acc=np.gradient(np.gradient(h))*64
events=[]
for k in range(5,len(h)-5):
 at=data[k,1]-.043
 if acc[k]<2.78 or acc[k]<max(acc[k-4:k+4]) or at>57.1: continue
 l=min(acc[k]/7,1.0)
 events.append((at,round(float(acc[k]),4)))
 p=rand(-.4,.4)
 wash(at+.031,p,.73+.47*l,.063*l,1.31)
 burst(water,at,1.36,42,118,.092*l,p,.027,.22,13)
 burst(wood,at+.024,.42,120,425,.044*l,p*.31,.033,.16)
 t=clock(.46)
 y=sum(e(t,.011,d)*np.sin(2*pi*f*t*(1+.066*np.exp(-12*t)))*c for f,d,c in [(66,.116,.89),(132,.078,.59),(202,.054,.65),(274,.088,.31),(418,.019,.19)])
 emit(wood,at,y*l*.082,.14*p)
np.savetxt('slaps.csv',events,fmt='%.4f',delimiter=',',header='seconds,bow_acceleration',comments='')
for at,d,p,vol in [(7.02,2.02,-.68,.018),(7.27,1.77,.64,.014),(25.21,2.03,-.47,.011),(30.13,2.21,-.81,.026),(30.33,2.43,.81,.024),(35.58,1.72,.55,.018),(38.112,2.929,-.49,.023),(47.21,1.21,-.73,.035),(47.39,1.87,.63,.029),(54.86,2.6,.48,.042),(56.702,1.39,-.26,.043)]:
 burst(wind,at,d,46,139,vol*1.35,p,.123,.41,8)
 burst(wind,at+.05,d*.76,610,2011,vol*.55,p,.213,.34,12)
# The sound of the body hitting the surface. Close impact, a stream of bubbles,
# then everything drops below the water line.
burst(water,58.125,1.12,48,144,.15,.03,.015,.234)
burst(water,58.149,.514,325,1182,.089,.17,.021,.19,21)
bubbles(58.226,.07,.041,51,.65,144)
for at,f,d,pan in [(58.82,103,1.5,-.35),(59.31,330,.47,.19),(60.13,172,.69,-.12),(60.41,242,.54,.28),(63.3,195,1.22,.24)]:
 t=clock(d)
 tone=np.sin(2*pi*f*(t+.213*t*t/d)+.12*np.sin(17*t))
 emit(water,at,tone*e(t,.011,.13)*.013,pan)
# The acoustic bridge. A last wash extends over the change in light and breaks
# into individual droplets at the hull. All transitions operate on unfaded layers.
burst(water,63.42,4.11,43,355,.066,.014,.091,.29,5)
burst(water,63.53,3.77,381,1370,.011,.12,.133,.25,8)
burst(thunder,64.171,5.31,32,113,.041,-.29,.16,.32,5)
for p in [-.71,.72]:
 burst(wind,64.39,4.77,145,863,.023,p,.131,.24,7)
 burst(rain,64.49,4.4,914,4935,.014,p,.142,.19,21)
 wash(65.587+.27*p,p,2.124,.036)
creak(65.3,1.94,.018,119)
# A transparent and uneven morning bed.
def field(bus,start,d,lo,hi,vol,pan,rate):
 t=clock(d);b=band(len(t),lo,hi);f=flutter(t,rate)
 emit(bus,start,b*vol*(1+.32*np.tanh(f))*S(0,1.35,t),pan)
for p in [-.79,.79,0]:
 field(water,65.6,24.5,87,414,.0042,p,2.7)
 field(water,65.6,24.5,415,1210,.00159,p,3.8)
 field(wind,66.1,24,215,812,.00224,p,1.2)
 field(wind,66.1,24,1330,4601,.00059,p,1.88)
 field(birds,68.1,22,3250,6100,.00033,p,2.8)
for q in range(53):
 wash(rand(66.23,89.71),rand(-.83,.83),rand(.52,1.38),rand(.0031,.0125),rand(.34,.82))
for a in [66.67,67.11,67.39,68.31,68.94,69.43,70.55,71.92,75.17,78.24,81.75,84.49,86.28]:
 p=rand(-.35,.34)
 f=rand(417,1090);t=clock(.188)
 y=np.sin(2*pi*f*t*(1+.169*(1-np.exp(-91*t))))+.25*np.sin(2*pi*f*2.87*t)
 emit(water,a,y*e(t,.0012,.023)*rand(.014,.042),p)
 burst(water,a,.152,1458,5660,.014,p,.016,.13)
 bubbles(a+.015,p,.016,4,.145,348)
for t in [67.46,71.13,76.62,84.73]:creak(t,1.19,.007,rand(171,274))
# Irregular calls, with the approach and retreat of each bird.
def cry(at,d,f,p,amp,inflect):
 t=clock(d);u=t/d
 hz=f*(.844+.215*S(0,.218+.091*np.cos(at*13),u)-(.19+.108*np.sin(at*17))*S(.30,.98,u)+.018*np.sin(26*t)+.012*flutter(t,31))
 ph=2*pi*np.cumsum(hz)/sr
 y=.89*np.sin(ph)+.531*np.sin(2*ph+.12)+.31*np.sin(3*ph+1.32)+.077*np.sin(4*ph)+.12*band(len(t),2213,5990)
 e0=S(0,.069,u)*S(1,.51,u)*(.91+.12*np.sin(62*t+.91))*(.92+.13*flutter(t,35))
 emit(birds,at,y*amp*e0,p)
 emit(birds,at+.17,y*amp*.121*e0,-p*.58)
for at,d,f,p,amp in [(70.03,.48,1820,-.56,.0024),(70.85,.37,1616,.34,.0016),(73.33,.67,1481,-.73,.0048),(73.986,.34,1234,-.48,.0037),(75.64,.53,1331,.17,.0064),(77.178,.46,1573,.43,.0077),(77.669,.37,1431,.56,.0043),(80.09,.56,1069,-.33,.0097),(81.787,.49,1362,.33,.0068),(83.92,.63,1280,-.39,.008),(84.421,.41,1214,-.51,.0054),(86.326,.53,1501,.41,.0039),(88.116,.43,1551,.58,.0029)]:
 cry(at,d,f,p,amp*.81,1)
for at,count,period,p in [(74.14,3,.344,-.49),(76.15,2,.327,.27),(78.98,3,.304,-.33),(80.72,4,.338,.17),(82.1,2,.32,.61),(85.58,2,.361,-.28),(86.83,4,.362,.44)]:
 for k in range(count):
  t=at+k*period
  gain=(.013 if 79<t<83 else .009)*rand(.73,1.23)
  burst(birds,t,.249,146,894,gain,p,.23,.24,15)
  burst(birds,t+.023,.18,960,3288,gain*.61,p,.186,.29,18)
for at,p,vol in [(80.64,-.09,.024),(82.267,.15,.018),(82.75,.24,.041)]:
 wash(at,p,.74,vol,1.67)
 bubbles(at+.033,p,vol*.81,37,.39,517)
# The same piece of wood now strikes a wetter, inverted hull. No musical answer.
knock(87.181,.089,.934,.083);knock(87.545,.076,.967,.083)
for at in [87.181,87.545]:
 burst(wood,at+.008,.244,117,447,.013,.12,.021,.326)
 burst(water,at+.013,.315,728,3360,.009,.17,.051,.22)
for k,x in parts.items():
 np.save('audio/parts/'+k,x)
 print(k,size(x),np.max(abs(x)),flush=True)

