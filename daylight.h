// Dawn. Low sun in the east. The last camera looks towards the cool western bank.
V sunlit(float x,float y){
 bool east=shot>=9;
 float u=(x-cam.mx)/cam.f,v=(cam.hor-y)/cam.f;
 float h=(y-cam.my)/cam.f;
 float px=u*5.1f-.013f*(T-70),py=v*8;
 float rim=sqrtf(u*u+h*h);
 float day=east?1:.0f;
 V blue=east?V{72,109,161}:V{64,120,170};
 V pink=east?V{244,139,115}:V{226,152,158};
 V honey=east?V{255,207,141}:V{254,206,180};
 V c=mix(blue,pink,bell((v-.064f)*6.1f));
 c=mix(c,honey,bell(v*9.5f));
 // Backlit storm remnants. A warm narrow light on the lower edge.
 float base=fb(px*.81f+3,py*1.12f+27,5);
 float top=fb(px*1.2f+base,py*2.71f+.47f*base,6)+.22f*fb(px*5,py*9+.61f*base,4);
 float shelf=base*.51f+.84f*top+.24f*n2(px*2-5,py*2+38)-.103f;
 float t=S(-.06,.12,shelf)*S(.004,.089,v);
 V air=mix(V{137,84,107},V{47,76,127},S(.015,.26,v));
 V clouds=mix(pink,air,.84f*S(-.08,.54,shelf)) + V{32,23,24}*top;
 clouds+=V{34,50,35}*bell((shelf+.008f)*13);
 c=mix(c,clouds,t*.88f);
 float cir=fb(px*1.67f-.014f*T,py*9.5f+3+.43f*base,5);
 c+=V{17,13,8}*(base+.45f*cir+top);
 float laced=S(.092,.49,cir+.18f*base);
 c=mix(c,V{255,210,175},laced*.44f*S(.33,.08,v));
 float glowPower=1/(1+sq(rim*4.5f));
 if(east){
   float r=cam.mr/cam.f;
   c=mix(c,V{255,152,75},.57f*glowPower);
   c+=V{32,23,9}*(glowPower*(1.03f+base));
   c+=V{61,56,32}*bell(rim*10);
   c+=V{19,36,40}*bell(rim*26);
   c+=V{20,15,9}*(bell((v-.016f)*81)*glowPower);
   float veil=fb(6.74f*u-T*.031f,37*v+41,4);
   float line=bell((v-.116f-veil*.024f)*78);
   c+=V{37,31,12}*(line*glowPower);
   c=mix(c,V{81,69,114}+V{71,47,28}*veil,.39f*S(.221f,.624f,veil+.71f*shelf)*S(.13,.24,v));
   c+=V{54,37,19}*(.46f+.34f*veil)*bell((u-.36f*(v-.075f))*17.f)*S(.32f,.08f,v);
   c=mix(c,V{255,252,214},1-S(.97,1.015f,rim/r));
 }else{
   c=mix(c,V{255,188,156},.42f*bell((u+.31f)*3)*bell(v*8));
   float g=rim/(cam.mr/cam.f);
   c=mix(c,V{255,240,220},.31f*(1-S(.926f,1.07f,g))*(1-t));
 }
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
    float sun=shot==9?bell(u*6.4):0.f;
    float n=fb(i*.003f/U-T*.085f,v*92.f,4);
    float peak=.007f+.006f*fb(i*.007f/U,9.3,5);
    V far=shot==9?V{155,111,122}:V{118,97,124};
    c=mix(c,far,.43f*S(.003,-.002,v-peak));
    float density=(shore.at(i,clamp(int(j+H*.45f-cam.hor),0,H-1))>>24)/255.f;
    c=mix(c,mix(V{60,55,83},V{210,129,91},sun),density*.82f);
    V fog=mix(shot==9?V{255,188,138}:V{246,190,177},V{255,216,158},sun);
    c=mix(c,fog,(.59f+.33f*n)*bell((v+.003f-.007f*n)*54));
    float ash=fb(i*.0019f/U+.139f*(T-79),v*88.f+.015f*(T-79),4);
    float wisp=bell((v-.011f-.015f*ash-.006f*n)*95.f);
    c+=V{31,24,11}*(sun*bell(v*16));
    c=mix(c,V{255,201,148},.36f*(.49f+.54f*ash)*wisp*(1-sun));
   }
   film.at(i,j)=pack(c);
  }
 }
}
// Water scattering between cool silt and thin ribbons of reflected peach cloud.
void dayRiver(){
 float m=boat.scl,sx=boat.center.x,sy=boat.center.y,sl=boat.tilt;
 bool east=shot>=9;
 const float alt=(cam.hor-cam.my)/cam.f,mu=(cam.mx-.5f*W)/cam.f;
 const float lift=shot==8?1.f:S(.258f,.768f,cam.sd);
 const float swellAmount=chop(T);
 int begin=cam.sky?int(cam.hor)+int(1*U):0;
 float ang=boat.yaw-cam.ang;
 for(int j=begin;j<H;j++){
  float yr=(j-cam.cy)/cam.f,n=cam.cd-yr*cam.sd;
  float zd=max(.002f,cam.sd+yr*cam.cd),z0=cam.h/zd;
  float v=zd/max(n,.3f),edge=S(.006,.124,v),a=j/float(H);
  float oo=1-S(.093,.79f,v);
  for(int i=0;i<W;i++){
   float u=(i-.5f*W)/cam.f;
   float x=cam.cx+(cam.ca*u-cam.sa*n)*z0,z=cam.cz+(cam.ca*n+cam.sa*u)*z0;
   float dx=(i-sx)/m,dy=(j-sy)/m-dx*sl;
   V g=swell.get(x,z)*swellAmount+bigW.get(x,z)*force;
   g+=fineW.get(x,z)*.336f;
   float nx=(cam.ca*g.x+cam.sa*g.z)*(.17f+.83f*edge);
   float ny=(cam.ca*g.z-cam.sa*g.x)*(.19f+.81f*edge);
   float u1=u-mu-nx*1.7f*min(1.f,v+ny);
   float h=ny*2+nx*u*2+v;
   float sh=bell((h-.046f)*8.6f);
   float slope=nx*.41f+ny*.89f,layer=n2(x*.124f+.014f*T,z*.182f+.034f*T);
   float r=S(-.078,.087,slope);
   V c;
   if(lift<1.f){
    V base=mix(V{21,51,85},V{56,108,136},r)+V{19,23,32}*(g.y*5+layer*.21f);
    V clear=mix(V{66,107,148},V{119,144,175},bell(h*4.3f));
    V sunset=mix(V{228,132,127},V{254,187,148},sh);
    float path=east?bell(u1*4.1f):.31f*bell((u+.245f)*4.7f);
    V reflected=mix(clear,sunset,sat(.22f+sh*.54f+.135f*layer+.25f*oo-.66f*S(.12f,.59f,h)));
    reflected+=V{24,7,4}*bell((h-.178f)*14.1f);
    c=mix(base,reflected,(.81f-.27f*S(.17,.57,v))*(.83f+.17f*r));
    c+=V{47,32,22}*((r-.37f)*oo+.36f*layer*edge);
    if(east){
     float col=bell((u1+.43f*nx)*9.4f);
     float glint=bell((u1+.55f*nx)*44)*bell((h-alt)*16.f);
     c=mix(c,V{255,148,63},path*.64f*(.25f+sh*.46f+.55f*(1-S(.092,.43,v))));
     c+=V{64,53,19}*(col*(.35f+.81f*sh+.55f*r));
     c+=V{249,167,86}*glint;
     c+=V{125,112,86}*(S(.70f,.96f,r)*col*(.28f+.72f*edge));
    }else{
     c+=V{71,53,33}*(sh*.61f+path*.77f)*S(.01,.14,v);
    }
    float mist=(.89f+.143f*layer)*(1-S(.004,.074,v));
    if(v<.145f){
      float vapor=fb(u*4+T*.023f,v*54+T*.089f,4);
      float trail=bell((v-.040f-.022f*vapor)*45)*(.26f+.38f*vapor);
      c=mix(c,east?V{255,207,151}:V{240,198,194},sat(trail));
    }
    V line=east?V{224,158,129}:V{187,151,160};
    c=mix(c,line+V{41,38,17}*path,mist*.79f);
    float aureole=bell((u-mu+.18f*nx)*10.7f)*bell((h-.08f)*13);
    c+=V{31,28,19}*aureole;
    float ray=bell((u-mu)*4.31f);
    if(v<.18f){
      float thin=fb((u+.008f*T)*5.9f,v*67.2f+.41f,3);
      float veil=S(.07,.61,thin+.31f)*bell((v-.04f*thin-.033f)*29);
      c=mix(c,V{244,190,158}+V{23,27,23}*ray,.46f*veil);
    }
   }
   V amber=c;
   if(lift>0){
    float q=(i*1.f/W)+.43f*a-.55f+(shot==8?.061f:.10f)+.046f*layer;
    float tail=S(85.39,89.14,T);
    q+=tail*(.128f*layer+.062f*sinf(2.31f*a)+.044f*ny);
    q+=.11f*S(85.24,88.65,T);
    float hue=bell((q+nx*.71f-ny*.39f)*2.24f);
    float zonal=bell((q+.82f*nx+.29f*ny+.048f*layer)*8.32f);
    float filament=bell((slope-.06f)*34.f);
    float pool=bell((q-.17f-.56f*nx)*3.71f);
    float peak=S(.04,.136,slope+.015f*layer)*bell((q-.78f*nx-.15f*ny)*5.5f);
    float sw=bell((slope-.026f)*15);
    c=mix(V{7,41,58},V{32,94,100},.36f+.38f*layer+.35f*(1-r));
    c+=V{31,43,58}*(.33f+.52f*sw+.35f*r+g.y*2.31f);
    c+=V{72,45,43}*(.64f*hue*(.41f+.56f*r+.25f*filament)+.38f*pool);
    c+=V{104,47,8}*(zonal*(.135f+.51f*r+.34f*sw));
    c+=V{86,62,45}*(hue*(filament*.66f+.31f*sw)*r);
    c+=V{240,140,51}*peak;
    c+=V{180,142,51}*bell((slope-.062f)*259)*zonal;
    c+=V{55,23,9}*(zonal*.33f+peak);
    c=c*V{1.004f,.979f,.89f};
    c+=V{41,13,4}*(hue*.53f+.44f*zonal);
    c+=V{52,37,39}*(S(.59f,.0f,a)*(.55f+.45f*layer));
    c=mix(c,V{215,172,166},.36f*(1-S(0,.65,a))*(.65f+.32f*layer));
   }
   if(lift>0.f)c=mix(amber,c,lift);
   if(shot>=9){
     float fog=bell((a-.289f-.18f*layer)*8.87f)*(.35f+.4f*layer)*S(79.03f,80.76f,T)*(1-S(81.58,82.77,T));
     c+=V{27,20,17}*fog;
     float shade=bell((g.y+.022f)*43.f)*bell((slope-.031f)*19.f);
     c+=V{24,14,5}*(lift*shade*sat(.57f+.42f*layer));
   }
   if(fabsf(dx)<3.08f){
    float side=dy+.31f*nx+.16f*ny;
    float f=sat(1-sq(dx*.424f));
    float ao=bell(dx*.403f)*bell(side/(.22f+.61f*cam.sd));
    c=c*(1-.53f*ao);
    if(lift<1.f&&dy>-.066f){
     float wav=(.54f+dy*1.6f);
     int tx=i+nx*m*wav*1.4f;
     int ty=sy+m*(dx*sl-dy+ny*wav*4.19f-.07f);
     if(tx>=0&&ty>=0&&tx<W&&ty<H){
      u32 q=props.at(tx,ty);
      c=over(c,q,.83f*(1-lift)*(1-S(.02,1.47,dy))*S(-.055,.053,dy));
     }
    }
    c+=V{162,114,66}*(.27f*bell((side-.43f*cam.sd*f-.041f)*54)*f*r);
   }
   film.at(i,j)=pack(c);
  }
 }
}
