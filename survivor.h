// Phase 6A: Desperate rope grip, wave lift slip, disappearance at T=63.0 s (31.0 s screen),
// followed by 4.00 full seconds of empty churning water in the exact same overhead shot.
float strokeOut(float t){return S(61.06f,61.58f,t)*S(63.00f,62.38f,t);}
float handOut(float t){return S(61.22f,61.56f,t)*S(62.98f,62.42f,t);}
float ropeTension(float t){return S(61.48f,61.64f,t)*S(62.78f,62.54f,t);}
float gripRelease(float t){return S(62.30f,62.82f,t);}
V freeFloat(){
 float r=strokeOut(T);
 float waveKick=bell((T-62.38f)*3.4f);
 float bob=.085f*sinf(5.9f*T);
 return surface(1.66f-.16f*r+.20f*waveKick,-.88f-.14f*r+.16f*waveKick+bob,.087f+.055f*waveKick);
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
 float tremor=sinf(t*37.f)*.008f*ten*sinf(pi*s);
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
 float emerge=S(61.02f,61.42f,t)*S(63.02f,62.58f,t);
 float reach=handOut(t);
 float hold=S(61.50f,61.66f,t)*(1.f-S(62.48f,62.82f,t));
 float slip=gripRelease(t);
 float breath=bell((t-61.84f)*4.8f);
 float wavePull=bell((t-62.38f)*3.4f);
 float bob=.011f*sinf(8.2f*t)+.026f*sinf(5.3f*t)+.072f*breath;
 float sink=(1.f-emerge)*.56f+.42f*S(62.58f,63.02f,t);
 V grabPt=ropeGrab(t);
 V swimWater=surface(.86f+.20f*reach+.04f*breath,-1.96f+.66f*reach+.14f*wavePull);
 V holdTop=grabPt+V{-.24f,-.03f+.05f*breath-.09f*wavePull,-.31f};
 V aim=(grabPt-holdTop).unit();
 aim.y=.08f+.22f*breath-.16f*slip;aim=aim.unit();
 V spine=(aim+Y*(.42f-.18f*hold+.44f*slip)).unit();
 a.top=mix(swimWater+V{0,.04f+bob,0},holdTop+V{0,bob,0},hold);
 a.top.y-=sink;
 a.hip=a.top-spine*.526f;
 a.front=aim-Y*1.28f;
 a.headDir=aim+Y*(.05f+.30f*breath-.22f*slip);
 a.headUp=Y;a.core();
 int near=0,other=1;
 for(int j:{0,1}){
    float sign=j?1:-1;
    a.foot[j]=a.hip-spine*.58f+V{sign*.21f,-.22f+.19f*sinf(7.4f*t+pi*j),-.09f};
    a.bendKnee[j]=V{sign*.19f,-.81f,.15f};
 }
 V swimStart=a.shoulder[near]+V{-.14f,.04f,.24f};
 V goal=mix(grabPt,grabPt+V{-.05f,-.26f,-.18f},slip);
 float arc=sinf(reach*pi)*.18f;
 a.hand[near]=mix(swimStart,goal,max(reach,hold))+V{-.08f,arc,0}*(1.f-hold);
 a.hand[near].y-=.26f*S(62.66f,63.02f,t)+.28f*(1.f-emerge);
 a.bendArm[near]=mix(V{-.24f,.18f,-.96f},V{-.78f,.34f,-.12f},max(reach,hold));
 a.fingers[near]=(grabPt-a.elbow[near]).unit();
 // Fingers curl tightly around the wet rope, then slowly open as the wave pulls the boat away.
 float gripCurl=S(61.48f,61.64f,t);
 float openSlip=S(62.32f,62.78f,t);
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
