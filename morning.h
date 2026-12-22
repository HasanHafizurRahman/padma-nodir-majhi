#include "daylight.h"
#include "life.h"
void wreck(){
 float m=boat.scl;
 bottomHull();
 float j=0;for(float at:{84.f+23.f/24,85.f+8.f/24})j+=bell((T-at)*11.2f);
 float bob=.047f*sinf((T-67)*4.13f);
 V f=bq(1.433f,.118f,.850f+.066f*sinf(2.28f*T)-.454f*j+bob);
 f.y=level(f)+.049f+.038f*j;
 P p=pv(f),base=pv(bq(1.43,-.022,.269));
 curve(base,base+P{.056f,.037f}*m,p+P{-.13f,.12f}*m,p,rgb(0xb69059),.0135f*m);
 stroke(base,p,rgb(0x483333),.008f*m,.7);
 oval(p+P{.013f,.018f}*m,m*.114f,m*.169f,.47f+bob,rgb(0x36233a),.53f);
 oval(p,.104f*m,.147f*m,.47f+bob,rgb(0x432632));
 oval(p+P{0,-.019f}*m,.092f*m,.129f*m,.47f+bob,rgb(0xeaae52));
 stroke(p+P{-.087f,-.039f}*m,p+P{.085f,.026f}*m,rgb(0x155f77),m*.065f);
 oval(p+P{.01f,-.088f}*m,m*.038f,m*.022f,.48f,rgb(0xffdfa1));
 // The paddle rests on a separate swell several metres downstream.
 float r=T-66.5f;
 V v=boat.root+V{-2.79f-.075f*r,.0f,-1.79f-.042f*r};
 float angle=.74f+.046f*r+.069f*sinf(T*.87f);
 V d={cosf(angle),0,-sinf(angle)};
 V aa=v-d*.98f,bb=v+d*1.13f;aa.y=level(aa)+.025f;bb.y=level(bb)+.021f;
 P a=pv(aa),b=pv(bb),n=(b-a).normal()*m;
 stroke(a+P{0,.041f}*m,b+P{0,.041f}*m,rgb(0x1a2233),m*.086f,.38f);
 spar(a,b,m*.028f,m*.02f,rgb(0x643a27),rgb(0xe9ac68));
 P grip=mix(a,b,.66f);
 moveP(grip);bend(grip+n*.081f,b+n*.116f,b+n*.093f);lineP(b-n*.093f);bend(b-n*.113f,grip-n*.071f,grip);fillP(rgb(0x62372c));
 stroke(grip,b,rgb(0xfda95b),.011f*m);
 for(int i=0;i<8;i++){
  float s=i*1.331f+T*2.272f;
  oval(mix(grip,b,.1f+i*.12f)+P{.03f*cosf(s),.035f*sinf(s)}*m,m*.06f,m*.009f,0,rgb(0xfecb82),.32+.23*sinf(s));
 }
 props.flush();
}
void morning(){
 sunrise();wreck();dayRiver();silverWater();
 seaLife();
 if(shot==10){
  pen=film.c;cairo_surface_mark_dirty(film.surf);
  rings(skipAt(flightIn),T-flightIn,.68f,1686);
  rings(skipAt(flightOut),T-flightOut,.92f,23874);
  film.flush();
  littleLife();
 }
 if(shot>=9){
    pen=film.c;cairo_surface_mark_dirty(film.surf);
    V v=bq(1.422f,.061f,.748f);v.y=level(v);
    rings(v,T-84.95833f,.81f,53684);rings(v,T-85.33333f,.92f,534);
    film.flush();
 }
 // Let a few glints overlap the far side of the overturned hull.
 float m=boat.scl;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  u32 a=props.at(x,y);if(!(a>>24))continue;
  float q=(x-boat.center.x)/m,r=(y-boat.center.y)/m-q*boat.tilt;
  float fleck=.023f*sinf(q*27+T*3.2f)+.018f*n2(q*12,T*3);
  float side=.023f+cam.sd*.46f*sat(1-sq(q*.438f));
  float wet=0;
  auto& b=film.at(x,y);b=pack(over(rgb(b),a,1-.88f*wet));
 }
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 Rnd r{51121};
 for(int k=0;k<162;k++){
  float x=r(-1.98,1.98),a=T*r(.7f,3.04f)+r(0,7);
  V v=bq(x,.142f,widthAt(x)*1.041f+.029f+.046f*sinf(a));v.y=level(v)+.012f;
  oval(pv(v),m*r(.013,.069),m*r(.003,.012),r(-.14,.14),V{255,223,162},.43f*sq(sinf(a)));
 }
 wings();
 film.flush();
 Rnd noise{u32(frame+14352)};
 float fade=1-S(89,89.95833f,T);
 float levelUp=shot==8?.77f+.26f*S(68.33f,70.45f,T):1.f;
 for(int j=0;j<H;j++){
  float v=sq(2.f*j/H-1);
  for(int i=0;i<W;i++){
   float u=sq(2.f*i/W-1);
   auto &a=film.at(i,j);
   V c=rgb(a);
   float grain=(noise()+noise()-1)*2.89f;
   c=c*V{1.044f,1.015f,.995f}*(1-.123f*u-.102f*v);
   c+=V{4,1,7}*(1-S(13,147,c.y));
   c+=V{grain,grain,grain};
   a=pack(c*(levelUp*fade));
  }
 }
}
