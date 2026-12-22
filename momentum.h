// Wet-deck support and the loss of balance. Strike directions use metre
// coordinates relative to the translating river field, independent of hull roll.
const float hit=58.125f,lose=48.875f;
const float strokes[]={35.97,37.87,39.94,41.56,43.34,45.23,46.82};
struct Performance{
 float t,m,strokeDrive,reach,plant,slip,brace,grab,stand,releaseNet;
 V grip,blade,head;
 Form body;
 void crossing(){
  auto& a=body;
  const float t=T;
  // The low foot skids, the far foot holds, the pelvis crosses the rail.
  float lean=S(56.43f,57.1f,t),loss=S(56.98f,57.53f,t);
  float release=S(57.182f,57.641f,t);
  float lunge=S(57.52f,58.07f,t);
  
  float skid=bell((t-57.246f)*6.22f);
  float knock=bell((t-55.497f)*4.6f);
  
  V P0=pathAt(t,{
    {56.553f,{.327,.465,-.084}},{56.925f,{.347,.855,-.316}},{57.146f,{.316,1.072,-.389}},
    {57.243f,{.255,1.031,-.511}},{57.379f,{.191,.958,-.833}},{57.468f,{.215,1.002,-1.022}},
    {57.583f,{.301,1.133,-1.285}},{57.70f,{.365,1.12,-1.551}},{57.908f,{.469,.787,-1.974}},
    {58.052f,{.511,.348,-2.201}},{hit,{.542,.122,-2.305}},
    {58.222f,{.562,-.208,-2.414}},{58.48f,{.594,-.692,-2.644}},{58.75f,{.584,-.908,-2.906}}});
  P0.x+=axis(t);
  V deckHip=bq(.349f-.09f*knock+.066f*lean,.788f-.264f*knock-.124f*abs(boat.roll)-.141f*lean,-.065f-.166f*lean-.112f*knock);
  V adjust=V{.19f+.14f*knock+.09f*lean-.46f*boat.pitch,.571f-.153f*knock,-.124f-.31f*knock-.114f*lean+.174f*boat.roll};
  a.hip=mix(deckHip,P0,S(56.824f,57.162f,t));
  // Once the waist clears the gunwale, the shoulder rolls into the wave.
  V pitchAxis=pathAt(t,{
    {56.79f,{.241,.67,-.24}},{57.074f,{.175,.962,-.21}},{57.325f,{.192,.819,-.667}},
    {57.534f,{.549,.608,-.623}},{57.799f,{.803,.215,-.512}},{58.012f,{.79,-.161,-.509}},
    {58.181f,{.754,-.31,-.617}},{58.48f,{.607,-.24,-.646}}});
  V spine=mix(adjust.unit(),pitchAxis.unit(),S(56.79f,57.161f,t)).unit();
  a.top=a.hip+spine*.524f;
  V chest=V{.44f+.18f*skid,-.134f-.71f*release,-.90f+.496f*release-.32f*lunge};
  a.front=mix(relative({.714f,.01f,-.66f}),chest,S(56.562f,57.209f,t));
  a.headDir=mix(V{.888f,-.31f,-.512f},V{.54f,-.38f-.43f*lunge,-.84f},lean)+spine*(.28f+.20f*loss);
  a.headUp=spine;a.core();
  for(int j:{0,1}){
    float s=2*j-1;
    V foot=bq(.279f+.297f*s-.106f*skid,.219f+.061f*lean,-.051f+.205f*s);
    V depart;
    // Ankles leave the planks sequentially and follow through on different arcs.
    if(!j){
      depart=pathAt(t,{
       {57.04f,{-.22f,-.524f,-.119f}},{57.229f,{-.049f,-.57f,-.254f}},
       {57.482f,{.155f,-.368f,.074f}},{57.632f,{-.116f,-.298f,.409f}},
       {57.772f,{-.458f,-.226f,.452f}},{57.941f,{-.648f,.108f,.237f}},
       {58.163f,{-.742f,.209f,.132f}},{58.37f,{-.641f,.281f,.121f}}});
    }else{
      depart=pathAt(t,{
       {57.10f,{-.29f,-.558f,.126f}},{57.365f,{-.416f,-.557f,.329f}},{57.538f,{-.553f,-.309f,.487f}},
       {57.802f,{-.648f,.158f,.436f}},{58.013f,{-.427f,.467f,.414f}},
       {58.159f,{-.41f,.544f,.325f}},{58.51f,{-.565f,.191f,.286f}}});
    }
    float freed=j?S(57.293,57.544,t):S(57.087,57.424,t);
    a.foot[j]=mix(foot,a.hip+depart,freed);
    a.bendKnee[j]=mix(V{.874f,.55f,.38f*s-.43f},j?V{-.107f,-.527f,.772f}:V{.32f,-.502f,-.89f},S(57.126,57.68,t));
    V gun=bq(.432f+.274f*s,.345f,-widthAt(.432f+.274f*s));
    V cant=a.shoulder[j]+V{.373f*s,.04f+.11f*s,-.479f};
    V held=mix(gun,cant,(j?.22f:.99f)*S(55.85f,56.809f,t));
    V offset;
    if(j){ // bracing palm lingers on the rail, then flies up behind the shoulder
      offset=pathAt(t,{
       {57.14f,{.407,-.426,-.02}},{57.405f,{.357,-.422,.318}},{57.627f,{-.065,.303,.579}},
       {57.801f,{-.138,.481,.389}},{57.952f,{.317,.25,.448}},{58.103f,{.536,-.254,.225}},
       {58.34f,{.431,-.289,.166}}});
    }else{
      offset=pathAt(t,{
       {56.831f,{-.335,-.107,-.38}},{57.117f,{-.484,.206,-.34}},{57.351f,{-.408,.237,-.421}},
       {57.574f,{-.177,.164,-.564}},{57.804f,{.171,-.021,-.558}},{58.053f,{.577,-.228,-.29}},
       {58.242f,{.483,-.214,-.207}}});
    }
    float loose=j?S(57.257f,57.606f,t):S(56.81f,57.213f,t);
    a.hand[j]=mix(held,a.shoulder[j]+offset,loose);
    a.closure[j]=.84f-.45f*loose-.31f*bell((t-(j?57.719f:57.267f))*4.7f);
    V aim=j?V{-.17f,.31f,.92f}:V{-.43f,.167f,-.832f};
    a.bendArm[j]=mix(V{-.58f,-.21f,.81f*s},aim+V{-.55f,-.46f,.12f*s}*lunge,loose);
  }
  a.bones();
 }
 void pose(){
  m=boat.scl;t=T;strokeDrive=reach=plant=0;body=Form{};auto& a=body;
  for(auto k:strokes){
   float d=t-k;plant+=S(-.22,.046,d)*(1-S(.68,1.07,d));
   strokeDrive+=S(-.04,.86,d)*(1-S(.88,1.52,d));
   reach+=S(-.65,-.13,d)*(1-S(.08,.81,d));
  }
  grab=S(32.09,33.64,t);releaseNet=S(30.91,31.58,t);
  float lift=S(33.69,34.63,t),swap=S(34.43,35.94,t);
  slip=S(47.26,47.91,t);brace=S(49.06,50.16,t);
  stand=S(34.36,36.13,t)-.53f*brace;
  float absorb=S(34.1f,36.9f,t);
  float balance=clamp(boat.roll,-.506f,.506f)*absorb;
  float trim=clamp(boat.pitch,-.28f,.28f)*absorb;
  float wobble=.011f*sinf(t*3.43f)-.227f*abs(trim)-.134f*abs(balance)-.048f*strokeDrive;
  float cover=bell((t-47.715f)*4.f);
  a.hip=bq(.565f-.287f*grab+.111f*reach-.14f*strokeDrive-.045f*trim-.069f*slip+.091f*brace,.421f+.416f*stand-.056f*plant+wobble-.146f*cover,-.067f-.058f*plant-.056f*slip-.094f*brace+.16f*balance);
  float yaw=-.67f-1.96f*S(31.3,32.63,t)+1.88f*lift-.32f*strokeDrive;
  V direction={cosf(yaw),.02f,sinf(yaw)};
  float bend=.26f+.69f*bell((t-33.493f)*2)+.25f*plant+.263f*cover+.19f*slip+.29f*brace;
  V spine=relative(direction*sinf(bend)+Y*cosf(bend))+V{-.37f*trim,.016f,.63f*balance};
  a.top=a.hip+spine.unit()*.523f;a.front=relative(direction);
  float gl= .29f-.47f*bell((t-30.39f)*1.14f)+.23f*grab-.48f*lift+.38f*slip+.21f*plant;
  a.headDir=relative(direction-Y*gl);a.headUp=Y;a.core();
  // A single rigid shaft passes through both palms. Correct grip position by
  // intersecting the reach of each shoulder before solving either elbow.
  V held=bq(.154f+.226f*reach-.174f*strokeDrive+.16f*slip,1.297f+.081f*plant-.177f*slip+.052f*wobble,-.30f-.04f*reach-.32f*slip);
  V mid=bq(-.047f,.97f,-.26f);
  grip=mix(mix(bq(-.12f,.35f,.32f),mid,lift),held,swap);
  float az=mix(3.10f,.89f,swap)+strokeDrive*1.43f+.16f*slip;
  float dip=-.105f+.423f*lift+.28f*swap+.298f*plant-.132f*slip;
  V dir=V{cosf(az)*cosf(dip),-sinf(dip),-sinf(az)*cosf(dip)};
  blade=grip+dir*2.127f;
  blade=mix(mix(bq(-2.32f,.61f,.01f),blade,lift),surface(.96f-1.81f*strokeDrive,-1.029f-.29f*sinf(strokeDrive*pi),-.229f),plant*.65f);
  dir=(blade-grip).unit();
  for(int i=0;i<5;i++)for(int j:{1,0}){
    V offset=dir*(j?.071f:.586f);
    V target=Form::bound(a.shoulder[j],grip+offset,.675f);
    grip=mix(grip,target-offset,S(33.66,34.29,t)*S(49.39f,48.833f,t));
  }
  float adrift=S(lose,49.62,t),d=max(0.f,t-lose);
  V r=surface(.42f+.285f*d,-1.53f-.45f*d,.049f), tip=surface(1.15f+.38f*d,-3.48f-.37f*d,.037f);
  grip=mix(grip,r,adrift);blade=grip+mix(dir,(tip-r).unit(),adrift).unit()*2.13f;
  if(t>=54){crossing();head=a.skull;return;}
  for(int j:{0,1}){
   float s=j?1:-1;
   float move=S(32.16f+.21f*j,33.201f+.21f*j,t);
   a.foot[j]=bq(.84f-.534f*move+s*(.045f+.231f*lift)+.05f*brace,.216f+.124f*sinf(move*pi),.171f*s-.022f);
   a.bendKnee[j]=relative({.77f-.98f*grab+1.03f*lift,.641f,-.319f+.38f*s});
   V netHand=bq(.974f+.076f*s,.521f-.15f*releaseNet,-.473f-.055f*s);
   V gun=bq(.401f+s*.298f,.375f,-.489f);
   V catchPoint=grip+(blade-grip).unit()*(j?.071f:.586f);
   V hold=mix(mix(netHand,gun,releaseNet),catchPoint,S(32.02f+.24f*j,33.51f+.283f*(1-j),t));
   V flail=a.shoulder[j]+V{.32f*s,-.015f+.246f*s,-.442f};
   hold=mix(hold,flail,S(48.73f+.144f*j,49.19f+.146f*j,t));
   a.hand[j]=mix(hold,gun,S(49.31f+.15f*j,50.1f+.23f*j,t));
   a.closure[j]=.89f-.76f*bell((t-49.17f-.18f*j)*3.37f);
   a.bendArm[j]=relative({-.59f+.39f*s,-.52f,.64f*s});
   if(!j&&t>46.45f&&t<48.08f){
     V pole=normalTo((a.hand[j]-a.shoulder[j]).unit(),a.bendArm[j]);
     a.bendArm[j]=mix(pole,V{-.75f,.24f,-.8f},S(46.45f,46.95f,t)*S(48.08f,47.62f,t));
   }
  }
  a.bones();head=a.skull;
 }
} act;
