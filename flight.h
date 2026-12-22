#include "momentum.h"
void spar(P a,P b,float w,float z,V c,V edge,bool front=true){
 P n=(b-a).normal();
 polygon({a+n*w,b+n*z,b-n*z,a-n*w},c);oval(a,w,w,0,c);oval(b,z,z,0,c);
 stroke(a+n*(front?-w:w),b+n*(front?-z:z),edge,max(.39f,w*.21f),.83f);
}
void oar(){
 auto&A=act;if(T<33.68f)return;
 P a=pv(A.grip),b=pv(A.blade),d=(b-a).normal()*A.m;
 P neck=mix(a,b,.677f);
 float g=lamplight(T)*(1-S(48.86,50.1,T));
 V col=block?V{77,41,20}:V{45,30,24}+gold*(.12f*g);
 spar(a,neck,.032*A.m,.022*A.m,col,silver*.81f);
 P side=d*(.109f-.06f*A.plant);
 moveP(neck);bend(neck+side*.31f,mix(neck,b,.23f)+side,b+side*.83f);lineP(b-side*.79f);bend(mix(neck,b,.21f)-side,neck-side*.43f,neck);fillP(col);
 stroke(neck,b,silver,.016f*A.m,.66);
 stroke(b-side*.79f,b+side*.83f,gold,.014f*A.m,.71f);
 if(A.plant>.01f||T>49.31){
  float f=T>49.31?.48f:A.plant;
  stroke(mix(neck,b,.5),b,V{60,109,133},.164f*A.m,.61f*f);
  for(int j=0;j<6;j++){
   float u=j*.73f+T*5;
   oval(b+P{.126f*cosf(u),.047f*sinf(u*2)}*A.m,.079f*A.m,.012f*A.m,.21f,silver,.65f*f);
  }
 }
}

void fisherman(){
  if(T>58.582f)return;
  Form &f=act.body;
  clay.begin(T>57.628f);
  Fisher::build(f);
  if(T<57.444f)blockers(T<55.77f);
  clay.finish(props,S(58.58f,58.34f,T));
}
void bottomHull(){
 float m=boat.scl;
 struct Quad{P a,b,c,d;float z;V col;float grain;V w[4];};vector<Quad> quads;
 auto body=[](float u,float theta){
  float w=widthAt(u),r=max(0.f,sinf(theta));
  float y=board(u)-(.526f+.033f*fabsf(u))*r;
  if(T>=AFTERMATH_T)y+=(.263f*sq(u/2.4f)*sq(u/2.4f)-.042f*u-.063f)*r;
  return bq(u*(1-.094f*r),y,w*cosf(theta));
 };
 for(int j=0;j<40;j++)for(int k=0;k<16;k++){
  float x=j*.12f-2.4f,a=k*pi/16.f,b=a+pi/16.f;
  V l=body(x,a),r=body(x+.12f,b),z=(l+r)*.5f;
  float under=S(.09f,-.21f,z.y-level(z));
  float depth=(-cam.sa*z.x+cam.ca*z.z)*cam.cd-z.y*cam.sd;
  float light=.44f+.45f*cosf(a-1.12f+boat.roll)+.11f*sinf(k*34.1f);
  V c=block?V{52,66,81}+V{32,36,40}*light:V{9,12,17}+V{45,34,29}*light;
  if(k==8||k==7)c+=V{16,12,5};
  if(T>=AFTERMATH_T){
   // Dark indigo moonlit aftermath: wet charcoal planks with cold silver rim sheen.
   float key=bell((a-1.31f)*1.5f);
   float plank=.52f+.25f*sinf(57*k)+.16f*sinf(17*k+x*2.4f);
   float moonLit=shot==8?.55f:.38f+.56f*S(.16f,.74f,cam.sd);
   c=V{8,13,24}+V{14,22,36}*(plank*moonLit)+V{26,40,58}*(key*moonLit);
   c+=V{18,30,46}*bell((a-2.36f)*3.41f);
   float rim=bell((a-2.357f)*10.3f);
   float glint=.44f+.36f*n2(x*3.2f+k*.32f,.052f*T)+.15f*n2(x*14.5f,k*.72f);
   c+=V{94,126,158}*(glint*rim*moonLit);
   c+=V{8,12,18}*(glint-.46f);
   if(k==8||k==7)c+=V{10,16,24};
   if(k==10||k==4)c=c*.7f;
   if(k>6&&x>1.5&&x<1.93)c+=V{52,66,82}*(.75f+.20f*sinf(k*27+x*13));
   if(shot>=9)c=c*(.68f+.32f*S(.15f,.61f,cam.sd));
  }
  if(k>11&&x>1.63&&x<2.11)c+=V{64,74,86}*(.85f+.25f*sinf(k*27+x*13));
  if(T>=AFTERMATH_T)c=mix(c,V{16,32,54},under*.64f);
  else c=mix(c,V{39,71,90},under*.72f);
  quads.push_back({pv(l),pv(body(x+.12f,a)),pv(r),pv(body(x,b)),depth,c,light,{l,body(x+.12f,a),r,body(x,b)}});
 }
 sort(quads.begin(),quads.end(),[](Quad a,Quad b){return a.z>b.z;});
 for(auto q:quads){
  if(T>=AFTERMATH_T||T>=59.14f){
    // Clip each strake at the moving local waterline before projection.
    V v[10];int count=0;
    auto waterline=[](V a){return a.y-level(a)+(T<60?.55f*(1-S(59.14,59.98,T)):0.f);};
    bool clipped=false;
    for(int i=0;i<4;i++){
      V u=q.w[i],w=q.w[(i+1)&3];
      float x=waterline(u),y=waterline(w);
      if(x>=0)v[count++]=u;else clipped=true;
      if(x*y<0)v[count++]=mix(u,w,x/(x-y));
    }
    if(count<3)continue;
    for(int j=0;j<2;j++){
     moveP(pv(v[0]));for(int i=1;i<count;i++)lineP(pv(v[i]));cairo_close_path(pen);
     if(!j)endP(q.col,1.14f);else fillP(q.col);
    }
    if(clipped)continue;
    stroke(q.a,q.b,rgb(0x121926),.0097f*m,.71);
    stroke(mix(q.a,q.d,.21),mix(q.b,q.c,.19),V{146,176,204},m*.0055f,.42f);
    stroke(mix(q.a,q.d,.54),mix(q.b,q.c,.58),V{14,19,28},m*.005f,.46f);
    continue;
  }
  moveP(q.a);lineP(q.b);lineP(q.c);lineP(q.d);cairo_close_path(pen);endP(q.col,1.32);
  polygon({q.a,q.b,q.c,q.d},q.col);
  stroke(q.a,q.b,block?q.col:mix(V{54,62,67},silver,q.grain*.69f),.0087f*m,.69f);
  if(!block)stroke(mix(q.a,q.d,.31),mix(q.b,q.c,.36),soot,m*.007f,.65f);
 }
}
#include "survivor.h"
void stormCraft(){
 act.pose();
 float m=boat.scl;
 if(T<57.898f){
  inside();basket(false);
  if(T<33.5f){
    float free=S(30.91f,31.58f,T);
    workingNet(mix(act.body.hand[0],bq(.811f,.292f,-.512f),free),mix(act.body.hand[1],bq(1.19f,.313f,-.433f),free),0,0,true);
  }
  basket(true);hull();
  if(T>47.27){
   float flood=.44f*S(47.27,47.78,T)+.56f*spill(T);
   for(int j=0;j<27;j++){
    float a=j/27.f-.45f+.043f*sinf(j*1.43f+T*6.3f);
    curve(Q(-1.38,.361,a*.65),Q(-.81,.309,a*.76),Q(.6,.32,a*.82),Q(1.3,.41,a*.56),j%8?rgb(0x243b4d):silver,.028f*m,flood*.52f);
   }
  }
  
  if(T>57.58f){
    props.flush();auto inner=props.p;props.clear();bottomHull();props.flush();
    float f=S(57.59f,57.891f,T);
    for(int j=0;j<H*W;j++){
      u32 a=inner[j],b=props.p[j];
      if(a|b){int alpha=mix(float(a>>24),float(b>>24),f);
       props.p[j]=(u32(alpha)<<24)|(pack(mix(rgb(a),rgb(b),f))&0xffffff);}
    }
    cairo_surface_mark_dirty(props.surf);
  }
  lantern();
 }else{bottomHull();if(T<57.99f)lantern();}
 oar();
 fisherman();swim();
 P f=mix(cork(),pv(freeFloat()),S(57.18,58.67,T));
 if(T>=60.f){
  // Wet tether line snaps straight and taut when he grips it, then goes slack after he vanishes.
  float ten=ropeTension(T);
  V ropeCol=mix(rgb(0x8a7d66),rgb(0xd4dde5),.45f*ten);
  for(int k=0;k<12;k++){
   stroke(pv(ropePoint(k/12.f,T)),pv(ropePoint((k+1)/12.f,T)),ropeCol,m*(.019f-.004f*ten),.92f);
  }
 }else{
  curve(rim(1.71,.03),rim(1.61,.06),f+P{0,-.063f}*m,f,rgb(0xa1875a),m*.018f);
 }
 oval(f,.105f*m,.149f*m,-.43,rgb(0x3c2422));
 oval(f,.091f*m,.134f*m,-.43,rgb(0xd89436));
 oval(f+P{-.017,-.043}*m,.075f*m,.082f*m,-.43,rgb(0xf3c068));
 stroke(f+P{-.081,.026}*m,f+P{.082,-.011}*m,rgb(0x16587c),.057f*m);
 oval(f+P{-.04f,-.085f}*m,m*.031f,m*.023f,.2f,V{255,241,164});
 props.flush();
}
