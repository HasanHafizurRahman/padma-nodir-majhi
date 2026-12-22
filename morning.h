#include "daylight.h"
#include "life.h"
// Phase 6A: Moonlit night aftermath (no dawn). Extinguished lantern, heavy swell,
// amber-tailed fish returns to the disappearance spot in J, then K repeats the opening
// knock framing: Knock. Knock. Pause. THIRD KNOCK -> hard cut to black.
void wreck(){
 float m=boat.scl;
 bottomHull();
 float j=0;
 for(float at:{KNOCK_END_1,KNOCK_END_2,KNOCK_END_3})j+=bell((T-at)*11.2f);
 float bob=.047f*sinf((T-AFTERMATH_T)*4.13f);
 V f=bq(1.433f,.118f,.850f+.066f*sinf(2.28f*T)-.454f*j+bob);
 f.y=level(f)+.049f+.038f*j;
 P p=pv(f),base=pv(bq(1.43,-.022,.269));
 curve(base,base+P{.056f,.037f}*m,p+P{-.13f,.12f}*m,p,rgb(0x7a7870),.0135f*m);
 stroke(base,p,rgb(0x282d38),.008f*m,.75f);
 oval(p+P{.013f,.018f}*m,m*.114f,m*.169f,.47f+bob,rgb(0x101828),.58f);
 oval(p,.104f*m,.147f*m,.47f+bob,rgb(0x2b1e1d));
 oval(p+P{0,-.019f}*m,.092f*m,.129f*m,.47f+bob,rgb(0xb87f39));
 stroke(p+P{-.087f,-.039f}*m,p+P{.085f,.026f}*m,rgb(0x13597a),m*.065f);
 oval(p+P{.01f,-.088f}*m,m*.038f,m*.022f,.48f,rgb(0xd4e2f0));
 // The loose paddle rests downstream on heavy dark swells.
 float r=T-AFTERMATH_T;
 V v=boat.root+V{-2.79f-.075f*r,.0f,-1.79f-.042f*r};
 float angle=.74f+.046f*r+.069f*sinf(T*.87f);
 V d={cosf(angle),0,-sinf(angle)};
 V aa=v-d*.98f,bb=v+d*1.13f;aa.y=level(aa)+.025f;bb.y=level(bb)+.021f;
 P a=pv(aa),b=pv(bb),n=(b-a).normal()*m;
 stroke(a+P{0,.041f}*m,b+P{0,.041f}*m,rgb(0x0c1424),m*.086f,.42f);
 spar(a,b,m*.028f,m*.02f,rgb(0x262933),rgb(0x88a2bd));
 P grip=mix(a,b,.66f);
 moveP(grip);bend(grip+n*.081f,b+n*.116f,b+n*.093f);lineP(b-n*.093f);bend(b-n*.113f,grip-n*.071f,grip);fillP(rgb(0x232630));
 stroke(grip,b,rgb(0x7d99b8),.011f*m);
 for(int i=0;i<8;i++){
  float s=i*1.331f+T*2.272f;
  oval(mix(grip,b,.1f+i*.12f)+P{.03f*cosf(s),.035f*sinf(s)}*m,m*.06f,m*.009f,0,rgb(0xb4cee6),.28+.20*sinf(s));
 }
 props.flush();
}
void morning(){
 // Hard cut to black at CUT_BLACK_T (43.50 s); river audio continues beneath darkness.
 if(T>=CUT_BLACK_T){
  fill(film.p.begin(),film.p.end(),0xff000000u);
  return;
 }
 sunrise();wreck();dayRiver();silverWater();
 seaLife();
 // In J (shot 9), the amber-tailed fish returns to the exact disappearance spot below the rope.
 if(shot==9){
  littleLife();
 }
 // In K (shot 10), recreate the opening knock composition: Knock. Knock. ... pause ... Knock.
 if(shot==10){
  pen=film.c;cairo_surface_mark_dirty(film.surf);
  V v=bq(1.422f,.061f,.748f);v.y=level(v);
  rings(v,T-KNOCK_END_1,.81f,53684);
  rings(v,T-KNOCK_END_2,.90f,534);
  rings(v,T-KNOCK_END_3,.98f,9411);
  film.flush();
 }
 float m=boat.scl;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  u32 a=props.at(x,y);if(!(a>>24))continue;
  auto& b=film.at(x,y);b=pack(over(rgb(b),a,1.f));
 }
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 Rnd r{51121};
 for(int k=0;k<162;k++){
  float x=r(-1.98,1.98),a=T*r(.7f,3.04f)+r(0,7);
  V v=bq(x,.142f,widthAt(x)*1.041f+.029f+.046f*sinf(a));v.y=level(v)+.012f;
  oval(pv(v),m*r(.013,.069),m*r(.003,.012),r(-.14,.14),V{168,198,226},.36f*sq(sinf(a)));
 }
 if(shot==9)wings();
 film.flush();
 Rnd noise{u32(frame+14352)};
 float levelUp=shot==8?.80f+.20f*S(AFTERMATH_T,70.8f,T):1.f;
 for(int j=0;j<H;j++){
  float v=sq(2.f*j/H-1);
  for(int i=0;i<W;i++){
   float u=sq(2.f*i/W-1);
   auto &a=film.at(i,j);
   V c=rgb(a);
   float grain=(noise()+noise()-1)*2.65f;
   c=c*V{.96f,.995f,1.065f}*(1-.14f*u-.12f*v);
   c+=V{1,2,8}*(1-S(13,147,c.y));
   c+=V{grain,grain,grain};
   a=pack(c*levelUp);
  }
 }
}
