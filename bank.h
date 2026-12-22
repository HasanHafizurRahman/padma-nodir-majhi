#include "craft.h"
#include "spindrift.h"
void reeds(){
 fg.clear();pen=fg.c;
 Rnd r{u32(72012+823*shot+vert)};
 for(int i=0;i< (shot==1?29:59);i++){
  bool left= i%3==0 || ((i%3==1)==(shot!=2));
  float x0=left?r(-.081f,.127f):r(.91f,1.091f);
  float size=shot==1?.52f:shot==2?(vert?.836f:1.13f):(vert?.88f:1.f);
  if(shot==0)size*=vert?.66f:.83f; if(!left)size*=shot==0?.72f:1;
  float h=(T>=30?.63f:.77f)*size*(vert?823:617)*r(.4,1.08)*U*(left?1-S(.0,.24,x0):1-S(1,.8,x0));
  float leave=S(-.56f,4.71f,T);
  P base={x0*W-U*(left?1:-1)*(leave*275+22),H+h*(.35f+.97f*leave)};
  float phase=r(-2,2),s=r(-.31,.47)*(left?1:-1);
  float w=gust(T-(left?0:.31f));
  float windx=1.168f*S(30,30.76f,T)+(.58f*w+.042f)*sinf(T*2.78f+phase)*.37f+.42f*w+.13f*w*sinf(T*4.51f+phase*.7f);
  V c=mix(V{3,9,16},V{16,32,38},r(0,.51f));
  auto point=[&](float a){return base+P{h*(s*a+(windx+.077f*sinf(phase))*a*a),-h*a*(1-.18f*windx*a)};};
  float width=r(2.1,6)*U;
  curve(base,point(.33),point(.66),point(1),c,width);
  for(int j=0;j<7;j++){
   P p=point(r(.15,.92));
   float side=r()>.5?1:-1;
   float l=h*r(.18,.51);
   P d={l*(side*r(.35,1)+windx),l*r(-.79,.37)};
   P q=p+d,mid=mix(p,q,.44)+P{0,-l*r(.18,.56)};
   moveP(p);bend(mix(p,mid,.81),mid+P{0,-width*3},q);
   bend(mid+P{0,width*4},mix(p,mid,.55)+P{0,width*2.5f},p);
   fillP(c);
   curve(p,mix(p,mid,.81),mid+P{0,-width*3},q,V{45,69,75},width*.24f,.48);
  }
  if(r()<.39){
   P top=point(1);
   V seed=mix(c,V{71,64,48},r(.22,.71));
   for(int j=0;j<34;j++){
    float a=r(.87,1.063);
    P p=point(a),q=p+P{r(-.031,.031)+.046f*windx,r(-.075,-.014)}*h;
    stroke(p,q,seed,width*.44f);
    oval(q,.005f*h,.023f*h,s+windx+.18f*r(-1,1),seed,.7);
   }
  }
 }
 fg.blur(roundf((7.0f+2.f*S(0,3,T))*U),2);
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  u32 a=fg.at(i,j);
  if(a){auto &q=film.at(i,j);q=pack(over(rgb(q),a));}
 }
}
void hyacinth(){
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 Rnd r{u32(72738+shot*1551)};
 for(int j=0;j<9;j++){
  float center=(j%3==0?r(.779,.986):r(-.14,.11)),scale=r(.59,1.24);
  float t=T-ed[shot]/24.f;
  P p={(center+t*.006f)*W,H*((j%4==1&&!cam.sky?.039f:.765f)+.155f*(scale-.7f)+.021f*sinf(j*64))};
  float g=scale*U*(vert?.84f:1);
  for(int k=0;k<52;k++){
   P q=p+P{r(-89,89),r(-8,9)*(1+cam.sd*4)}*g;
   q.y+=(sin(T*3.9f-.039f*q.x+4*j)*(1+wind*3.5f))*U;
   float len=r(7,29)*g;
   float a=r(-1.02,1.02)+wind*.53f+.09f*sinf(T*4.2f+j);
   P tip=q+P{sinf(a),-cosf(a)}*len;
   oval(q+P{0,len*.15f},len*.78f,len*.13f,.02,V{7,15,19},.65);
   stroke(q,tip,rgb(0x14262a),.11f*len);oval(tip,len*.36f,len*.41f,a,V{8,25,28});
   curve(tip+P{-.29f,-.23f}*len,tip+P{-.16f,-.56f}*len,tip+P{.27f,-.52f}*len,tip+P{.34f,-.12f}*len,V{71,99,93},len*.062f,.68);
  }
 }
 film.flush();
}
void insects(){
 if(T>10.31)return;
 Rnd r{3511};
 for(int j=0;j<16;j++){
  float f=r(.6,1.7),a=r(0,22),x=j%3?r(.018,.235):r(.792,.985);
  float y=r(.57,.932);
  P p={x*W+U*(42*sinf(f*T+a)+26*sinf(.61f*T+1.5f*a)+68*S(3.69,5.63,T)),y*H+U*(34*cosf(.887f*f*T+2.73f*a)+9*sinf(f*T*2.7f))};
  float l=S(-.33,.964,sinf(T*r(1.41,3.87)+a))*(1-S(3.61,5.34,T));
  float s=r(.85,2.57)*U;
  glow(film,p,s*7.3,s*7.3,V{74,85,20}*l,12);
  glow(film,p,s*1.38f,s*1.27f,V{231,216,102}*l,.7);
 }
}
void finish(){
 Rnd R{u32(frame+16431)};
 for(int j=0;j<H;j++){
  float v=sq(2.f*j/H-1);
  for(int i=0;i<W;i++){
   float u=sq(2.f*i/W-1);
   float mask=1-.128f*u-.136f*v-.061f*u*v;
   auto& q=film.at(i,j);
   V c=rgb(q);
   float grain=(R()+R()-1)*2.36f;
   float lum=.262f*c.x+.64f*c.y+.098f*c.z;
   float lo=1-S(14,114,lum), mid=S(17,84,lum)*(1-S(124,239,lum));
   c=c*V{.992f,1.021f,1.037f}*(mask*(.941f+.081f*S(52,156,lum)));
   c+=V{1.8f,-.6f,5.7f}*lo+V{-3.2f,7.5f,9.8f}*mid;
   c+=V{9,4,-4}*S(137,227,lum);
   if(T>=30.f)c=mix(c,V{lum*.99f,lum,lum*1.01f}*mask,.166f*force);
   c+=V{1.5f+grain,1.4f+grain,3.2f+grain};
   q=pack(c);
  }
 }
}
// Two shutter samples, 1/48s exposure. Re-use slow optical layers within the shutter.
#include "light.h"
#include "return.h"
#include "morning.h"
void beauty(bool full){
 if(T>=AFTERMATH_T){morning();return;}
 heavens();
 if(T>=29){
  flareSky();
  stormCraft();
  if(full && (T>56.79f && T<58.41f || T>61.022f && T<63.05f)){
    // A continuous exposure of the loose limbs. Keep the water, rain and
    // distant cloud field stable for the shutter interval. Average premultiplied colours.
    float base=T;
    constexpr int N=6;
    int x0=max(0,int(boat.center.x-3.59f*boat.scl)),x1=min(W,int(boat.center.x+3.59f*boat.scl));
    int y0=max(0,int(boat.center.y-3.18f*boat.scl)),y1=min(H,int(boat.center.y+4.87f*boat.scl));
    auto orig=props.p;
    vector<uint64_t> sum((x1-x0)*(y1-y0));
    for(int sample=0;sample<N;sample++){
      if(sample){
       T=base+(.015f*sample/(N-1));boat.setup();
       props.clear();pen=props.c;stormCraft();
      }
      for(int j=y0;j<y1;j++)for(int i=x0;i<x1;i++){
       u32 c=props.p[j*W+i];
       if(!c)continue;
       sum[(j-y0)*(x1-x0)+i-x0]+=uint64_t(c&0x00ff00ffu)+(uint64_t((c>>8)&0x00ff00ffu)<<32);
      }
    }
    props.p.swap(orig);
    for(int j=y0;j<y1;j++)for(int i=x0;i<x1;i++){
     uint64_t s=sum[(j-y0)*(x1-x0)+i-x0];u32 c=0;
     if(s)for(int k=0;k<4;k++)c|=u32((((s>>(16*k))&65535ull)+N/2)/N)<<((k%2)*16+(k/2)*8);
     props.p[j*W+i]=c;
    }
    // The surface owns the original allocation, so copy back without a reallocation.
    copy(props.p.begin(),props.p.end(),orig.begin());props.p.swap(orig);
    cairo_surface_mark_dirty(props.surf);T=base;boat.setup();
  }else if(full){
    auto original=props.p;
    T+=.015f;boat.setup();
    props.clear();pen=props.c;stormCraft();
    for(int i=0;i<W*H;i++){
     u32 a=original[i],b=props.p[i];
     props.p[i]=(a&b)+(((a^b)&0xfefefefeu)>>1);
    }
    T-=.015f;boat.setup();
  }
  river();composite();

  streaks();finish();return;
 }
 renderBoat();
 if(full){
  auto sample=props.p;
  T+=.016f;boat.setup();props.clear();pen=props.c;renderBoat();
  for(int k=0;k<W*H;k++){
   u32 a=sample[k],b=props.p[k];props.p[k]=(a&b)+(((a^b)&0xfefefefeu)>>1);
  }
  T-=.016f;boat.setup();
 }
 river();silverWater();littleLife();composite();
 if(T<7.6f)insects();
 if(shot==0&&T<4.78f)reeds();finish();
}
