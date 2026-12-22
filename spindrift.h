#include "flight.h"
#include "wash.h"
// Sheet lightning is diffuse. At close range use separate spray, impact, and streak layers.
void streaks(){
 float t=T;
 if(t<30)return;
 float m=boat.scl;
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 // Layered foam, with bright points blown off the lee rail.
 Rnd r{44531};
 for(int j=0;j<282;j++){
  float seed=r(),x0=r(-2.23,2.24),side=j%2?1:-1;
  float l=fmodf(seed+t*r(.78f,1.73f),1.f);
  float x=x0-.28f*l,z=side*(widthAt(x0)*1.08f+.19f*l+.06f*r());
  V q=bq(x,0,z);
  q.y=level(q);
  P p=pv(q);
  float u=powf(sinf(l*pi),2);
  float a=sat(force*.76f+abs(boat.roll)*.11f+.08f)*(.98f-.64f*S(58.36,59,T));
  float scale=(.18f+force)*r(.013f,.069f);
  oval(p,m*scale,m*r(.003,.019),boat.tilt+r(-.32,.31),j%3?silver:V{187,229,240},u*a*r(.27,.86));
 }
 // Wet edge. Trace the near gunwale against the field and spread broken foam outwards.
 if(t<57.37f || t>59.04f){
  Rnd froth{4107};
  float seen=force*(1-S(57.04f,57.37f,t)+S(59.04f,59.73f,t));
  for(int k=0;k<634;k++){
    float x=froth(-2.17,2.17),l=fmodf(froth()+t*froth(.73,1.19),1.f);
    float f=widthAt(x),dz=froth(.009,.26)*l;
    V c=bq(x+.14f*l,t<58?.007f:.18f,(t<58?-1.f:1.f)*(f*.904f+dz));
    float surf=level(c);
    c.y=clamp(surf,boat.root.y+boat.pitch*x-.08f,boat.root.y+boat.pitch*x+.19f);
    float foam=seen*sinf(pi*l)*(.4f+S(-.076,.28,surf-boat.root.y)*.57f);
    oval(pv(c),m*froth(.006f,.071f),m*froth(.004f,.021f),atanf(boat.tilt)+froth(-.36,.36),V{176,216,233},foam*froth(.18,.93));
  }
 }
 // A cloud of particles with a common point of impact and ballistic arcs.
 auto burst=[&](float at,V origin,int count,float power,float speed,int seed,float push=0.f){
  float time=t-at;
  if(time<0||time>1.86f)return;
  Rnd R{u32(seed)};
  for(int j=0;j<count;j++){
   float angle=R(0,tau),energy=R(.15f,1.f);
   float v=R(.53f,4.67f)*speed*sqrtf(energy),vx=cosf(angle)*R(.36f,2.67f)*power,vz=sinf(angle)*R(.26f,2.01f)*power-push;
   float d=time-R(0,.23f)-R(0,.036f);
   float thick=R(.004f,.032f)*m*power;
   float size=R(.011,.037),shade=R(.51,1);
   if(d<0||d>.92f)continue;
   V g=origin+V{vx*d+.86f*d*d,(v-4.905f*d)*d,vz*d};
   V v2=g+V{vx+1.72f*d,v-9.81f*d,vz}*size;
   float read=S(-.046,.076,g.y-origin.y)*S(.90,.51,d);
   if(read<.01)continue;
   V tint=mix(V{81,124,149},V{210,239,250},shade);
   stroke(pv(g),pv(v2),tint,thick,read*shade);
  }
  for(int j=0;j<480;j++){
   float a=R(0,tau),r=(R(.19,1.47)*time+R(.015,.61))*power;
   float x=cosf(a)*r,z=sinf(a)*r*.81f-time*push*.4f;
   V g=origin+V{x,0,z};g.y=mix(origin.y,level(g),.67);
   float bright=S(0,.15f,time)*S(1.62,.21,time)*R(.13,.66)*(at>57?1:.64);
   oval(pv(g),m*R(.007,.076)*power,m*R(.004,.023)*power,R(-.47,.47),silver,bright);
  }
 };
 for(float a:strokes)if(T>a&&T<a+1.16f)burst(a,act.blade+V{0,.136,0},121,.43,.44,int(412*a));
 burst(47.26,bq(.36,.44,.32),371,.81,.79,3221,.91f);
 burst(47.38,bq(1.08,.49,.31),237,.62,.54,33605,.76f);
 burst(49.39,surface(1.16,-3.36),144,.56,.59,34721);
 burst(55.005,bq(-.58,.41,.22),382,.86,.77,26481,1.11f);
 burst(55.141,bq(.49,.36,.19),261,.84,.66,24181,1.03f);
 burst(56.84,bq(-1.39,.39,.11),201,.57,.61,871,1.2f);
 wash(hit-.036f,1.358f,-2.913f,.432f,.60f,.91f,.384f,207,13753,false);
 wash(hit+.092f,.207f,-2.223f,.46f,.49f,.64f,.456f,244,17414,false);
 wash(hit,.663f,-2.399f,1.04f,.65f,.97f,.91f,1139,33918,false);
 wash(hit+.083f,-.012f,-1.968f,.75f,.45f,.72f,.64f,571,11296,false);
 wash(hit-.052f,1.108f,-2.657f,.46f,.581f,.73f,.62f,422,43270,false);
 wash(58.786f,-.44f,-.17f,1.62f,.67f,.37f,.77f,841,20165,true);
 wash(59.084f,.689f,-.28f,1.16f,.53f,.34f,.63f,402,9180,true);
 burst(61.15f,surface(.86,-1.96),146,.44,.423,81877);
 burst(61.56f,ropeGrab(61.56f),124,.36,.34,41178);
 // Massive rogue wave wall erupts between hull and swimmer, ripping the boat away and forcing him under!
 burst(62.28f,surface(1.32,-1.15),440,1.08,0.92,41454,1.35f);
 burst(62.42f,surface(.85,-1.55),390,1.15,0.88,26991,1.15f);
 wash(62.34f,1.05f,-1.45f,1.72f,.84f,.95f,.92f,980,71122,false);
 burst(62.66f,surface(.58,-2.05),260,.68,.54,17322);
 // Passing swells break gently across the empty spot during the 4 s overhead hold (no swimmer).
 burst(63.95f,surface(.72,-1.88),112,.38,.32,3472);
 burst(65.58f,surface(.88,-1.72),96,.34,.28,5512);
 if(wet>0){
  // Animated rain rings and small crowns are projected onto the rippled surface.
  float protect=S(56.11,57.11,t)*(1-S(58.24,58.96,t));
  Rnd h{71823};
  for(int k=0;k<765;k++){
   float x=h(-11,11),z=h(-10,15),delay=h(),dur=h(.214,.416),first=h();
   if(wet<first)continue;
   float a=fmodf(delay+(t-38.0f)/dur+2,1);
   V v=surface(x,z,.03);
   if(abs(x)<2.19f&&abs(z)<.95f)continue;
   P p=pv(v);
   if(p.x<0||p.x>W||p.y<max(0.f,cam.hor+10*U)||p.y>H)continue;
   float rad=m*(.021f+.114f*a);
   float fade=(1-a)*(.27f-.14f*protect);
   oval(p,rad,rad*cam.sd,.0f,silver,.45f*fade);
   stroke(p,p+P{-.017f,-.067f}*(m*(1-a)),silver,m*.012f,fade);
  }
  // Depth, different shutter lengths, and downwind streak direction.
  Rnd n{8513};float delta=t-38;
  for(int j=0;j<3640;j++){
   float threshold=n(),dist=n(),x0=n(),y0=n(),tilt=n(.21,.39),l=n(.52,1.17),wh=n(.29,.89);
   if(threshold>wet)continue;
   float v=.89f+.98f*dist+1.77f*sq(sq(dist));
   float y=fmodf(y0+delta*v+2.f,1.08f)-.04f;
   float slope=tilt+wind*.086f+.12f*sinf(.768f*t)-cam.sa*.24f;
   float x=fmodf(x0+(delta*v*(tilt+.11f)-.048f*cosf(t*1.28f))*H/W+3,1.12f)-.06f;
   float len=(10.f+sq(dist)*29.f+sq(sq(dist))*30)*l*U;
   float alpha=(.171f+.1f*sq(dist)+.045f*bolt)*(.71f+.29f*wh);
   alpha*=1-.61f*protect;
   alpha*=1-.58f*bell((x-.51f)*3.27f)*bell((y-.49f)*3.28f);
   P p{x*W,y*H};
   stroke(p,p+P{slope,1}*len,V{174,205,224},U*(wh+.3f*dist+.89f*sq(sq(dist))),alpha);
  }
 }
 film.flush();
}
// Internal lightning descends toward the point bar, breaking up in the rain.
void flareSky(){
 if(!cam.sky||bolt<.056f)return;
 float at=shot==3?31.78f:47.78f;
 float flare=bell((T-at)*13.2f)+.44f*bell((T-at-.26f)*24.f);
 if(flare<.037f)return;
 Rnd r{shot==3?28603u:25157u};
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 auto branch=[&](P p,float width,int n,float dy,float dx,bool fork,auto &self)->void{
  for(int j=0;j<n;j++){
    float a=j/float(n),k=(.14f+.54f*bell((a-.44f)*2.65f))*flare;
    P q=p+P{dx+r(-2,2)*dy,dy*r(.14f,1.27f)};
    float line=width*(1-.74f*a);
    stroke(p,q,V{145,185,237},16*line,k*.089f);
    stroke(p,q,V{195,216,255},5.7f*line,k*.19f);
    stroke(p,q,V{245,252,255},1.1f*line,k);
    if(fork&&r()<.147f)self(q,.62f*line,int(r(9,21)),dy*.687f,dy*r(-1.4f,1.4f),false,self);
    p=q;
   }
 };
 float len=cam.f*(shot==3?.167f:.121f);
 branch({W*(shot==3?.357f:.612f),cam.hor-len},U*3.19f,68,len/54.f,-.001f*cam.f,true,branch);
 film.flush();
}

