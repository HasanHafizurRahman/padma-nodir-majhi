// A silver fish seen in three movements. All positions are projected in metres.
V silverAt(float t){
 float x,z;
 if(shot==0){
  x=-2.14f+3.26f*S(-.33f,1.18f,t)+.39f*t;
  z=-3.19f+2.29f*S(-.14f,1.23f,t)-.34f*sinf(t*5.25f);
 }else if(shot==2){
  float a=max(0.f,t-splashT);
  x=2.244f+.161f*sinf(6.8f*a)-2.13f*S(0,1.88f,a)-.99f*S(1.83f,2.47f,a);
  z=-2.155f-.32f*sinf(a*4.95f)+1.17f*S(0,1.63f,a)-4.51f*S(1.77f,2.63f,a);
 }else{
  // Hold briefly below the idle float, then follow the first widening ring.
  float a=t-81.75f;
  float theta=2.13f*(a-1.43f)+2.91f;
  x=mix(-2.9f,1.61f,S(-.25f,1.84f,a))+.53f*cosf(theta)*S(.4f,1.66f,a);
  z=-1.55f-.416f*sinf(theta)-.21f*sin(1.81*a);
  x-=.39f*bell((a-1.045f)*3.58f);
  x-=3.6f*S(3.65f,5.59f,a);z-=1.1f*S(3.27f,4.76f,a);
 }
 V anchor=bq(x,0,shot==10?-z:z);
 anchor.y=mix(anchor.y,level(anchor),.86f);
 return anchor;
}
// One uninterrupted trajectory from under the boat to above the first skin of water.
constexpr float flightIn=82.8125f, flightOut=83.335f;
V skipAt(float t){
 float q=sat((t-flightIn)/(flightOut-flightIn));
 V start=silverAt(flightIn),finish=silverAt(flightOut);
 start.y=level(start);finish.y=level(finish);
 return mix(start,finish,q)+V{0,4.905f*sq(flightOut-flightIn)*q*(1-q),0};
}
P turnAt(float t){
 if(shot==10&&t>=flightIn&&t<=flightOut)return pv(skipAt(t));
 return pv(silverAt(t));
}
void littleLife(){
 float m=boat.scl;
 bool dusk=shot<=2;
 if(shot!=0&&shot!=2&&shot!=10&&shot!=1)return;
 float k=shot==0?1-S(.69f,1.53f,T):shot==2?S(splashT,splashT+.13f,T)*S(21.89f,21.34f,T):shot==10?S(81.75f,82.26f,T)*S(87.63f,86.09f,T):0.f;
 if(shot==2||shot==1){
  Rnd seeds{3665};
  float a=1.09f*S(13.78f,17.14f,T);
  float flee=S(20.8f,21.93f,T);
  for(int j=0;j<62;j++){
   float r=seeds(.84f,4.78f),s=seeds(0,6.28f),b=seeds(.48f,1.04f);
   float u=seeds(.62f,1.65f),phase=s+T*u*.39f;
   float x=1.33f+r*cosf(phase)+flee*(3.4f*cosf(phase)-1.5f),z=-2.23f+.91f*r*sinf(phase)-flee*(u+2.03f);
   V start=bq(x,0,z);start.y=level(start);
   P tip=pv(start),d=pv(start+V{-.105f*sinf(phase)+.45f*cosf(phase)*flee,0,.103f*cosf(phase)-.33f*flee})-tip;
   float l=(.12f+.52f*sq(sin(T*u*2.67f+s)))*b*(1-flee)*(.68f+a*.45f);
   glow(film,tip,15*U,9*U,V{17,89,108}*l,4);
   glow(film,tip,4*U,3.8*U,V{99,156,184}*l,1);
   if(j%2==1)glow(film,tip+d*.42f,3*U,2.7*U,V{35,119,168}*l);
  }
 }
 if(k<.0001f)return;
 float body=(shot==0?.442f:.444f)*m;
 P tip=turnAt(T),v=turnAt(T+.027f)-turnAt(T-.027f);
 P side=v.normal(),f=side.normal()*-1;
 float th=T*17.9f;
 float leap=shot==10?S(flightIn,flightIn+.067f,T)*S(flightOut,flightOut-.092f,T):0;
 if(leap>0){
   V a=skipAt(T);float h=a.y-level(a);a.y=level(a);
   P q=pv(a),d=f*(body*.43f);
   pen=film.c;cairo_surface_mark_dirty(film.surf);
   for(int ix=0;ix<24;ix++){
    float u=ix/23.f-.5f;
    P l=q+d*(u*1.86f)+P{.009f*m*sinf(T*6+22*u),.009f*m*cosf(T*8+17*u)};
    stroke(l,l+d*.133f,V{14,57,66},m*(.043f+.067f*sq(cosf(u*3))),.135f*leap);
   }
   film.flush();
 }
 // Flecks in the wake travel at successively decreasing velocities.
 Rnd r{2784};
 for(int i=150;i>=0;i--){
  float age=r(0,.929f);
  P b=turnAt(T-age);
  if(shot==10&&T-age>=flightIn&&T-age<=flightOut){
   V q=skipAt(T-age);q.y=level(q);b=pv(q);
  }float w=(.024f+.11f*age)*m;
  P l=b+P{r(-1,1)*w,r(-1,1)*w*cam.sd};
  float amp=.24f+.76f*sq(sinf(r(0,6.28f)+7.8f*T));
  float g=k*amp*sq(1-age/.95f)*S(.02f,.14f,age);
  if(shot==10)g*=1-.97f*S(flightIn,flightIn+.066f,T-age)*S(flightOut,flightOut-.061f,T-age);
  if(shot==2)g*=S(splashT,splashT+.045f,T-age);
  glow(film,l,5.1f*U,4.2f*U,V{38,65,76}*g);
  glow(film,l,.135f*m,.11f*m,(shot==0?V{4,31,42}:V{4,24,32})*g,4);
 }
 glow(film,tip,.92f*m,(.32f+.36f*cam.sd)*m,(shot==0?V{3,17,34}:V{4,24,30})*(k*(1-.94f*leap)),4);
 glow(film,tip,.48f*m,.34f*m,(shot==0?V{7,31,29}:V{7,16,17})*(k*(1-.94f*leap)),2);
 if(shot==0){
  pen=film.c;cairo_surface_mark_dirty(film.surf);
  for(int sign:{-1,1}){
   for(int i=0;i<31;i++){
    float a=i*.021f;
    auto point=[&](float age){
     P pos=turnAt(T-age);
     return pos+P{-.08f,sign*(.061f+.29f*age)*cam.sd+.006f*sinf(37*T+28.f*age)}*m;
    };
    stroke(point(a),point(a+.02f),V{154,213,249},.011f*m,k*S(.66,.016,a)*(.64f+.21f*sinf(67*a+7*T)));
   }
  }
  film.flush();
  glow(film,tip,body*.66f,.051f*m,V{27,48,52}*k);
 }
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 film.flush();
 V pos=silverAt(T);
 V travel=(silverAt(T+.032f)-silverAt(T-.032f));travel.y=0;
 float wetting=0;
 if(shot==10){
    float d=(T-flightIn)/(flightOut-flightIn);
    float ramp=S(-.16f,.068f,d)*S(1.14f,.915f,d);
    V v=skipAt(flightOut)-skipAt(flightIn);
    v.y=4.905f*sq(flightOut-flightIn)*(1-2*d);
    travel=mix(travel.unit(),v.unit(),ramp);
    if(d>=0&&d<=1)pos=skipAt(T);
    wetting=S(.4f,.0f,abs(d-.045f))+S(.25f,.0f,abs(d-.98f));
 }
 // A light cross-current and roll put the silver flank in and out of view.
 V fore=travel.unit();
 float bend=.68f+.26f*sin(T*4.8f)+.23f*leap;
 float bank=.28f*sinf(T*5.46f)+.12f;
 if(shot==10)bank+=.52f*leap;
 if(shot==0)bank-=.19f;
 if(shot==2)bank+=.43f*S(splashT+.6f,splashT,T);
 clay.begin(false,3);
 RiverFish fish;fish.setup(pos,fore,Y,body/m,th,bend,bank,leap,1);
 fish.paint();
 clay.finish(film, k*(.72f+.28f*leap-.078f*wetting));
 pen=film.c;
 if(shot==10){
   // Gravity-driven beads. A leading shiver at take-off, then a directional fan.
   Rnd rr{399261};
   for(int s=0;s<=1;s++){
     float at=s?flightOut:flightIn;
     V a=skipAt(at);a.y=level(a);
     for(int j=0;j<79;j++){
       float t=T-at-rr(-.021,.089),u=rr(-.38,.73),v=rr(.19,1.92),w=rr(-.86,.76),scale=rr(.004,.015);
       if(t<0||t>.5f)continue;
       V b=a+V{u*t,(v-4.905f*t)*t,w*t};
       if(b.y<level(b))continue;
       stroke(pv(b),pv(b+V{u,v-9.81f*t,w}*.012f),V{255,233,186},scale*m,rr(.43,.84));
     }
   }
 }
 film.flush();
}
