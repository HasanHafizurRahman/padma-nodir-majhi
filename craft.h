#include "water.h"
P Q(float x,float y,float z=0){return boat.q(x,y,z);}
float widthAt(float x){return .548f*(1-powf(abs(x)/2.4f,1.79f));}
float board(float x){return .298f+.314f*powf(abs(x)/2.4f,2.49f)+.042f*x;}
P rim(float x,float a=0,float side=-1){return Q(x,board(x)+a,side*widthAt(x));}
V soot={6,9,15},ash={25,35,45},silver={142,183,208},gold={242,155,69};
#include "cast.h"
#include "scales.h"
float tapping(){
 float t=T;
 return (1-S(1.45,1.86,t))*(.119f+.022f*sinf(2.1f*t)-.19f*bell((t-17.f/24)*8.4f)-.169f*bell((t-26.f/24)*10.f));
}
P cork(){
 return Q(1.455f+.04f*sinf(T*3)*(1-lean(T)),.255f+.106f*lean(T)-tapping(),-.455f-tapping());
}
void inside(){
 float m=boat.scl;
 moveP(rim(-2.4));for(int j=-48;j<=48;j++)lineP(rim(j*.05f,0,1));
 for(int j=48;j>=-48;j--)lineP(rim(j*.05f));
 fillP(rgb(0x181722));
 for(int k=-5;k<6;k++){
  float r=k/6.f;for(int j=-21;j<21;j++){
   float x=.1f*j,lit=bell((x+.48f)*1.72f);
   stroke(Q(x,board(x)-.055f,widthAt(x)*r),Q(x+.1,board(x+.1)-.055f,widthAt(x+.1)*r),rgb(0x261e1a)+gold*(lit*(.18f-.018f*k)),.043f*m,.79f);
  }
 }
 for(int j=-48;j<48;j++){
  float x=j*.05f,h=bell((x+.48f)*1.7f);
  stroke(rim(x,0,1),rim(x+.05f,0,1),ash+gold*(h*.19f),m*.042f);
  stroke(rim(x,.02f,1),rim(x+.05f,.02f,1),silver,m*.008f,.7);
  if(j%6==0){
   stroke(rim(x,-.02f,1),rim(x,-.05f,-1),rgb(0x372626)+gold*(h*.25f),m*.065f);
   stroke(rim(x,-.01f,1),rim(x,-.028f,-1),gold,m*.008f,.53f);
  }
 }
 // A single long oar resting inboard and extending over the stern.
 if(T<33.68f){
 stroke(Q(-2.08,.57,.04),Q(-.12,.35,.32),soot,.053f*m);
 stroke(Q(-2.08,.585,.04),Q(-.12,.365,.32),V{102,79,56},.024f*m);
 polygon({Q(-1.76,.55,.05),Q(-1.93,.625,.03),Q(-2.32,.66,.01),Q(-2.36,.56,.01),Q(-1.97,.489,.04)},rgb(0x241b18));
 stroke(Q(-2.32,.66,.01),Q(-1.93,.625,.03),silver,m*.011f,.49f);
 }
 // Coiled rope and spare netting
 Rnd r{19361};
 for(int k=0;k<41;k++){
  float x=r(-1.62,-.77),u=r(0,.15);
  curve(Q(x,.32,-.21),Q(x-.18,.57+u,-.24),Q(x+.11,.44+u,-.24),Q(x+.25,.32,-.24),mix(ash,gold,.21f*bell((x+.45f)*1.5f)),r(.005,.022)*m,.81);
 }
}
void hull(){
 float m=boat.scl;
 // The keel and six strakes taper up towards the two stems
 auto p=[&](float x,float s){
  return Q(x*(1-.14f*s),board(x)*(1-.41f*s)-s*(.37f-.18f*powf(abs(x)/2.4f,4)), -widthAt(x)*(1-.51f*s));
 };
 moveP(p(-2.4,0));
 for(int j=-48;j<=48;j++)lineP(p(j*.05f,0));
 for(int j=48;j>=-48;j--)lineP(p(j*.05f,1));
 fillP(soot);
 Rnd R{1347};
 for(int i=0;i<6;i++){
  float s=i/6.f,l=R(.034,.105);
  for(int j=-48;j<48;j++){
   float x=j*.05f;
   float lit=bell((x+.48f)*1.5f)*(1-s)*lightPower;
   V c=V{7,12,19}+V{97,48,12}*(l*lit*3)+V{13,11,10}*(.57f+.23f*n2(x*5,s*12)-s);
   polygon({p(x,s),p(x+.053f,s),p(x+.053f,s+.17f),p(x,s+.17f)},c);
   stroke(p(x,s),p(x+.05f,s),V{32,37,41}+gold*(lit*.32f),.008f*m,.79);
  }
 }
 for(int j=0;j<640;j++){
  float a=R(-2.32,2.23),s=R(.024,.78);
  stroke(p(a,s),p(a+R(.01,.12),s+.002f),j%4?soot:mix(ash,gold,.47f*bell((a+.48f)*1.42f)),R(.003,.013)*m,R(.1,.68));
 }
 for(int j=0;j<42;j++){
  float a=R(1.745,1.965),s=R(.12,.272);
  stroke(p(a,s),p(a+R(.05,.19),s+.012f),rgb(0x989986),R(.005,.019)*m,R(.12,.68));
 }
 for(int j=-48;j<48;j++){
  float x=j*.05f,v=bell((x+.48f)*1.35f);
  stroke(rim(x),rim(x+.05f),soot,m*.062f);
  stroke(rim(x,.013f),rim(x+.05f,.013f),V{54,59,59}+gold*(v*.71f),.019f*m);
  stroke(rim(x,.026f),rim(x+.05f,.026f),mix(silver,gold,v),.008f*m,.9f);
 }
 for(int j:{-1,1}){
  float x=2.37f*j;
  stroke(rim(x,-.045f),rim(x,.088f),soot,.057f*m);
  for(int k=0;k<5;k++)stroke(rim(x-.14f*j-.021f*k),p(x-.14f*j-.021f*k,.17),V{82,74,60},.011f*m);
 }
 for(int j=0;j<19;j++){
  float x=R(-1.86,1.74);
  oval(p(x,.125f),.009f*m,.009f*m,0,rgb(0x969989),.57);
 }
}
void lantern(){
 auto lp=[](float x,float y){return Q(x-.48f,.675f+y,-.36f);};
 float m=boat.scl;
 stroke(lp(0,-.22),lp(0,-.404),rgb(0x3a2619),m*.071f);
 for(int i:{-1,1})curve(lp(0,-.18),lp(i*.151f,-.18),lp(i*.134f,.132),lp(0,.143),soot,m*.025f);
 curve(lp(-.102,.12),lp(-.09,.349),lp(.108,.349),lp(.104,.115),ash,.013*m);
 oval(lp(0,-.02),.082f*m,.121f*m,0,rgb(0xff9919));
 oval(lp(.011f*wind,.001),.039f*m,.082f*m,.06f+wind*.32f,rgb(0xfffbc2));
 for(float y:{-.2f,-.163f,.103f,.14f,.178f}){
  stroke(lp(-.084f,y),lp(.084f,y),rgb(0x1f1512),m*.045f);
  stroke(lp(-.08f,y+.017f),lp(.082f,y+.017f),gold,m*.006f);
 }
 for(int j:{-1,1})stroke(lp(j*.076,-.16),lp(-j*.073,.094),rgb(0x59371a),m*.008f,.8f);
}
void basket(bool front){
 float m=boat.scl;
 auto b=[](float x,float y){return Q(.013f+x,y+.53f,-.24f);};
 if(!front){
  oval(b(0,0),.229f*m,.079f*m,boat.tilt,soot);
  curve(b(-.221,0),b(-.216,.093),b(.191,.096),b(.226,0),gold,.021f*m,.59);
 }else{
  polygon({b(-.226,0),b(-.16,-.246),b(.168,-.246),b(.224,0),b(0,-.065)},rgb(0x693919));
  for(int j=0;j<14;j++){
   float x=j/14.f*.435f-.21f;
   stroke(b(x,-.035),b(x*.74,-.24),j%2?soot:gold,.012f*m,.4f);
  }
  for(int j=0;j<8;j++){
   float w=.22f-j*.005f,s=-.026f*j;
   curve(b(-w,s),b(-w,s-.075),b(.86*w,s-.094),b(w,s),j%2?rgb(0x442113):gold,(j?.009f:.026f)*m,.51);
  }
 }
}
#include "joints.h"
#include "figure.h"
#include "action.h"
// Only the inner side of the near rail and the front of the creel occlude
// the moving mesh. Depth-only faces let an arm pass continuously over the side.
void blockers(bool basketMask=true){
 auto hide=[](V p){return clay.rawVertex(p,{},.0006f);};
 auto plank=[&](float x,float v){
   return hide(bq(x,board(x)+.019f-v*.591f,-widthAt(x)+.016f+.18f*v));
 };
 for(int i=-26;i<39;i++){
   float x=i*.05f;
   clay.quad(plank(x,0),plank(x+.05f,0),plank(x+.05f,1),plank(x,1));
 }
 if(basketMask){
   auto edge=[&](float x,float z,float v){return hide(bq(.013f+x*(.22f-.061f*v),.53f-.27f*v,-.24f+z*.16f));};
   for(int i=0;i<16;i++){
    float a=pi*i/16,b=pi*(i+1)/16;
    clay.quad(edge(cosf(a),-sinf(a),0),edge(cosf(b),-sinf(b),0),edge(cosf(b),-sinf(b),1),edge(cosf(a),-sinf(a),1));
   }
 }
}
void renderBoat(){
 haul.pose();auto& body=haul.body;
 inside();basket(false);
 float m=boat.scl;
 oval(Q(.59f,.27f,-.03f),m*.435f,m*.159f,boat.tilt,soot,.67f);
 lantern();basket(true);hull();
 if(shot==1||shot==2)workingNet(haul.meshLeft,haul.meshRight,haul.drag,haul.closing);
 clay.begin(false,2);
 Fisher::build(body);
 if(shot==2)catchActions();
 blockers();clay.finish(props);
 if(shot==2)releaseFoam();
 P f=cork();
 if(shot==0){
   // Opening hook: subtle struggling disturbance beneath the moonlit water beside the bow net before the knocks.
   float m=boat.scl;
   float struggle=S(0.0f,0.18f,T)*S(2.15f,1.25f,T);
   if(struggle>.01f){
    for(int k=0;k<4;k++){
     float ph=fmodf(T*2.1f+k*.25f,1.f);
     V wp=bq(.95f+.28f*sinf(T*4.7f+k),.01f,-.92f-.18f*cosf(T*3.9f));
     wp.y=level(wp)+.01f;
     float rr=m*(.08f+.46f*ph);
     float al=struggle*(1.f-ph)*.52f;
     for(int l=0;l<36;l++){
      float a=tau*l/36.f;
      P p0=pv(wp)+P{cosf(a)*rr,sinf(a)*rr*max(.2f,cam.sd)};
      P p1=pv(wp)+P{cosf(a+.15f)*rr,sinf(a+.15f)*rr*max(.2f,cam.sd)};
      stroke(p0,p1,V{178,220,242},m*.009f,al);
     }
    }
   }
   // The approach of each knock gathers two small curved waves against the bow.
   for(float at:{17.f/24,26.f/24}){
    const float t=T-at;
    if(t<-.23f || t>.82f)continue;
    float k=S(-.23,.0,t)*S(.78,.12,t);
    float m=boat.scl;
    for(int j=0;j<3;j++){
     float age=t-j*.108f;
     if(age<0)continue;
     P pos=Q(1.438f-age*.19f,.023f,-.529f-.18f*age);
     float sz=m*(.073f+.61f*sqrtf(age));
     float amt=k*S(.0,.11,age)*(1-.187f*j);
     for(int l=0;l<61;l++){
      float x=.07f+l*.049f;
      auto wave=[&](float a){return pos+P{cosf(a),sinf(a)*.194f+.009f*sinf(16*a+.31f*T)}*sz;};
      stroke(wave(x),wave(x+.042f),V{184,223,238},m*.0107f,amt*(.46f+.31f*sinf(x*8+T*2)));
     }
    }
    P p=Q(1.455f,.221f,-.342f);
    stroke(p+P{-.059f,-.071f}*m,p+P{.043f,-.021f}*m,V{255,208,111},m*.029f,k);
   }
 }
 
 curve(rim(1.71,.03),rim(1.61,.06),f+P{0,-.063f}*boat.scl,f,rgb(0x8e7855),boat.scl*.014f);
 oval(f,.117f*boat.scl,.157f*boat.scl,-.34,rgb(0x3c221b));
 oval(f+P{-.022f,-.014f}*boat.scl,.101f*boat.scl,.143f*boat.scl,-.34,rgb(0xc5732f));
 oval(f+P{-.028f,-.031f}*boat.scl,.090f*boat.scl,.115f*boat.scl,-.34,rgb(0xffcd61));
 stroke(f+P{-.086,.036}*boat.scl,f+P{.087,-.022}*boat.scl,rgb(0x116487),.069f*boat.scl);
 stroke(f+P{-.042,-.022}*boat.scl,f+P{-.03,-.064}*boat.scl,V{255,252,178},.022f*boat.scl);
 props.flush();
}
