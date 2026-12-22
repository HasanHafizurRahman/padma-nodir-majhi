#include "stage.h"
float dark,wind,rain,moon;
float squall(float u,float v,float t){
 if(t<22.92f)return 0; float x=u*.011f,y=v*.012f;
 return S(-.11f,.17f,1.53f*S(22.57,30.97,t)-.19f-u/1920.f+.06f*n2(x+3*t*.17f,y*.14f)+.05f*n2(x*6+t*.23f,y*.29f)+.034f*y);
}
V skyAt(float x,float y){
 float u=(x-cam.mx)/cam.f,v=(cam.hor-y)/cam.f;
 if(shot==0){
  float a=(x-cam.mx)/cam.mr,b=(y-cam.my)/cam.mr,r=sqrtf(a*a+b*b);
  float sx=u*5,sy=v*9;
  float h=fb(sx*.51f+3,sy*.41f,4),n=fb(sx+17,sy*2.1f+.6f*h,5);
  float galaxy=bell((v+.22f*u-.22f+.036f*h)*10)*(.47f+.41f*h+.44f*n);
  V c=V{1,3,11}+V{16,23,42}*bell(v*6.6f)+V{22,19,38}*galaxy;
  float trail=fb(1.54f*sx+1.8f-.09f*T,sy*6+h,6);
  float edge=S(.022f,.42f,trail+.26f*n)*S(.48,.22,v)*S(0,.047,v);
  c+=V{18,11,31}*edge;
  c+=V{19,32,53}*bell((v-.006f)*46);
  c+=V{48,50,70}*(1/(1+.035f*r*r))+V{45,57,83}*bell(r*.61f);
  if(r<1.04f){float detail=fb(a*3+51,b*3+17,6)+.27f*fb(a*14,b*14,3);V light=V{251,251,251}-V{76,69,53}*(.17f*r*r+S(.018,.52,detail)*.79f);
   c=mix(c,light,S(1.018,.98,r));}
  c=mix(c,V{51,41,87}+V{52,46,57}*bell(r*.45f),edge*.51f);
  float veil=fb(sx*1.1f-T*.221f+7,sy*3.22f+.72f*h,6);
  float line=1-S(-.07,.18,u+.17f-.34f*S(3.39,5.96,T)+.103f*veil);
  c=mix(c,V{20,24,49}+V{28,36,51}*veil,line*S(3.58,6.33,T));
  float bank=fb(sx*1.14f-T*.058f+53,sy*13+.16f*h,5);
  c=mix(c,V{16,22,46}+V{55,69,90}*max(bank,0.f),.83f*bell((v-.007f+.008f*h)*84));
  c+=V{28,32,65}*S(.1,.57,n)*galaxy;
  // Slow stratocumulus edges and secondary silver lining.
  float puff=fb(sx*1.21f-.136f*T+14,sy*1.67f+11.6f+.5f*h,5);
  float bank2=fb(sx*2.31f-.249f*T+6,sy*6.76f+7+.85f*puff,4);
  float shelf=puff+.39f*bank2+.135f*trail+.121f*S(.012f,.153f,abs(u))-.152f;
  float opening=S(1.03f,2.64f,r);
  float dens=S(-.03f,.30f,shelf)*S(.018,.045,v)*opening;
  float rimLight=bell((shelf-.004f)*11.7f)*opening*S(.012,.029,v);
  V clouds=V{14,17,43}+V{22,25,38}*(.28f+bank2-.21f*puff)+V{63,56,89}*bell(.24f*r);
  c=mix(c,clouds,.92f*dens);
  c+=V{41,52,67}*(rimLight*(.29f+.31f*bank2+bell(.228f*r)));
  c+=V{18,25,41}*bell((v-.026f)*26)*(.36f+.89f*bell(u*3.8f));
  c+=V{25,19,28}*(.70f*galaxy+.24f*edge);
  return c*V{.94f,.975f,.986f};
 }
 // The cold front builds in successive layers over the distant sandbar.
 float ray=(x-.5f*W)/cam.f;
 float dt=T-(shot==3?29.f:46.f);
 float side=shot==3?.34f:.626f;
 float xx=ray*4.92f-.145f*dt+7.86f;
 float ly=v*8.54f;
 float lo=fb(xx*.62f,ly*.96f+34,5);
 float shelf=.065f+.026f*lo+.027f*n2(xx*.87f,53.4f)+.063f*ray-(shot==5?.027f:0);
 float e=(v-shelf)*11.7f;
 float swirl=fb(xx*1.83f+14,e*1.64f+.51f*lo+1-.167f*dt,5);
 float billow=fb(xx*1.43f+swirl*.68f,ly*3.24f+10+.44f*swirl+.08f*dt,5);
 float ink=fb(xx*4.61f+.54f*lo,e*4.11f+billow+.41f*swirl,4);
 float p=e+.41f*swirl+.3f*billow+.121f*ink;
 float base=bell((v-.024f)*6);
 float h0=x/W;
 float near=bell((h0-side)*3.54f);
 float shift=T-29.f;
 float sheets=.62f*n2(xx*5.91f-ly*.53f,.41f*ly+dt*.71f)+.31f*n2(xx*19.3f-1.58f*ly,ly*.97f+.99f*dt);
 float cover=S(-.32,.31,.36f-h0+.185f*shift+.34f*lo+.19f*billow+.116f*sheets);
 float arc=bell((v-.055f+.029f*lo)*8.2f);
 float seam=bell((p+.26f)*3.1f);
 V air=V{34,55,87}+V{62,78,84}*(base*(.69f+.36f*near+.28f*lo));
 air+=V{48,28,13}*((1-cover)*arc);
 V grey=V{16,26,54}+V{33,53,76}*(.66f+.48f*lo+.21f*swirl+.21f*ink+.28f*billow);
 V ledge=V{10,15,37}+V{39,47,63}*(.33f+.57f*swirl+.87f*billow+.43f*ink+.14f*lo);
 grey=mix(grey,ledge,1-S(.23,1.57,p));
 grey+=V{31,39,50}*bell((p-.28f)*2.36f)*(.42f+.55f*swirl+.57f*ink);
 grey+=V{23,30,41}*S(.65,1.28,p+.69f*lo-.28f*ink);
 V col=mix(air,grey,S(-.225f,.11f,p));
 col+=V{24,29,41}*(seam*(.57f+.42f*near+.21f*ink));
 V veil=V{50,73,97}+V{34,43,58}*(.13f+.51f*lo+.31f*swirl+.24f*sheets+.11f*ink+.16f*near);
 float rain=(1-S(-.48,.29,p))*(.37f+.34f*cover+.141f*sheets);
 col=mix(col,veil,rain);
 float ash=fb((xx-.21f*dt)*.79f,ly*3.22f+19,5);
 float back=bell((v-.011f+.012f*ash)*29);
 col+=V{36,48,56}*(back*(.22f+.39f*ash+.4f*near));
 float fire=bell((h0-side+.041f*lo)*4.34f)*bell((v-.063f+.057f*swirl)*8.3f);
 col+=V{114,148,185}*(bolt*(.143f+1.37f*fire+.28f*near+.23f*seam));
 col=col*V{.97f,.98f,1.f}*(1-.34f*S(.099f,.35f,v));
 return col;
}
void twig(P p,float len,float a,float width,int n,Rnd& R,V col){
 P end=p+P{sinf(a),-cosf(a)}*len;
 P mid=mix(p,end,.6f)+P{R(-.16,.16)*len,0};
 P b=(end-p).normal()*width;
 polygon({p+b,mid+b*.82,end+b*.51,end-b*.56,mid-b*.86,p-b},col);
 if(n>0){
  twig(end,len*R(.59,.84),a-R(.15,.71),width*.68,n-1,R,col);
  twig(end,len*R(.61,.85),a+R(.17,.84),width*.63,n-1,R,col);
  if(n>=3)twig(mid,len*R(.38,.64),a+R(-1.3,1.3),width*.38,n-2,R,col);
 }else if(R()<.80f)for(int j=0;j<13;j++)oval(end+P{R(-1,1),R(-.65,.65)}*len*.84,R(.16,.65)*len,R(.1,.28)*len,R(-.7,.7),col,.91f);
}
void palm(P foot,float h,Rnd& R,V col){
 float s=R(-.17,.18);
 P p=foot+P{s*h,-h};
 curve(foot,foot+P{s*h,-.49f*h},p+P{.03f*h,.32f*h},p,col,h*.023);
 for(int j=0;j<16;j++){
  float a=R(-.87,.8),side=j%2?1:-1;
  P last=p;float l=R(.174,.34)*h;
  for(int k=1;k<=19;k++){
   float u=k/19.f;
   P q=p+P{side*u*cosf(a),u*sinf(a)+u*(u-.9f)*.83f}*l;
   stroke(last,q,col,(1.05f-.72f*u)*h*.012f);
   stroke(q,q+P{side*R(-.06,.14),R(.11,.27)}*l*sinf(u*pi),col,h*R(.003,.015));
   last=q;
  }
 }
}
vector<P> lights;
void bank(){
 shore.clear();pen=shore.c;
 Rnd R{u32(42762+(shot==9?0:shot)*192)};
 lights.clear();
 float hz=H*.45f;
 cairo_save(pen);float depth=shot==0||shot==9?.361f:.33f;cairo_translate(pen,0,hz*(1-depth));cairo_scale(pen,1,depth);
 for(int layer=0;layer<3;layer++){
  V c=rgb(layer==0?0x405c77:layer==1?0x223b53:0x0a1b2a);
  float y=hz+(layer==0?3:layer==1?8:17)*U;
  for(float x=-65*U;x<W+65*U;x+=U*R(1,6)){
   float u=x/W;
   float bend=layer==2?max(S(shot==1?.38f:.161f,.027,u),S(shot==1?.88f:.72f,.95,u)):layer==1?.56f+.43f*S(.38,.84,u):.85f;
   float h=U*(layer==0?34:layer==1?48:84)*bend*(.71f+.45f*fb(6*u+layer*9,5,4)+.19f*n2(26*u,12*layer));
   if(h<.4f)continue;
   float yy=y+(layer==2?(bend*13+R(-2,2))*U:0);
   float top=yy-h*R(.63,1.13);
   polygon({{x-9*U,yy},{x-5*U,top},{x+6*U,top},{x+9*U,yy}},c);
   if(layer==2&&R()<.21f)twig({x,yy},h*R(.28,.63),R(-.24,.24),h*.023,4,R,c);
   for(int j=0;j<27;j++){
    P cp={x+h*R(-.23,.23),top+h*R(-.12,.20)};
    oval(cp,R(.025,.14)*h,R(.035,.15)*h,R(-.5,.5),c);
   }
   if(h>12*U&&R()<(layer==2?.04f:.028f))palm({x,yy},h*R(1.4,2.40),R,c);
  }
 }
 // Fork on the point bar. The same seed and position are held for the return.
 float trX=W*(shot==1?.23f:shot==6?.94f:vert?.862f:.817f),trH=U*(shot==1?194:vert?175:160);
 cairo_save(pen);cairo_translate(pen,trX*.51,0);cairo_scale(pen,.49,1);V treeC=rgb(0x091725);Rnd tr{87134};
 P foot={trX,hz+21*U},fork=foot+P{-.017f,-.324f}*trH;
 polygon({foot+P{-8*U,0},fork+P{-4*U,-3*U},fork+P{6*U,0},foot+P{8*U,0}},treeC);
 twig(fork,trH*.27f,-.51f,4.3f*U,5,tr,treeC);
 twig(fork,trH*.32f,.44f,5.1f*U,5,tr,treeC);
 cairo_restore(pen);for(int j=0;j<4;j++)palm({U*23+W*(.039f+j*.029f),hz+14*U},U*R(78,143),R,treeC);
 for(float u:{.18f,.198f,.231f,.238f,.48f,.55f,.558f,.643f,.70f,.735f,.95f}){
  P p{W*u,(hz+U*R(-3,-.6))};lights.push_back(p);
 }
 cairo_restore(pen);shore.blur(max(1,int(U+.3f)),1);
}
void heavens(){
 if(!cam.sky)return;int w=W/2,hh=min(H/2,int(cam.hor/2)+25);
 vector<V> sky(w*hh);
 for(int j=0;j<hh;j++)for(int i=0;i<w;i++)sky[j*w+i]=skyAt(2*i,2*j);
 for(int j=0;j<hh*2-2;j++){
  float yy=(cam.hor-j)/U;
  for(int i=0;i<W;i++){
   int k=j/2*w+i/2;
   V c=mix(sky[k],sky[k+w],.5f*(j&1));
   if(i&1 && i<W-1)c=mix(c,mix(sky[k+1],sky[k+w+1],.5f*(j&1)),.5f);
   if(yy<340){
    u32 b=shore.at(i,clamp(int(j+H*.45f-cam.hor),0,H-1));
    float m=bell((yy-4)*.052f)*(.43f+.21f*fb(i/(U*165.f)-T*.061f,yy*.14f,3));
    if(b>>24)c=over(c,b,shot==0?.91f:(.37f+.46f*(1-S(29,33,T)))*(1-.72f*bolt));
    if(shot==0){
     float w=(i-cam.mx)/cam.f;
     float gap=bell(w*4.97f);
     float lift=bell((yy-19-8*n2(i*.004f/U-T*.079f,3.7f))*.039f);
     c+=V{8,16,25}*(gap*lift);
     m*=.48f;
    }
    c=mix(c,V{108,149,171}*(1-.42f*dark),m);
    if(T>22.92f){
     float wet=S(-.24f,.26f,.33f-(i/float(W))+.178f*(T-29)+.17f*n2(i*.002f/U-T*.15f,yy*.008f));
     float a=(i+.21f*j)/U-T*13;
     c=mix(c,V{39,61,91}+V{57,74,88}*bolt+V{7,9,12}*(.6f*n2(a*.064f,yy*.005f)+.55f*n2(a*.014f,T*.54f)+.35f*n2(a*.166f,yy*.006f)),wet*S(133,7,yy)*.629f);
    }
   }
   film.at(i,j)=pack(c);
  }
 }
 if(shot==0){
   for(P p:lights){
    p.y+=cam.hor-H*.45f;
    float u=p.x/W;
    V candle=V{229,142,56}*((.79f+.18f*sinf(106*u))*(1+.119f*sinf(T*3+u*1023)));
    glow(film,p,12*U,7*U,candle*.46f,13);glow(film,p,2.68f*U,1.92f*U,candle);
   }
   Rnd r{4635};
   for(int k=0;k<4360;k++){
    float a=r(-.73f,.84f),b=r(.015f,.89f),s=r(),pop=r(),t=r(0,6.3);
    float x=cam.mx+a*cam.f,y=cam.hor-b*cam.f;
    if(x<0||x>=W||y<0||y>cam.hor||sq(x-cam.mx)+sq(y-cam.my)<sq(cam.mr*1.05f))continue;
    float star=(.32f+.58f*pop)*(.86f+.14f*sinf(T*1.47f+t))*S(.013,.08,b)*(1-.83f*S(3.8,6.34,T));
    V l=(k%7?V{118,176,247}:V{246,188,188})*star;
    float size=(.76f+1.032f*s+1.84f*sq(sq(sq(s))))*U;
    glow(film,{x,y},max(size,.82f),max(size,.82f),l,1);
    if(s>.863f)glow(film,{x,y},6*size,6*size,l*.36f,19);
    if(s>.992f){glow(film,{x,y},1.25f*U,9*size,l*.43f,12);glow(film,{x,y},6*size,1.69f*U,l*.52f,21);}
   }
   return;
 }
 Rnd R{3564};
 for(int i=0;i<720;i++){
  float x=R(0,W),y=R(0,cam.hor),s=R(.7,2.25)*U;
  float g=S(89,24,rgb(film.at(int(x),int(y))).y);
  glow(film,{x,y},s,s,V{85,99,108}*(g*R(.22,.97)*(1-dark)*(.9f+.1f*sinf(T*2+i))),1.4);
 }
 for(P p:lights){p.y+=cam.hor-H*.45f;
  float u=p.x/W,l=1-S(28.3f+3.75f*u,28.97f+3.75f*u,T);
  V c=V{197,127,61}*(l*(.68f+.15f*sinf(943*u))*(1+.07f*sinf(T*3+u*1023)));
  glow(film,p,8*U,6*U,c*.51f,16);glow(film,p,1.98f*U,1.72f*U,c,1);
 }
}
