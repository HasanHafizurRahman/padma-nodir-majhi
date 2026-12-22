// Drone waypoints. Yaw, depression, projected scale, and the target on the film gate.
float gust(float t){if(t>=66.5f)return .154f-.08f*S(67,90,t);return .38f*S(7,7.53,t)*(1-S(7.6,9.4,t))+.28f*S(7,10,t)+.41f*S(11,22,t)+.20f*S(18,26,t)-.48f*S(24,25,t)*(1-S(26.6,28,t))+.5f*S(30,30.45,t)-.26f*S(31,33,t)+.20f*S(37.2,39.4,t)+.17f*S(46,47,t);}
float squallGain(float t){return S(30,39,t)*.37f+S(38,48,t)*.43f+S(47,55,t)*.2f;}
float lamplight(float t){return 1-S(57.82,58.04,t);}
float electric(float t){
 return .53f*bell((t-31.78f)*6.5f)+.14f*bell((t-32.05f)*8.f)+.71f*bell((t-40.71f)*7.2f)+.16f*bell((t-41.09f)*7)+.84f*bell((t-47.78f)*8)+.31f*bell((t-48.04f)*7)+.42f*bell((t-53.65f)*6);
}
float axis(float t){if(t>=66.5f)return 22.f+.138f*(t-66.5f);return .245f*(t-3.3f)+.126f*max(0.f,t-30)+.108f*max(0.f,t-45);}
#include "clock.h"
struct Camera{
 float f,hor,h,ang,ca,sa,dist,cx,cz,mx,my,mr,sd,cd,cy,dep,ease;
 bool sky;
 void setup(float t){
  shot=cutID(frame);
  float p=vert,a=float(frame-ed[shot])/(ed[shot+1]-ed[shot]);
  // Rehearsal frame numbers stay attached to the physical motion. New in- and out-points.
  if(shot==0)a=frame/132.f;
  if(shot==1)a=(frame-185)/79.f;
  if(shot==2)a=(frame-277)/170.f;
  if(shot==3)a=(frame-467)/115.f;
  if(shot==4)a=(frame-610)/104.f;
  if(shot==5)a=(frame-720)/96.f;
  float s=a*.5f+.5f*S(0,1,a);ease=s;
  float x,y,ppm,lens,tilt,horizon=0;
  auto gate=[&](float az,float degrees,float size,float focal,float aim,float ht){
    ang=az;tilt=degrees;ppm=size;lens=focal;x=aim;y=ht;
  };
  switch(shot){
   // A. The pole of moonlight passes from behind his shoulder to the left.
   case 0:{
    float d=.13f*a+.87f*S(.238f,1.08f,a);
    horizon=mix(.333f,.463f,d)+.055f*p;
    gate(.245f-.135f*s-.061f*p,0,129-60*d+p*(15+9*d),1980+251*p,
         .421f+.19f*s+p*(.026f-.077f*s),horizon+.267f-.105f*d+.028f*p);break;}
   // B. Clear the bow and descend to the net, leaving room on the fishing side.
   case 1:gate(1.006f-.71f*s-.086f*p,75-23*s-4*p,109+48*s+p*(12-11*s),1840+361*p,
               .58f-.149f*s+p*(-.064f+.117f*s),.461f-.048f*s+.030f*p);break;
   // C. Track the release in screen depth, easing off before the fish lands.
   case 2:{
     float arc=S(.012f,.82f,a);
     gate(-.333f+.32f*s+.078f*p,41-15*arc+9*p,191+27*arc+p*(-34-17*arc),1910+333*p,
          .416f+.044f*s+p*(.075f-.058f*s-.052f*S(.28f,.691f,a)+.024f*S(.646f,.929f,a)),.464f+.025f*s+.039f*p);break;}
   // D. Travel to the clear flank of the storm. Only the boat moves up and down.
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
   // G. One held angle from the first flood to the splash, inclining to show clear water.
   case 6:{
    float u=S(.121f,.809f,a);
    gate(.081f+.158f*s+.241f*p,27+16*u+7*p,145+24*u-p*(2+6*u),1970+463*p,
         .451f+.076f*u+p*(.015f+.029f*s),.507f-.154f*u+.066f*p);break;}
   // H. His hand and the hull. At the out point align the keel with I in projection.
   case 7:gate(.464f-.057f*s+.096f*p,56+18*s+2*p,186-75*s-6*p+3*p*s,1890+512*p,
               .567f-.051f*s-.004f*p,.303f+.12f*s+.058f*p);break;
   case 8:{
    // Match the orientation of the keel as the rain clears.
    gate(.357f-.279f*s+.094f*p,74-18*s+2*p,114-16*s+p*(-3+10*s),1890+512*p,
      .521f+.084f*s-p*(.002f+.059f*s),.397f+.137f*s+(.071f-.013f*s)*p);break;}
   case 9:case 10:{
    // The cut from the last high view goes to the warm horizon. There is no
    // cut from there to the float or the final ascent. The tilt pauses for the taps.
    float t=T-79.f;
    float reveal=S(.90f,5.65f,t),approach=S(-.19f,5.16f,t);
    float lift=S(6.39f,10.17f,t);
    float heightEase=S(6.22f,10.3f,t);
    float az=.117f-.253f*approach+.514f*heightEase+p*(.072f-.122f*approach+.093f*lift);
    float size=(70.f+20*p)+(81-23*p)*approach;
    float distance=expf((1.69f+.046f*p)*(.52f*lift+.48f*S(6.31f,9.92f,t)));
    float tilt=6.41f+p*3.69f+reveal*(50.7f+2.71f*p)+(30.9f-6.82f*p)*heightEase;
    float xx=.615f-.138f*approach+.027f*heightEase+p*(-.105f+.079f*approach+.025f*lift);
    float yy=.642f-.186f*reveal+.053f*lift+p*(.023f+.019f*reveal-.03f*lift);
    gate(az,tilt,size/distance,1920+420*p,xx,yy);break;}
  }
  sky=shot==0||shot==3||shot==5;
  f=lens*U;dist=lens/ppm;cy=y*H;dep=tilt*pi/180;
  if(sky) dep=atanf((cy-horizon*H)/f);
  sd=sinf(dep);cd=cosf(dep);h=dist*sd;hor=cy-f*sd/cd;
  sa=sinf(ang);ca=cosf(ang);
  float offset=(.5f-x)*W/ppm/U;
  cx=axis(t)+ca*offset+sa*dist*cd;cz=sa*offset-ca*dist*cd;
  mx=W*(.399f-.091f*s-.059f*p);my=hor-H*(.196f+.072f*s+.028f*p);mr=(vert?49:43)*U;
  if(shot==0){
    mx=W*(.471f-.149f*s+p*(.037f-.028f*s));
    my=hor-H*(.198f+.028f*p+.014f*s);
    mr=(vert?56:49)*U;
  }
  if(shot>=9){
   sky=hor>0.f;
   float t=T-79.f;
   mx=W*(.352f+.041f*p+.113f*S(-.6f,4.1f,t));my=hor-f*(.073f+.024f*p);
   mr=(vert?60:54)*U;
  }
 }
 P project(V p){
  float x=p.x-cx,z=p.z-cz,d=-sa*x+ca*z,k=f/(cd*d+sd*(h-p.y));
  return {W*.5f+(x*ca+z*sa)*k,cy+((h-p.y)*cd-sd*d)*k};
 }
} cam;
