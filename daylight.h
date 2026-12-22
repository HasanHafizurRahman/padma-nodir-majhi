// Phase 6A: Same dark-indigo night aftermath. Dawn completely removed.
// Storm clouds retreat just enough for silver moonlight to touch the overturned hull and heavy swells.
V sunlit(float x,float y){
 float u=(x-cam.mx)/cam.f,v=(cam.hor-y)/cam.f;
 float h=(y-cam.my)/cam.f;
 float px=u*5.1f-.018f*(T-AFTERMATH_T),py=v*8;
 float rim=sqrtf(u*u+h*h);
 float reveal=S(AFTER_SHOT_T,82.8f,T);
 V zenith=V{3,7,19};
 V mid=V{9,18,38};
 V horizonCol=V{20,35,62};
 V c=mix(zenith,mid,bell((v-.12f)*4.2f));
 c=mix(c,horizonCol,bell(v*7.8f));
 // Retreating storm remnants parting around the pale silver moon.
 float base=fb(px*.81f+3,py*1.12f+27,5);
 float top=fb(px*1.2f+base,py*2.71f+.47f*base,6)+.22f*fb(px*5,py*9+.61f*base,4);
 float shelf=base*.51f+.84f*top+.24f*n2(px*2-5,py*2+38)-.14f-.22f*reveal;
 float clearGap=S(cam.mr/cam.f*.85f,cam.mr/cam.f*3.1f,rim)*(.45f+.55f*(1.f-reveal));
 float t=S(-.06f,.16f,shelf)*S(.004f,.089f,v)*sat(clearGap+.22f);
 V cloudDark=V{6,11,26};
 V cloudEdge=V{64,88,124};
 V clouds=mix(cloudEdge,cloudDark,.86f*S(-.08f,.50f,shelf))+V{10,16,28}*top;
 float lining=bell((shelf+.01f)*11.f)*(.45f+.55f*reveal);
 clouds+=V{88,118,154}*lining*(1.f/(1.f+sq(rim*2.6f)));
 c=mix(c,clouds,t*.90f);
 // Faint silver moon disc and diffused cold halo.
 float glowPower=1.f/(1.f+sq(rim*4.2f));
 float r=cam.mr/cam.f;
 c+=V{52,74,108}*(glowPower*(.62f+.48f*reveal));
 c+=V{34,50,76}*bell(rim*9.f)*reveal;
 c+=V{22,34,54}*bell(rim*24.f)*reveal;
 float disc=(1.f-S(.95f,1.02f,rim/r))*(.68f+.32f*reveal);
 float maria=fb(u*32.f+17.f,h*32.f+9.f,4);
 V moonCol=V{226,236,250}-V{48,54,64}*S(.05f,.58f,maria);
 c=mix(c,moonCol,disc);
 return c;
}
void sunrise(){
 if(!cam.sky||cam.hor<=0.f)return;
 int w=W/2,hh=int(cam.hor/2)+8;
 vector<V> b(w*hh);
 for(int j=0;j<hh;j++)for(int i=0;i<w;i++)b[j*w+i]=sunlit(2*i,2*j);
 for(int j=0;j<int(cam.hor)+int(4*U)+2;j++){
  float v=(cam.hor-j)/cam.f;
  for(int i=0;i<W;i++){
   int a=j/2*w+i/2;V c=mix(b[a],b[a+w],(j&1)*.5);
   if((i&1)&&i<W-1)c=mix(c,mix(b[a+1],b[a+w+1],(j&1)*.5),.5);
   if(v<.089f){
    float u=(i-cam.mx)/cam.f;
    float moonSide=bell(u*4.6f);
    float n=fb(i*.003f/U-T*.065f,v*92.f,4);
    float peak=.007f+.006f*fb(i*.007f/U,9.3,5);
    c=mix(c,V{16,26,46},.52f*S(.003,-.002,v-peak));
    float density=(shore.at(i,clamp(int(j+H*.45f-cam.hor),0,H-1))>>24)/255.f;
    c=mix(c,mix(V{7,12,24},V{22,38,60},moonSide),density*.86f);
    V mist=mix(V{20,34,58},V{68,94,126},moonSide);
    c=mix(c,mist,(.48f+.30f*n)*bell((v+.003f-.007f*n)*54));
   }
   film.at(i,j)=pack(c);
  }
 }
}
// Heavy dark-indigo night water reflecting cold silver moonlight through parting clouds.
void dayRiver(){
 float m=boat.scl,sx=boat.center.x,sy=boat.center.y,sl=boat.tilt;
 bool moonShot=shot==9;
 const float alt=(cam.hor-cam.my)/cam.f,mu=(cam.mx-.5f*W)/cam.f;
 const float lift=shot==8?1.f:shot==10?1.f:S(.22f,.74f,cam.sd);
 const float swellAmount=chop(T);
 int begin=cam.sky?int(cam.hor)+int(1*U):0;
 float reveal=S(AFTER_SHOT_T,82.8f,T);
 for(int j=begin;j<H;j++){
  float yr=(j-cam.cy)/cam.f,n=cam.cd-yr*cam.sd;
  float zd=max(.002f,cam.sd+yr*cam.cd),z0=cam.h/zd;
  float v=zd/max(n,.3f),edge=S(.006,.124,v),a=j/float(H);
  for(int i=0;i<W;i++){
   float u=(i-.5f*W)/cam.f;
   float x=cam.cx+(cam.ca*u-cam.sa*n)*z0,z=cam.cz+(cam.ca*n+cam.sa*u)*z0;
   float dx=(i-sx)/m,dy=(j-sy)/m-dx*sl;
   V g=swell.get(x,z)*swellAmount+bigW.get(x,z)*force;
   g+=fineW.get(x,z)*.42f;
   float nx=(cam.ca*g.x+cam.sa*g.z)*(.19f+.81f*edge);
   float ny=(cam.ca*g.z-cam.sa*g.x)*(.21f+.79f*edge);
   float u1=u-mu-nx*1.7f*min(1.f,v+ny);
   float h=ny*2+nx*u*2+v;
   float slope=nx*.41f+ny*.89f,layer=n2(x*.124f+.014f*T,z*.182f+.034f*T);
   float r=S(-.08f,.09f,slope);
   V c;
   if(lift<1.f){
    V base=mix(V{4,11,24},V{16,35,58},r)+V{8,15,24}*(g.y*4.5f+layer*.21f);
    V skyRefl=mix(V{14,28,50},V{44,68,98},bell(h*4.3f));
    float path=moonShot?bell(u1*4.4f):.26f*bell((u+.22f)*4.9f);
    c=mix(base,skyRefl,(.68f-.24f*S(.17,.57,v))*(.80f+.20f*r));
    if(moonShot){
     float col=bell((u1+.42f*nx)*9.2f);
     float glint=bell((u1+.56f*nx)*46)*bell((h-alt)*15.f);
     c+=V{34,54,82}*(path*(.35f+.65f*reveal));
     c+=V{62,88,118}*(col*(.35f+.65f*r)*(.45f+.55f*reveal));
     c+=V{188,214,238}*(glint*(.55f+.45f*reveal));
    }else{
     c+=V{24,42,66}*(path*.62f)*S(.01,.14,v);
    }
    if(v<.145f){
      float mist=(.75f+.18f*layer)*(1-S(.004,.078,v));
      c=mix(c,V{20,34,56}+V{24,38,58}*path,mist*.72f);
    }
   }
   V lowView=c;
   if(lift>0){
    float q=(i*1.f/W)+.40f*a-.52f+(shot==8?.04f:.08f)+.046f*layer;
    float moonPool=bell((q+nx*.65f-ny*.35f)*2.4f);
    float crest=S(.042f,.14f,slope+.015f*layer);
    float ripple=bell((slope-.025f)*16.f);
    c=mix(V{3,10,22},V{13,32,52},.35f+.38f*layer+.32f*(1-r));
    c+=V{16,32,52}*(.30f+.50f*ripple+.34f*r+g.y*2.8f);
    c+=V{40,64,92}*(.58f*moonPool*(.40f+.58f*r)*(.62f+.38f*reveal));
    c+=V{112,146,180}*(crest*moonPool*(.35f+.65f*reveal));
    c+=V{156,188,220}*(bell((slope-.066f)*180.f)*moonPool*.52f);
    c=mix(c,V{10,22,40},.28f*(1-S(0,.62,a)));
   }
   if(lift>0.f)c=mix(lowView,c,lift);
   if(fabsf(dx)<3.08f){
    float side=dy+.31f*nx+.16f*ny;
    float f=sat(1-sq(dx*.424f));
    float ao=bell(dx*.403f)*bell(side/(.22f+.61f*cam.sd));
    c=c*(1-.62f*ao);
    if(lift<1.f&&dy>-.066f){
     float wav=(.54f+dy*1.6f);
     int tx=i+nx*m*wav*1.4f;
     int ty=sy+m*(dx*sl-dy+ny*wav*4.19f-.07f);
     if(tx>=0&&ty>=0&&tx<W&&ty<H){
      u32 q=props.at(tx,ty);
      c=over(c,q,.78f*(1-lift)*(1-S(.02,1.47,dy))*S(-.055,.053,dy));
     }
    }
    // Cold silver moonlight rim against the dark wet hull.
    c+=V{84,116,148}*(.24f*bell((side-.43f*cam.sd*f-.041f)*54)*f*r);
   }
   film.at(i,j)=pack(c);
  }
 }
}
