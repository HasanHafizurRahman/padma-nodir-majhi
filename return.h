// A silver fish seen in three movements. All positions are projected in metres.
V silverAt(float t){
 float x,z;
 if(shot==0){
  x=-1.65f+2.72f*S(-.15f,1.45f,t)+.18f*sinf(t*5.4f);
  z=-2.55f+1.62f*S(-.10f,1.55f,t)-.24f*sinf(t*6.1f);
 }else if(shot==2){
  // Darts out from splash, curves back briefly toward his hand, then flees as the shoal scatters.
  float a=max(0.f,t-splashT);
  float out=S(0.f,.58f,a);
  float back=S(.52f,1.18f,a)*(1.f-S(1.28f,1.68f,a));
  float flee=S(1.38f,2.45f,a);
  x=2.244f-.38f*out-.68f*back-3.15f*flee+.10f*sinf(a*6.8f);
  z=-2.155f-.46f*out+1.34f*back-2.95f*flee-.16f*sinf(a*4.9f);
 }else{
  // Return to the exact disappearance coordinates beneath the floating rope and linger quietly.
  float a=t-AFTER_SHOT_T;
  float arrive=S(.25f,2.35f,a);
  float hover=.06f*sinf(a*2.1f)*arrive;
  x=mix(-1.85f,1.02f,arrive)+hover;
  z=mix(-2.45f,-1.18f,arrive)+.05f*cosf(a*1.5f)*arrive;
 }
 V anchor=bq(x,0,shot==9?-z:z);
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
 if(shot!=0&&shot!=2&&shot!=9&&shot!=1)return;
 float k=shot==0?1-S(1.35f,2.25f,T):shot==2?S(splashT,splashT+.10f,T)*S(21.92f,21.40f,T):shot==9?S(79.35f,79.95f,T)*S(83.48f,83.05f,T):0.f;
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
 // Quiet moonlit return in J (no upbeat sunny leap).
 float leap=0.f;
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
  float w=(.024f+.11f*age)*m;
  P l=b+P{r(-1,1)*w,r(-1,1)*w*cam.sd};
  float amp=.24f+.76f*sq(sinf(r(0,6.28f)+7.8f*T));
  float g=k*amp*sq(1-age/.95f)*S(.02f,.14f,age);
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
 // A light cross-current and roll put the silver flank and amber tail gently in view.
 V fore=travel.unit();
 float bend=.68f+.26f*sin(T*4.8f);
 float bank=.28f*sinf(T*5.46f)+.12f;
 if(shot==0)bank-=.19f;
 if(shot==2)bank+=.43f*S(splashT+.6f,splashT,T);
 clay.begin(false,3);
 RiverFish fish;fish.setup(pos,fore,Y,body/m,th,bend,bank,0.f,1);
 fish.paint();
 clay.finish(film, k*.82f);
 pen=film.c;
 film.flush();
}
