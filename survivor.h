// The camera is over his back. The right arm is swept back by the water
// under the far shoulder. The left arm recovers, extends and slips under.
float strokeOut(float t){return S(61.08,62.29,t)*S(63.69,62.34,t);}
float handOut(float t){return S(61.615,62.28,t)*S(63.331,62.50,t);}
V freeFloat(){
 float r=strokeOut(T);
 float kick=S(62.30,62.77,T)*S(63.79,63.0,T);
 float rise=.098f*sinf(7.27f*T);
 return surface(1.71f-.206f*r+.21f*kick,-.65f-.239f*r+.19f*kick+rise,.087f+.057f*kick);
}
Form survivor(){
 Form a;float t=T;
 a.underwater=true;
 float emerge=S(61.02f,61.512f,t)*S(63.427f,62.902f,t),grip=handOut(t),r=strokeOut(t);
 float breath=bell((t-61.494f)*6.296f);
 float beat=S(61.18f,61.721f,t);
 float slip=S(62.37f,62.942f,t);
 float bob=.011f*sinf(8.73f*t)+.029f*sin(5.894f*t)+.069f*breath;
 float sink=(1-emerge)*.525f;
 float kick=bell((t-62.262f)*4.243f);
 V water=surface(.59f+.439f*r+.053f*breath+.101f*kick,-2.991f+1.156f*r+.213f*kick);
 V aim=V{.24f+.235f*grip,.074f+.148f*breath+.098f*slip,.857f}.unit();
 V spine=(aim+Y*(.499f-.228f*grip+.39f*slip)).unit();
 a.top=water+V{-.044f,.023f+.066f*r+.036f*breath+bob-sink,-.033f};
 a.hip=a.top-spine*.526f;
 a.front=aim-Y*1.35f+V{-.26f*grip,0,.081f};
 a.headDir=aim+Y*(.008f+.28f*breath-.175f*grip);
 a.headUp=Y;a.core();
 // Use the arm on camera right when projected. The fingertips just miss.
 int near=0,other=1;
 for(int j:{0,1}){
    float sign=j?1:-1;
    a.foot[j]=a.hip-spine*.58f+V{sign*.22f,-.221f+.182f*sin(7*t+pi*j),-.082f};
    a.bendKnee[j]=V{sign*.194f,-.81f,.14f};
 }
 V start=a.shoulder[near]+V{-.18f,.02f,.241f};
 V floatBand=freeFloat();
 V goal=floatBand-aim*.214f+V{-.005f,.024f,-.013f};
 float curve=sin(grip*pi);
 V out=start+V{-.28f*beat,.051f+.143f*beat,-.344f*beat};
 a.hand[near]=mix(out,goal,grip)+V{-.238f,.213f,.046f}*curve;
 a.hand[near].y-=.17f*slip+.34f*(1-emerge);
 a.bendArm[near]=mix(V{-.18f,.175f,-1.f},V{-.86f,.39f,-.052f},S(61.718f,62.124f,t));
 a.fingers[near]=(floatBand-a.hand[near]).unit();
 a.closure[near]=.54f-.47f*grip+.26f*bell((t-62.574f)*9.86f);
 float pull=S(61.29f,62.096f,t)*S(63.18f,62.245f,t);
 a.hand[other]=a.shoulder[other]+V{.354f+.155f*sinf(pi*pull),-.024f-.061f*pull+.073f*sinf(9*t),.236f-.558f*pull};
 a.bendArm[other]=V{.75f,.162f,-.36f};
 a.closure[other]=.22f;
 a.bones();return a;
}
V swimPosition(){return survivor().skull;}
V stretch(){return survivor().hand[0];}
void swim(){
 if(T<61.025f||T>=63.61f)return;
 Form f=survivor();float m=boat.scl;
 float gain=S(61.018,61.298,T)*S(63.617,63.073,T);
 // Distorted shadows, visible only in the first handbreadth under the surface.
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
   float a=r(0,tau),f=r(),dt=fmodf(f+T*1.51f,1.f);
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
