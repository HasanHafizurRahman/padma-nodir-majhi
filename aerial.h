// Drone waypoints. Yaw, depression, projected scale, and the target on the film gate.
float gust(float t){if(t>=AFTERMATH_T)return .21f-.07f*S(70,86.5f,t);return .38f*S(7,7.53,t)*(1-S(7.6,9.4,t))+.28f*S(7,10,t)+.41f*S(11,22,t)+.20f*S(18,26,t)-.48f*S(24,25,t)*(1-S(26.6,28,t))+.5f*S(30,30.45,t)-.26f*S(31,33,t)+.20f*S(37.2,39.4,t)+.17f*S(46,47,t);}
float squallGain(float t){return S(30,39,t)*.37f+S(38,48,t)*.43f+S(47,55,t)*.2f;}
float lamplight(float t){return 1-S(57.82,58.04,t);}
float electric(float t){
 return .53f*bell((t-31.78f)*6.5f)+.14f*bell((t-32.05f)*8.f)+.71f*bell((t-40.71f)*7.2f)+.16f*bell((t-41.09f)*7)+.84f*bell((t-47.78f)*8)+.31f*bell((t-48.04f)*7)+.42f*bell((t-53.65f)*6);
}
float axis(float t){if(t>=AFTERMATH_T)return 22.f+.138f*(t-AFTERMATH_T);return .245f*(t-3.3f)+.126f*max(0.f,t-30)+.108f*max(0.f,t-45);}
#include "clock.h"
struct Camera{
 float f,hor,h,ang,ca,sa,dist,cx,cz,mx,my,mr,sd,cd,cy,dep,ease;
 bool sky;
 void setup(float t){
  shot=cutID(frame);
  float p=vert,a=float(frame-ed[shot])/(ed[shot+1]-ed[shot]);
  // Rehearsal frame numbers stay attached to the physical motion. Phase 6A in- and out-points.
  if(shot==0)a=frame/72.f;
  if(shot==1)a=(frame-200)/26.f;
  if(shot==2)a=(frame-293)/154.f;
  if(shot==3)a=(frame-450)/132.f;
  if(shot==4)a=(frame-582)/132.f;
  if(shot==5)a=(frame-714)/102.f;
  if(shot==6)a=(frame-846)/78.f;
  // Hold the exact same overhead composition for 4 full seconds (frames 996..1091) after disappearance.
  if(shot==7)a=min(1.f,(frame-948)/48.f);
  if(shot==8)a=(frame-1092)/36.f;
  float s=a*.5f+.5f*S(0,1,a);ease=s;
  float x,y,ppm,lens,tilt,horizon=0;
  auto gate=[&](float az,float degrees,float size,float focal,float aim,float ht){
    ang=az;tilt=degrees;ppm=size;lens=focal;x=aim;y=ht;
  };
  switch(shot){
   // A. Opening hook: tighter elevated tracking on the struggling moonlit glint & two knocks, then his steadying hand.
   case 0:{
    float d=.16f*a+.84f*S(.20f,1.04f,a);
    horizon=mix(.365f,.458f,d)+.052f*p;
    gate(.275f-.155f*s-.061f*p,0,152-58*d+p*(16+8*d),1980+251*p,
         .405f+.165f*s+p*(.026f-.06f*s),horizon+.245f-.082f*d+.028f*p);break;}
   // B. Swoop clear of the bow straight down onto the wet net pull and lantern droplets.
   case 1:gate(1.006f-.71f*s-.086f*p,75-24*s-4*p,124+48*s+p*(12-10*s),1840+361*p,
               .57f-.14f*s+p*(-.06f+.11f*s),.461f-.042f*s+.030f*p);break;
   // C. Gentle emotional push-in during his hesitation pause above the basket, easing out for release, return & scatter.
   case 2:{
     float arc=S(.012f,.82f,a);
     float holdPush=bell((a-.46f)*4.8f);
     gate(-.333f+.32f*s+.078f*p,41-15*arc+9*p,191+27*arc+26*holdPush+p*(-34-16*arc-8*holdPush),1910+333*p,
          .416f+.044f*s+p*(.075f-.058f*s-.052f*S(.28f,.691f,a)+.024f*S(.646f,.929f,a)),.464f+.025f*s+.039f*p);break;}
   // D. Travel to the clear flank of the storm wall.
   case 3:{
    float dolly=.24f*a+.76f*S(.10f,1.f,a);
    horizon=.409f+.085f*dolly+.015f*p;
    gate(.54f-.248f*s-.197f*p,0,115-52*dolly+p*(19+6*dolly),1670+460*p,
         .535f-.192f*s+p*(-.048f+.121f*s),horizon+.198f-.076f*dolly+.048f*p);break;}
   // E. Broad channel, then follow the blade as the bow tries to turn.
   case 4:gate(-.56f+.116f*s+.088f*p,58-30*s-4*p,79+46*s+17*p,
               1780+445*p,.331f+.135f*s+p*(.115f-.096f*s),.447f+.009f*s+.062f*p);break;
   // F. Low pass looking across the approaching crests to the paddler.
   case 5:{
    horizon=.322f-.049f*s+.032f*p;
    gate(.264f+.323f*s-.217f*p,0,99+19*s+15*p,1720+477*p,
         .442f+.134f*s+p*(.02f-.121f*s),horizon+.237f+.062f*s+.071f*p);break;}
   // G. One held angle from white water through the roll, fall and extinguished lantern.
   case 6:{
    float u=S(.121f,.809f,a);
    gate(.081f+.158f*s+.241f*p,27+16*u+7*p,145+24*u-p*(2+6*u),1970+463*p,
         .451f+.076f*u+p*(.015f+.029f*s),.507f-.154f*u+.066f*p);break;}
   // H. Resurface, grip rope, wave lift, slip, vanish -> HOLD identical framing for 4 full seconds (a==1).
   case 7:gate(.464f-.057f*s+.096f*p,56+18*s+2*p,186-68*s-6*p+3*p*s,1890+512*p,
               .567f-.051f*s-.004f*p,.303f+.12f*s+.058f*p);break;
   // I. Match-cut keel orientation under the same dark indigo night as the storm retreats.
   case 8:gate(.407f-.21f*s+.096f*p,74-16*s+2*p,118-18*s+p*(-3+6*s),1890+512*p,
               .516f+.06f*s-p*(.004f+.04f*s),.423f+.095f*s+(.058f-.01f*s)*p);break;
   // J. Moonlit aftermath: parting clouds, silver light on overturned hull, birds & returning amber-tailed fish.
   case 9:{
    float u=sat((T-AFTER_SHOT_T)/4.5f);
    float reveal=S(.08f,.88f,u);
    float az=.09f-.16f*u+.34f*reveal+p*(.06f-.08f*u);
    float size=(74.f+16*p)+(52.f-14*p)*S(0.f,.65f,u);
    float distance=expf((.58f+.04f*p)*S(.45f,1.f,u));
    float tilt=10.5f+p*2.5f+reveal*(38.f+2.f*p);
    float xx=.58f-.10f*reveal+p*(-.07f+.05f*reveal);
    float yy=.60f-.12f*reveal+p*(.02f+.01f*reveal);
    gate(az,tilt,size/distance,1920+420*p,xx,yy);break;}
   // K. Recreate the opening float-knock close-up: Knock, Knock, pause, THIRD KNOCK -> black.
   case 10:{
    float u=sat((T-83.5f)/3.f);
    gate(.245f-.03f*u-.055f*p,34.f+3*p,148.f+16*p,1980+251*p,
         .39f+.02f*u+.03f*p,.50f+.02f*p);break;}
  }
  sky=shot==0||shot==3||shot==5;
  f=lens*U;dist=lens/ppm;cy=y*H;dep=tilt*pi/180;
  if(sky) dep=atanf((cy-horizon*H)/f);
  sd=sinf(dep);cd=cosf(dep);h=dist*sd;hor=cy-f*sd/cd;
  sa=sinf(ang);ca=cosf(ang);
  float offset=(.5f-x)*W/ppm/U;
  cx=axis(t)+ca*offset+sa*dist*cd;cz=sa*offset-ca*dist*cd;
 if(shot==8){cx+=.58f*(1.f-S(0.f,1.f,a));cz+=.96f*(1.f-S(0.f,1.f,a));}
  mx=W*(.399f-.091f*s-.059f*p);my=hor-H*(.196f+.072f*s+.028f*p);mr=(vert?49:43)*U;
  if(shot==0){
    mx=W*(.471f-.149f*s+p*(.037f-.028f*s));
    my=hor-H*(.198f+.028f*p+.014f*s);
    mr=(vert?56:49)*U;
  }
  if(shot==9){
   sky=hor>0.f;
   float u=sat((T-AFTER_SHOT_T)/4.5f);
   mx=W*(.36f+.04f*p+.07f*u);my=hor-f*(.105f+.022f*p);
   mr=(vert?54:48)*U;
  }
 }
 P project(V p){
  float x=p.x-cx,z=p.z-cz,d=-sa*x+ca*z,k=f/(cd*d+sd*(h-p.y));
  return {W*.5f+(x*ca+z*sa)*k,cy+((h-p.y)*cd-sd*d)*k};
 }
} cam;
