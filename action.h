// Vary the span of the net as the lead and guide hands exchange the load.
// The point where the fish is caught stays in a pocket between the two ropes.
void workingNet(V left,V right,float drive,float loading,bool fallen=false){
 float m=boat.scl;
 V drape=bq(1.30f,.014f,-.99f);drape.y=level(drape);
 auto mesh=[&](float s,float u){
   V anchor=mix(left,right,s);
   V q=bq(1.01f+.884f*s+.089f*sinf(T*2.94f+5*s),0,-.852f-.274f*s-.21f*drive);
   q.y=level(q)-.041f;
   V r=mix(anchor,q,u);
   float bow=sinf(pi*u);
   r+=V{.024f*sinf(s*11+T*4),-.15f-.17f*(1-drive),-.134f+.047f*sinf(5*s+3*T)}*bow;
   if(!fallen){
     float d=sq(s-.485f)+sq(u-.216f);
     r+=V{-.013f,-.078f,-.081f}*(loading*bell(12*d));
   }
   r.y=max(r.y,level(r)-.036f+.006f*cosf(s*42+T*6));
   return r;
 };
 float levelDiff=left.y-drape.y;
 for(int i=0;i<=13;i++){
  for(int j=0;j<12;j++){
    float s=i/13.f,u=j/12.f,du=1/12.f;
    V p=mesh(s,u),a=mesh(s,u+du);
    V light=mix(V{168,185,181},V{229,173,87},.28f+.24f*drive+.14f*cosf(T*2+s*5));
    float visible=.58f*S(-.033f,.047f,p.y-level(p))*S(.016f,.18f,levelDiff);
    if(i<13){
      V mid=mesh(s+1/26.f,u+du*.5f),b=mesh(s+1/13.f,u),c=mesh(s+1/13.f,u+du);
      stroke(pv(p),pv(mid),light,m*.0065f,visible);
      stroke(pv(mid),pv(c),light,m*.006f,visible*.78f);
      stroke(pv(b),pv(mid),light,m*.0067f,visible);
      stroke(pv(mid),pv(a),light,m*.0067f,visible);
      if(j==0)stroke(pv(p),pv(b),V{198,148,87},.012f*m,.82f);
    }
    if(!i||i==13){
     stroke(pv(p),pv(a),soot,.018f*m);
     stroke(pv(p),pv(a),light,.0104f*m,.72f);
     if(j%3==2){
      oval(pv(p),.021f*m,.015f*m,.6f,rgb(0x554128));
      oval(pv(p)+P{-.008f,-.006f}*m,.009f*m,.004f*m,.6f,rgb(0xf4ce95));
     }
    }
  }
 }
 curve(pv(left),pv(left+V{-.061,-.27,0}),Q(.71f,.642,-.626),rim(.268,.04f),V{212,166,97},m*.0093f,.72f);
 Rnd R{89721};
 for(int j=0;j<76;j++){
   float s=R(),u=R(.10f,.78f),d=fmodf(T+R(),.431f),offset=R(-.083,.036);
   V v=mesh(s,u)+V{offset*d,-4.905f*d*d,-.147f*d};
   float a=S(-.018f,.113f,v.y-level(v))*(.28f+.56f*drive+.24f*loading);
   // Sparkling water droplets catch warm lantern highlights as the net lifts.
   float nearLamp=bell((s-.26f)*1.9f);
   V dropCol=mix(silver,V{255,224,148},.28f+.56f*nearLamp);
   stroke(pv(v),pv(v+V{0,.16f*d+.010f,0}),dropCol,.0092f*m,a);
   if(j%3==0&&nearLamp>.35f)oval(pv(v),.011f*m,.011f*m,0,V{255,244,196},a*.75f);
   if(j%4==2){
     V x=mesh(s,.97f);x.y=level(x);
     float age=fmodf(d,.235f);
     P p=pv(x);oval(p,m*age*.39f,m*age*.39f*cam.sd,0,V{133,175,188},(.28f+.16f*drive)*S(.213f,.032f,age));
   }
 }
}
void catchActions(){
 auto& a=haul;float t=T,m=boat.scl;
 impact=pv(a.entry);
 auto animal=[&](V v,V f,float l,float phase,float twist,float bank,float air,float amber){
   RiverFish one;one.setup(v,f,Y,l,phase,twist,bank,air,amber);
   one.paint();
 };
 if(t>=15.548f&&t<17.094f){
   float take=S(15.69f,16.24f,t),turn=S(16.095f,16.63f,t),pitch=S(16.736f,17.05f,t);
   V dir={.26f-.92f*turn,.79f-.72f*turn-.79f*pitch,-.06f-.21f*turn};
   float pulse=.39f+.77f*bell((t-16.028f)*5.3f)+.52f*bell((t-16.58f)*10.5f)+.35f*pitch;
   V v=a.fish0;
   v.y-=.163f*S(15.905f,15.611f,t);
   float phi=38.5f*(t-15.81f)+.83f*sinf(t*12.7f);
   dir.y+=.11f*sin(phi);dir.x+=.066f*sin(phi-.53f);
   if(t<15.94f){clay.immerse=true;}
   animal(v,dir,.449f,phi,pulse,.17f+.31f*cosf(phi)*pulse-.53f*turn+.39f*pitch,take,0);
   clay.immerse=false;
 }
 if(t>16.595f&&t<splashT+.048f){
   V fwd{.62f,.52f,0};
   float g=S(17.42,18.03,t),dt=t-leave;
   float q=S(leave-.17f,leave+.04f,t),about=26.52f*t+1.4f*sinf(8.3f*t);
   fwd=mix(fwd,V{.92f,.03f+.06f*sinf(about),-.26f},g);
   V flying=(a.entry-a.toss)/(splashT-leave)+Y*((splashT-leave-2*dt)*4.905f);
   fwd=mix(fwd.unit(),flying.unit(),q);
   float gain=.44f+.65f*bell((t-17.59f)*5.52f)+.33f*bell((t-18.35f)*11)+.38f*bell((t-19.11f)*8.65f);
   float air=S(16.59f,17.45f,t)*S(19.429f,19.34f,t);
   V v=a.fish1;
   v.y-=.48f*S(17.51f,16.64f,t);
   float twist=.24f*sinf(about)*gain+.17f+.59f*q-.49f*S(19.04f,19.29f,t);
   if(t<17.286f||t>19.23f)clay.immerse=true;
   animal(v,fwd,.399f,about,gain,twist,air,1);
   clay.immerse=false;
 }
}
void releaseFoam(){
 float m=boat.scl,dt=T-splashT;
 if(T>15.67f&&T<19.62f){
   Rnd r{4943};
   for(int i=0;i<139;i++){
    float at=i<73?r(15.84f,16.45f):r(18.753f,19.06f);
    float u=r(-.81f,.69f),v=r(.035,1.15),w=r(-.62,.13),d=T-at,s=r(.005,.014);
    if(d<=0||d>.43f)continue;
    V p=i<73?bq(1.04f-.59f*(at-15.84f),.4f+.63f*S(15.84,16.18,at),-.68f):haul.toss+V{(at-leave)*2.31f,(at-leave)*1.41f,(leave-at)*1.84f};
    if(i>=73){u+=1.36f;w-=.85f;}
    p+=V{d*u,(v-4.905f*d)*d,w*d};
    if(p.y<level(p))continue;
    stroke(pv(p),pv(p+V{u,v-9.81f*d,w}*.009f),V{220,236,235},s*m,S(.43f,.16f,d)*.77f);
   }
 }
 if(dt<-.028f||dt>.9f)return;
 Rnd r{3654};
 for(int j=0;j<171;j++){
   float a=r(0,tau),vel=r(.09f,1.41f),h=r(.17,2.18f),d=dt-r(-.022f,.079f),th=r(.004,.019);
   float x=vel*cosf(a)+.24f,z=vel*sinf(a)-.28f;
   V p=haul.entry+V{x*d,d*(h-4.905f*d),z*d};
   if(d>0&&d<.48f&&p.y>=level(p))stroke(pv(p),pv(p+V{x,h-9.81f*d,z}*.016f),V{190,216,237},th*m,.73f);
   if(d>0&&j%3==1)oval(pv(haul.entry+V{x*.21f*sqrtf(d),.005f,z*.21f*sqrtf(d)}),.027f*m,.0071f*m,a,silver,.63f*S(.713f,.061f,d));
 }
}
