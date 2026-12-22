// Phase 6C+: Desperate wet-rope grip -> massive rogue wave (62.22-62.88 s) shoves the overturned
// boat violently away, rips the line from his fingers, and pushes him underwater at T=63.0 s.
// Followed by 4.00 full seconds of empty churning water in the exact same overhead shot.
float strokeOut(float t){return S(61.06f,61.58f,t)*S(63.00f,62.38f,t);}
float handOut(float t){return S(61.22f,61.56f,t)*S(62.98f,62.42f,t);}
float ropeTension(float t){return S(61.48f,61.64f,t)*S(62.46f,62.26f,t);}
float gripRelease(float t){return S(62.24f,62.58f,t);}
V freeFloat(){
 float r=strokeOut(T);
 float waveKick=bell((T-62.46f)*3.2f);
 float bob=.085f*sinf(5.9f*T);
 return surface(1.66f-.16f*r+.28f*waveKick+.52f*S(62.22f,62.88f,T)*(T<AFTERMATH_T),
                -.88f-.14f*r+.38f*waveKick+.90f*S(62.22f,62.88f,T)*(T<AFTERMATH_T)+bob,
                .087f+.09f*waveKick);
}
V ropeAnchor(){
 V p=bq(1.56f,-.02f,.27f);
 p.y=max(p.y,level(p)+.018f);
 return p;
}
V ropePoint(float s,float t){
 V a=ropeAnchor(),b=freeFloat();
 float ten=ropeTension(t);
 float sag=sinf(pi*s)*(1.f-.92f*ten);
 float tremor=sinf(t*39.f)*.010f*ten*sinf(pi*s);
 V p=mix(a,b,s);
 p.y+=-.045f*sag+tremor;
 p.z+=-.11f*sag;
 return p;
}
V ropeGrab(float t){return ropePoint(.58f,t);}
V disappearOffset(){return {1.02f,0.f,-1.18f};}
Form survivor(){
 Form a;float t=T;
 a.underwater=true;
 float emerge=S(61.02f,61.42f,t)*S(63.02f,62.56f,t);
 float reach=handOut(t);
 float hold=S(61.50f,61.66f,t)*(1.f-S(62.26f,62.56f,t));
 float slip=gripRelease(t);
 // Massive rogue wave drives his body backward & downward away from the retreating boat.
 float shove=S(62.22f,62.88f,t);
 float slamCrest=bell((t-62.46f)*3.6f);
 float breath=bell((t-61.84f)*4.8f);
 float bob=.011f*sinf(8.2f*t)+.026f*sinf(5.3f*t)+.072f*breath;
 float sink=(1.f-emerge)*.56f+.68f*S(62.46f,63.02f,t);
 // Freeze his anchor reference to the pre-wave position so the boat visibly flees away from him!
 V grabPt=ropeGrab(min(t,62.22f));
 V swimWater=surface(.86f+.20f*reach+.04f*breath-0.46f*shove,-1.96f+.66f*reach-1.15f*shove);
 V holdTop=grabPt+V{-.24f-.52f*shove,-.03f+.05f*breath-.22f*slamCrest,-.31f-1.08f*shove};
 V aim=(ropeGrab(t)-holdTop).unit();
 aim.y=.08f+.22f*breath-.26f*slip;aim=aim.unit();
 V spine=(aim+Y*(.42f-.18f*hold+.58f*slip)).unit();
 a.top=mix(swimWater+V{0,.04f+bob,0},holdTop+V{0,bob,0},hold);
 a.top.y-=sink;
 a.hip=a.top-spine*.526f;
 a.front=aim-Y*1.28f;
 a.headDir=aim+Y*(.05f+.30f*breath-.28f*slip);
 a.headUp=Y;a.core();
 int near=0,other=1;
 for(int j:{0,1}){
    float sign=j?1:-1;
    a.foot[j]=a.hip-spine*.58f+V{sign*.21f,-.22f+.19f*sinf(7.4f*t+pi*j),-.09f};
    a.bendKnee[j]=V{sign*.19f,-.81f,.15f};
 }
 V swimStart=a.shoulder[near]+V{-.14f,.04f,.24f};
 // While holding (<=62.22 s), lock hand cleanly to the taut rope; after the rogue wave hits,
 // his hand stays behind reaching desperately toward the retreating hull & rope!
 V ropeNow=ropeGrab(t);
 V heldGoal=mix(ropeNow,ropeNow+V{-.38f*shove,-.34f*shove,-.78f*shove},slip);
 float arc=sinf(reach*pi)*.18f;
 a.hand[near]=mix(swimStart,heldGoal,max(reach,hold))+V{-.08f,arc,0}*(1.f-hold);
 a.hand[near].y-=.36f*S(62.54f,63.02f,t)+.28f*(1.f-emerge);
 a.bendArm[near]=mix(V{-.24f,.18f,-.96f},V{-.78f,.34f,-.12f},max(reach,hold));
 a.fingers[near]=(ropeNow-a.elbow[near]).unit();
 float gripCurl=S(61.48f,61.64f,t);
 float openSlip=S(62.24f,62.58f,t);
 a.closure[near]=clamp(.42f+.52f*gripCurl-.86f*openSlip,.06f,.95f);
 float pull=S(61.18f,61.95f,t)*S(62.95f,62.25f,t);
 a.hand[other]=a.shoulder[other]+V{.34f+.12f*sinf(pi*pull),-.02f-.08f*pull+.06f*sinf(8.5f*t),.22f-.46f*pull};
 a.bendArm[other]=V{.75f,.16f,-.36f};
 a.closure[other]=.22f;
 a.bones();return a;
}
V swimPosition(){return survivor().skull;}
V stretch(){return survivor().hand[0];}
void swim(){
 if(T<61.025f||T>=63.04f)return;
 Form f=survivor();float m=boat.scl;
 float gain=S(61.018f,61.26f,T)*S(63.04f,62.72f,T);
 for(V q:{f.hip,f.top,f.shoulder[0],f.shoulder[1],f.elbow[0],f.elbow[1],f.hand[0],f.hand[1]}){
   V a=q;a.y=level(q);
   oval(pv(a),m*.152f,m*.075f,.41f,V{16,42,63},gain*.42f*S(.43f,.056f,abs(a.y-q.y)));
 }
 clay.begin(true);
 Fisher::build(f);
 clay.finish(props,gain);
 Rnd r{18379};
 for(V q:{f.skull,f.shoulder[0],f.shoulder[1],f.hand[0],f.hand[1],f.elbow[1]}){
  float at=q.y-level(q);
  for(int j=0;j<38;j++){
   float a=r(0,tau),fr=r(),dt=fmodf(fr+T*1.51f,1.f);
   float radius=(j%2?.059f:.116f)+.19f*dt;
   V p=q+V{cosf(a)*radius,0,sinf(a)*radius-.101f*dt};p.y=level(p)+.008f;
   float rate=r(.21f,.84f);
   float v=rate*gain*S(.262f,.033f,abs(at))*(1-dt);
   stroke(pv(p),pv(p+V{.041f*sinf(a),0,-.041f*cosf(a)}),V{185,216,222},r(.006f,.015f)*m,v);
  }
 }
 for(int j=0;j<40;j++){
   float age=fmodf(T+r(),.347f),vx=r(-.4,.29),vz=r(-.97,.12);
   V p=f.hand[0]+V{vx*age,-4.905f*age*age,vz*age};
   if(p.y<level(p))continue;
   stroke(pv(p),pv(p+V{vx,-9.81f*age,vz}*.014f),silver,m*.009f,gain*.76f);
 }
}
