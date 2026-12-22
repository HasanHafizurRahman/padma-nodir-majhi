// Camera frustum projection of the river. Shallow views use the nearest
// intersected slope. The height and normal fields are in metres.
float strokeOut(float t);
void roughRiver(){
 displacement();
 const int stride=(W+stepX-1)/stepX+1;
 const float m=boat.scl,sx=boat.center.x,sy=boat.center.y;
 const float ca=cam.ca,sa=cam.sa,wetSky=1-S(30,39,T);
 const float xs=boat.root.x,zs=boat.root.z;
 float cyaw=cosf(boat.yaw),syaw=sinf(boat.yaw);
 float keyPos=cam.sky?(shot==3?.36f:.617f):.459f;
 float reach=shot==7?S(60.96,61.41,T):0;
 float room=shot==6?S(56.38,57.45,T)*S(59.4,58.21,T):0;
 float pass=.15f+.85f*S(31,41,T);
 float az=1.f/(.204f+.38f*force);
 float air=.38f+.58f*force;
 vector<V> sky(W);
 int start=0;
 if(cam.sky){
  start=clamp(int(cam.hor+1.0f),0,H-1);
  // Reflect a filtered strip of the sky. Keep distant house lights out of
  // this diffuse term so they cannot stretch into ruler-straight bars.
  int ew=max(4,int(83.f*U));
  V total{};
  auto at=[&](int i){return rgb(film.at(clamp(i,0,W-1),max(0,start-int(11*U)-1)));};
  for(int i=-ew;i<=ew;i++)total+=at(i);
  for(int i=0;i<W;i++){
    sky[i]=total*(1.f/(2*ew+1));total+=at(i+ew+1)-at(i-ew);
  }
 }
 for(int j=start;j<H;j++){
  float yr=(j-cam.cy)/cam.f,n=cam.cd-yr*cam.sd;
  float zd=max(.001f,cam.sd+yr*cam.cd),z0=cam.h/zd;
  float low=1-S(.06,.34,zd),near=S(49,13,z0);
  float haze=cam.sky?sat(.98f*(1-S(.0001f,.124f,zd))+.21f*(1-near)):0;
  float blur=.16f+.84f*S(.009f,.24f,zd);
  for(int i=0;i<W;i++){
   float u=(i-.5f*W)/cam.f;
   int k=j*stride+i/stepX;
   float height=mix(projectedField[k],projectedField[k+1],(i%stepX)*1.f/stepX);
   float depth=z0-height/zd;
   float x=cam.cx+(ca*u-sa*n)*depth,z=cam.cz+(sa*u+ca*n)*depth;
   float a=x-xs,b=z-zs;
   Surface::Cell data=surf.get(x,z);
   float distance=max(abs(a)*1.12f,b);
   float fade=S(34,19,distance);
   V slope=V{data.x,data.y,data.z};
   if(fade<1){
    V far=bigW.get(x,z)*force+swell.get(x,z)*(.72f*chop(T));
    slope=mix(far,slope,fade);
   }
   float h=slope.y;
   V f=fineW.get(x+.17f*h,z+.23f*h);
   float px=(slope.x+f.x*(.65f+.75f*force))*blur,pz=(slope.z+f.z*(.65f+.75f*force))*blur;
   float xx=ca*px+sa*pz,zz=ca*pz-sa*px;
   float incidence=sat((zd+n*zz+u*xx)/sqrtf((1+u*u+yr*yr)*(1+px*px+pz*pz)));
   float fresnel=.0203f+.9797f*sq(sq(1-incidence))*(1-incidence);
   float front=.83f*pz+.307f*px;
   float edge=S(-.12f-.12f*force,.087f+.39f*force,front);
   float elevation=S(-.29f,.59f,h);
   float phase=bell((xx*.46f+zz*.88f-.28f)*az*1.97f);
   float swath=bell((u+.13f+xx*.37f)*3.86f);
   float glint=bell((xx+.18f+u*.57f)*8)*bell((zz-.122f)*7.93f);
   float mottle=.55f+.46f*n2(x*.68f-T*.23f,z*.93f+T*.77f);
   // Clear black-blue trough, milky jade backscatter through the thin lip.
   V water=V{7,15,31}+V{12,24,37}*(.21f+.68f*edge+.36f*swath+.42f*phase+.26f*mottle);
   water+=V{16,41,50}*(elevation*(.39f+.67f*edge));
   water+=V{13,37,33}*(elevation*edge*mottle);
   water+=V{37,45,59}*((.47f+.53f*swath)*fresnel*(.74f+.31f*low));
   water+=V{30,44,74}*(glint*(.48f+.6f*swath));
   water+=V{31,49,62}*((.39f+.61f*phase)*swath*(.17f+.64f*wetSky));
   water=water*(.94f-.26f*S(.02f,-.51f,h));
   // Foam is formed by compression, then streaked and eroded along the local wind.
   float cap=fade*data.cap+(1-fade)*.49f*S(.18f,.739f,h);
   if(cap>.002f){
    float sx=x-.36f*T+.21f*slope.x,sz=z+T*2.26f-.23f*slope.z;
    float r=n2(sx*2.76f,sz*3.72f)+.56f*n2(sx*7.35f,sz*9.24f)+.32f*n2(sx*29.4f,sz*41.8f);
    float lace=S(-.17,.59,r+.61f*cap);
    float foam=sat((.11f+.46f*lace+.49f*S(.13,.425,r+cap*.62f))*cap);
    float l=bell((r+.23f-cap*.31f)*8.2f)*sat(cap*2.13f);
    float veins=n2(sx*18.28f+1.37f*r,sz*23.38f+.63f*r);
    foam*=.837f+.21f*veins+.16f*lace;
    l+=.38f*bell(veins*8.83f)*cap;
    V ice=V{153,194,203}+V{29,32,30}*(r+edge+.11f);
    water=mix(water,ice,.83f*foam+.20f*l);
    water+=V{14,27,26}*(cap*(.74f+.26f*mottle));
   }
   float shaft=bell((i/float(W)-keyPos+xx*.17f)*5.22f);
   water+=V{95,135,161}*(bolt*(.192f+.73f*shaft*(.48f+.62f*phase+.73f*glint)+.29f*fresnel));
   // One opening in the cloud deck crosses the fall. The shape remains backlit
   // during the brief reach even when the lens is far above the river.
   if(room+reach>0){
    float lean=shot==7?strokeOut(T):0.f;
    float cxSpot=shot==7?.98f:.59f,czSpot=shot==7?1.45f:2.93f;
    float area=bell((a-cxSpot-.32f*lean)*.44f)*bell((b+czSpot-.65f*lean)*.42f);
    float soft=sat((room*.82f+reach*.88f)*area);
    water=mix(water,V{72,108,136}+V{22,30,42}*(edge+.38f*mottle),soft*.72f);
    water+=V{14,20,28}*soft;
   }
   if(cam.sky){
    float shroud=bell((i/float(W)-keyPos)*3.f);
    water+=V{11,17,21}*(air*shroud*(1-near));
    float mirage=.124f*(1-near)*n2(x*.196f+T*.34f,z*.88f);
    water=mix(water,sky[i]*.816f+V{7,11,18},sat(haze*(.958f+mirage)));
    if(shot==3&&T<32.11f&&zd<.055f){
      for(P p:lights){
        float d=(i-p.x)/U-.94f*xx*277;
        float flick=1-S(28.3f+3.75f*p.x/W,28.97f+3.75f*p.x/W,T);
        if(abs(d)<10)water+=V{160,93,49}*(.52f*bell(d*.318f)*bell((zz-.02f)*19.72f)*flick*S(.042f,.012f,zd));
      }
    }
    if(zd<.015f)water=mix(sky[i]*.85f,water,S(0,.014f,zd));
   }
   float dx=(i-sx)/m,dy=(j-sy)/m;
   if(abs(dx)<4.35f&&abs(dy)<4.8f){
     float wx=a*cyaw+b*syaw,wz=b*cyaw-a*syaw;
     float shadow=bell(wx*.418f)*bell(wz*1.18f);
     water=water*(1-.52f*shadow);
     float slip=abs(wz)-.52f*sat(1-sq(wx*.43f));
     float side=bell((slip+.028f*sinf(wx*9+T*4.3f)-.054f)*14.52f)*S(2.5,1.7,abs(wx));
     water+=V{85,102,111}*(side*sat(.46f+.38f*n2(wx*17.f-T,wz*44)+.49f*mottle));
     if(lightPower>0){
      float lx=(i-boat.lamp.x)/m,ly=(j-boat.lamp.y)/m-.29f;
      float rel=ly-.579f+zz*(1.68f+ly*2.8f);
      float sx=lx-xx*(.34f+abs(ly)*.84f);
      float spot=bell(sx*7.36f)*bell(rel*1.67f)+.27f*bell(sx*3.79f)*bell(rel*.79f);
      float glow=bell(lx*1.73f)*bell((ly-.183f)*1.1f);
      water+=V{217,88,15}*((spot+.26f*glow)*S(-.17,.17,ly)*lightPower*S(2.67f,1.f,ly));
      water+=V{42,59,34}*(sat(spot*spot)*S(-.17,.06,ly)*lightPower);
     }
   }
   film.at(i,j)=pack(water);
  }
 }
}
