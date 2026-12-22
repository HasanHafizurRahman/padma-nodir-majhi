// All articulation is world-space, with hand targets specified by the activity.
// The grip is centred just past the wrist. Exact thigh, shin and arm lengths
// are conserved on extension, even after the foot leaves the moving thwart.
struct Form {
 V hip,top,front,headDir,headUp;
 V hand[2],foot[2],elbow[2],knee[2],shoulder[2],leg[2],fingers[2],bendArm[2],bendKnee[2];
 V up,side,face,nape,skull;
 float closure[2]{.73f,.73f},armWidth=.186f;
 bool underwater=false;
 static V bound(V a,V b,float l){
   V v=b-a;return a+v*(min(l,v.len())/max(v.len(),.00001f));
 }
 static V solve(V a,V b,V hint,float x,float y){
   V v=b-a;float r=max(.0001f,v.len());
   float f=(r*r+x*x-y*y)/(.0001f+2*r);
   return a+v*(f/r)+normalTo(v,hint)*sqrtf(max(.00001f,x*x-f*f));
 }
 void core(){
   up=(top-hip).unit();side=cross(front,up).unit();face=cross(up,side).unit();
   nape=top+up*.066f+face*.033f;
   headDir=headDir.unit();headUp=normalTo(headDir,headUp);
   skull=nape+headUp*.092f+headDir*.017f+up*.053f;
   for(int i=0;i<2;i++){
     float s=2*i-1;
     shoulder[i]=top+side*(s*armWidth)+face*.016f;
     leg[i]=hip+side*(s*.085f);
     bendArm[i]=side*(s*.84f)-up*.61f-face*.39f;
     bendKnee[i]=face+up*.44f+side*(s*.42f);
   }
 }
 void bones(){
   for(int i=0;i<2;i++){
     hand[i]=bound(shoulder[i],hand[i],.696f);
     V diff=hand[i]-shoulder[i];
     if(diff.len()<.132f)hand[i]=shoulder[i]+diff.unit()*.132f;
     elbow[i]=solve(shoulder[i],hand[i],bendArm[i],.314f,.386f);
     foot[i]=bound(leg[i],foot[i],.847f);
     knee[i]=solve(leg[i],foot[i],bendKnee[i],.429f,.424f);
     if(fingers[i].len()<.1f)fingers[i]=(hand[i]-elbow[i]).unit();
   }
 }
};
struct Key{float t;V p;};
// Nonuniform spline in metres. Handles are one-sided at the boundaries.
V pathAt(float t,initializer_list<Key> keys){
 auto a=keys.begin(),e=keys.end()-1;
 if(t<=a->t)return a->p;
 if(t>=e->t)return e->p;
 auto i=a;while(t>(i+1)->t)i++;
 auto j=i+1,h=i==a?i:i-1,k=j==e?e:j+1;
 float d=j->t-i->t,u=(t-i->t)/d;
 V v1=(j->p-h->p)*(d/(j->t-h->t)),v2=(k->p-i->p)*(d/(k->t-i->t));
 return mix(i->p,j->p,u*u*(3-2*u))+v1*(u*sq(1-u))-v2*(u*u*(1-u));
}
constexpr float leave=18.8625f;
struct Haul {
 Form body;
 V lead,guide,meshLeft,meshRight,fish0,fish1,toss,entry;
 float closing,drag,load;
 void pose(){
  float t=T;body=Form{};Form &a=body;
  float h1=pull(t),h2=pull(t-.339f),h3=pull(t+.101f),b=lean(t);
  float work=S(9.5f,11.91f,t)*(1-S(15.62f,16.44f,t));
  float roll=S(15.36,16.45,t)*S(17.36,16.89,t);
  float free=S(17.02,17.53,t)*S(18.08,17.57,t);
  float swing=bell((t-18.98f)*4.27f),look=S(20.10f,21.8f,t);
  float dip=S(15.1f,15.53f,t)*S(15.91f,15.54f,t)+free;
  float tuck=bell((t-18.544f)*7);
  float bend=.245f+.59f*b+work*(.616f-.87f*h1)+.23f*dip-.23f*roll+.48f*swing+.23f*S(19.05f,19.84f,t)*S(21.22f,19.96f,t)-.126f*tuck-.26f*look+.032f*sinf(2.7f*t);
  float yaw=-.61f-.32f*work-.15f*b-.94f*roll-.35f*dip+.41f*swing+.17f*tuck-1.16f*look;
  V dir=V{cosf(yaw),0,sinf(yaw)};
  float sidelift=(.076f+.14f*b+.085f*work+.04f*dip);
  V pelvis={.57f+.089f*b+.057f*dip+.056f*swing-.127f*h3*work-.132f*roll,
            .414f+.065f*b+.081f*h3*work+.078f*dip+.047f*roll+.019f*swing,
            -.055f-sidelift*.59f};
  a.hip=onBoat(pelvis);
  V axis=V{sinf(bend)*cosf(yaw*.73f),cosf(bend),sinf(bend)*sinf(yaw*.73f)-sidelift*.62f};
  a.top=a.hip+relative(axis).unit()*.515f;
  a.front=relative(dir);
  float eyeYaw=yaw-.08f-.36f*free+.14f*b+.25f*S(18.78,19.19,t)-.78f*look;
  float hesitate=bell((t-18.18f)*3.1f);
  float gaze=.36f+.43f*b+work*(.48f-.46f*h1)+.52f*free+.33f*roll-.39f*tuck-.28f*look+.24f*hesitate+.045f*sinf(t*3.14f);
  a.headDir=relative({cosf(eyeYaw)*cosf(gaze),-sinf(gaze),sinf(eyeYaw)*cosf(gaze)});
  a.headUp=relative(Y);
  a.core();
  for(int j:{0,1}){
   float s=2*j-1;
   a.foot[j]=bq(.859f+s*.097f,.228f,-.03f+s*.19f);
   a.bendKnee[j]=relative({.95f,.56f,.38f*s-.32f});
  }
  V g{1.04f,.543f+.019f*sinf(t*2.1),-.442f},l{1.0f,.562f+.027f*cosf(t*2.74),-.131f};
  g=mix(g,V{1.367f,.423f,-.445f},S(1.13,1.86,t)*S(3.35,2.53,t));
  l=mix(l,V{1.092f,.38f,-.356f},b);
  float line=S(10.05f,11.14f,t);
  g=mix(g,V{1.012f-.286f*h1,.421f+.563f*h1,-.66f-.062f*h1},line);
  l=mix(l,V{1.158f-.276f*h2,.504f+.39f*h2,-.479f-.043f*h2},line);
  float finalLift=S(15.43f,15.889f,t);
  V high=pathAt(t,{
   {15.40f,{1.086,.436,-.61}},{15.785f,{1.038,.56,-.709}},{16.08f,{.849,.915,-.718}},
   {16.27f,{.71,1.032,-.623}},{16.44f,{.517,.964,-.511}},{16.60f,{.345,.772,-.437}},
   {16.718f,{.245,.805,-.377}},{16.805f,{.108,.855,-.301}},{16.956f,{.131,.718,-.274}},
   {17.166f,{.575,.613,-.562}},{17.472f,{.959,.49,-.715}},{17.703f,{.96,.58,-.66}},
   // Explicit hesitation pause right above the basket rim as he chooses to spare the amber-tailed fish.
   {17.96f,{.46,.82,-.40}},{18.22f,{.38,.80,-.37}},{18.42f,{.41,.78,-.41}},
   {18.606f,{.76,.755,-.63}},{18.752f,{.976,.736,-.765}},{leave,{1.259,.919,-.878}},
   {18.96f,{1.433,1.011,-.934}},{19.154f,{1.34,.901,-.812}},{19.54f,{1.065,.576,-.571}},
   {20.064f,{1.073,.45,-.479}},{21.42f,{.958,.42,-.451}}});
  V low=pathAt(t,{
   {15.41f,{1.133,.479,-.464}},{15.86f,{1.147,.619,-.523}},{16.14f,{1.019,.875,-.579}},
   {16.4f,{.965,.828,-.568}},{16.97f,{.99,.716,-.594}},{17.44f,{1.09,.653,-.606}},
   {17.865f,{1.135,.755,-.583}},{18.247f,{1.09,.889,-.565}},{18.601f,{1.059,.598,-.44}},
   {19.14f,{1.177,.428,-.379}},{20.f,{1.123,.45,-.431}},{21.35f,{1.088,.532,-.358}}});
  a.hand[0]=onBoat(mix(g,high,finalLift));
  a.hand[1]=onBoat(mix(l,low,finalLift));
  a.bendArm[0]=relative({-.56f,-.48f,-1.04f});
  a.bendArm[1]=relative({.64f,-.65f,.77f});
  // Before the final haul, keep the guide fist towards the bow and clear
  // of the cheek. Lead the inward wrist turn with a dropped elbow.
  float ahead=S(14.84f,15.256f,t)*S(15.99f,15.56f,t);
  a.hand[1]=mix(a.hand[1],bq(1.263f,.564f,-.488f),ahead);
  a.bendArm[1]=mix(a.bendArm[1],V{-.069f,-.62f,1.032f},S(14.905f,15.18f,t)*S(16.04f,15.66f,t));
  a.bendArm[0]=mix(a.bendArm[0],V{-1.14f,.111f,-.18f},S(16.194f,16.537f,t)*S(17.122f,16.925f,t));
  float carry=S(16.02f,16.25f,t)*S(17.14f,16.72f,t);
  float palm=S(17.46f,18.12f,t)*S(19.55f,19.132f,t);
  a.closure[0]=.74f-.53f*S(16.62f,16.75f,t)*S(17.31f,16.89f,t)-.23f*palm-.46f*S(18.77,18.9,t)*S(19.7,19.1,t);
  a.closure[1]=.62f-.35f*palm;
  a.fingers[0]=relative(mix(mix(V{.734,-.31,-.41},V{-.72f,.27f,.33f},carry),V{.776,.283f,-.47},palm)).unit();
  a.bones();
  guide=a.hand[1];lead=a.hand[0];
  float gather=S(16.018f,16.32f,t);drag=h1;
  float slack=S(17.736f,18.36f,t);
  V anchor=bq(.944f,.373f,-.516f);
  meshLeft=mix(mix(lead,guide,gather),anchor,slack);
  meshRight=mix(guide,bq(1.16f,.432f,-.453f),slack);
  V inNet=mix(lead,guide,.37f)+V{.023f,-.129f,-.046f};
  float caught=S(15.65,16.08,t);
  fish0=mix(bq(1.229,.019,-.836),inNet,caught);
  fish0=mix(fish0,lead+relative({-.021f,-.057f,-.022f}),S(16.035,16.208,t));
  // Handoff to a very short toss into the creel. Leave the hand along its tangent.
  const float start=16.714f;
  float d=clamp((t-start)/(17.0f-start),0.f,1.35f);
  if(t>start){
    V A={.232f,.771f,-.412f},B={.006f,.473f,-.259f};
    fish0=onBoat(mix(A,B,d)+Y*(4.905f*sq(17.0f-start)*d*(1-d)));
  }
  V small=mix(guide,bq(1.128f,.05,-.837f),.36f);
  fish1=mix(small,lead+relative({.053,.054,-.048}),S(17.455,17.696,t));
  toss=bq(1.312f,.973f,-.926f);
  entry=bq(2.244f,0,-2.155f);entry.y=level(entry);
  float dt=splashT-leave,u=clamp((t-leave)/dt,0.f,1.062f);
  if(t>=leave)fish1=mix(toss,entry,u)+Y*(4.905f*dt*dt*u*(1-u));
  closing=S(15.73f,16.22f,t);load=finalLift;
 }
} haul;
