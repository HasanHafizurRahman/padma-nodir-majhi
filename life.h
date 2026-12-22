// Animal motion in metres relative to the dingi. No billboard silhouettes.
V up{0,1,0};
V around(float x,float z,float dy=0){
 V p=boat.root+V{x,0,z};p.y=level(p)+dy;return p;
}
void rings(V origin,float time,float power,int seed){
 if(time<0||time>2.84f)return;
 Rnd R{u32(seed)};
 const float m=boat.scl;
 for(int k=0;k<4;k++){
  float dt=time-k*.127f;
  if(dt<0)continue;
  float radius=sqrtf(.003f+dt)*.74f*power;
  float strength=.62f*(1-S(.13,2.14,time))*(1-k*.18f)*S(0,.18,dt);
  for(int j=0;j<94;j++){
   float a=tau*j/94.f,sz=radius+.0087f*sinf(a*3+T)+.0091f*cosf(a*7-.88f*T)+.018f*sinf(a*2+dt);
   if(R()<.306f)continue;
   auto tip=[&](float f){V b=origin+V{cosf(f)*sz,0,sinf(f)*sz*.9f};b.y=level(b)+.013f;return pv(b);};
   P p=tip(a),q=tip(a+.070f);
   stroke(p+P{0,.017f*m},q+P{0,.017f*m},V{14,49,63},m*.018f,.57f*strength);
   stroke(p,q,V{255,232,170},m*.011f,strength*R(.41,1.1));
  }
 }
 if(time>.55f)return;
 for(int k=0;k<119;k++){
  float a=R(0,tau),v=R(.21,1.8)*power,h=R(.32,2.51)*power;
  float t=time-R(.0f,.096f);
  if(t<0||t>h*.201f)continue;
  V dir={v*cosf(a),h-4.9f*t,v*sinf(a)};
  V p=origin+dir*t;
  stroke(pv(p),pv(p+(dir-up*4.9f*t)*.018f),V{255,236,193},R(.006f,.018f)*m,.92);
 }
}
// Three terns follow offset ellipses with different turn periods and bank angles.
V ternAt(int j,float t){
 float a=t-79.20f;
 float phi=j==0?3.245f+1.335f*a:j==1?.45f+1.083f*(a-1.4f):1.05f-1.51f*(a-2.7f);
 float r=j==0?3.72f:j==1?4.31f:3.25f;
 // Distinct banks and heights. The far tern climbs into view as the camera passes.
 if(j==2){phi+=.48f;r+=S(81.f,85.f,t)*1.03f;}
 if(j==1)phi+=.26f*S(81,84,t);
 float x=r*cosf(phi),z=(r-.63f)*sinf(phi);
 float h=1.42f+.68f*sinf(phi*.89f+.4f*j)+.37f*j+.23f*cosf(phi*2.08f);
 if(j==0)h=mix(h,.12f,bell((t-82.179f)*3.69f));
 if(j==1)h+=1.72f*bell((t-84.41f)*.91f);
 if(j==2)h+=1.52f*bell((t-85.7f)*.87f);
 if(j==1)h=mix(h,.43f,bell((t-81.40f)*2.07f));
 if(j==0){x-=5.1f*max(0.f,79.20f-t);h+=.34f*max(.0f,79.30f-t);}
 if(j==1){x+=5.48f*max(0.f,80.25f-t);h+=.41f*max(.0f,80.43f-t);}
 if(j==2){z+=6.4f*max(0.f,80.90f-t);h+=1.56f*max(0.f,80.90f-t);}
 // Follow the last tangent out of frame, with the final wing lifting over the horizon.
 float exitTime=j==0?87.32f:j==1?86.51f:86.87f;
 if(t>exitTime){
  float d=t-exitTime,w=j==0?1.335f:j==1?1.083f:-1.51f;
  float p=phi-d*w;
  x=r*(cosf(p)-sinf(p)*w*d);z=(r-.63f)*(sinf(p)+cosf(p)*w*d);
  h+=d*(j==0?2.02f:1.69f);
  float accel=1+.232f*d*d;
  x*=accel;z*=accel;
 }
 return boat.root+V{x,h-boat.root.y,z};
}
void shoal(int i,float gain){
 float m=boat.scl;
 float r=2.93f+.32f*sinf(i*73.13f)+.19f*cosf(T*1.22f+i*42.5f);
 float a=(i%6)*.198f+(i/6)*2.37f+(T-74)*(.576f+.077f*sinf(i*15.167f))+.12f*sin(i*1.7+T*2);
 float y=r*.612f+.134f*cosf(T*2.25f+i);
 float xx=r*cosf(a),zz=y*sinf(a);
 V at=around(xx,zz,.008f);
 float phase=sin(T*3.21f+i*71.63f);
 float clarity=gain*(.39f+.56f*S(-.9,1,phase))*(1-.42f*(1-S(.25,.61,cam.sd)));
 float scale=1.26f*(.68f+.38f*sq(sinf(18.62f*i)))*(.87f+.13f*cam.sd);
 V front=V{-r*sinf(a),0,y*cosf(a)}.unit(),right=cross(front,up);
 float th=T*(13.6f+i%4*1.73f)+i*72.75f;
 float q=sin(th);
 auto b=[&](float len,float width){
  V p=at+front*(len*scale)+right*((width)*scale);p.y=level(p)+.013f;
  return pv(p);
 };
 float roll=bell((phase-.89f)*6.54f);
 float flip=.24f+.28f*sinf(th*.42f);
 auto wave=[&](float f,float edge){
   float s=1-f;
   float arch=sin(th-4.2f*s)*(.092f*s*s+.0035f);
   float width=.053f*sqrtf(max(.0001f,s))*(.33f+1.9f*f)*(1-.56f*s);
   return b(f*.417f-.165f,arch+edge*width);
 };
 V dark=V{9,46,60};V pale=mix(V{94,135,138},V{233,207,143},flip);
 for(int k=0;k<13;k++){
   float a=k/13.f,c=(k+1)/13.f;
   polygon({wave(a,-1),wave(a,1),wave(c,1),wave(c,-1)},dark,.81f*clarity);
   stroke(wave(a,.57f),wave(c,.57f),pale,m*.0127f*scale,(.35f+.59f*roll)*clarity);
 }
 P t0=wave(.03f,0),last=wave(.14f,0),d=t0-last;
 P f=d.normal()*(scale*m*.057f);
 polygon({t0-f*.25f,t0+d*1.9f-f,t0+d,t0+d*1.87f+f,t0+f*.25f},V{35,76,79},.81f*clarity);
 stroke(wave(.69f,.18f),wave(.87f,.22f),V{242,231,191},m*.02f*scale,clarity*roll);
 if(phase>.5f){
  for(int s:{-1,1})curve(wave(.90f,.61f*s),b(.061f,s*.035f),b(-.119f,s*.093f),b(-.257f,s*.123f),V{245,210,161},m*.009f,(phase-.5f)*clarity*.82f);
 }

}
void seaLife(){
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 float m=boat.scl;
 for(int i=0;i<17;i++){
  float gain=S(71.89f+.21f*i,75.6f+.19f*i,T)*S(89.64f,88.82f,T);
  if(shot>=9)gain*=.10f+.27f*S(81.26f,82.71f,T)+.68f*S(83.78f+.039f*i,85.30f+.052f*i,T);
  if(gain>.001f)shoal(i,gain);
 }
 
 V dip=ternAt(0,82.179f);dip.y=level(dip);
 rings(dip,T-82.179f,.79f,92112);
 for(int j=0;j<3;j++){
  if(T<78.83f||T>89.85f)continue;
  V b=ternAt(j,T);V p=b+V{.15f,0,-.58f}*b.y;p.y=level(p);
  float fl=.72f+.23f*sin(T*17+2*j);
  float fade=S(78.98f,79.34f,T)*S(89.8f,89.15f,T);
  V shade=V{9,29,53};
  float size=(1+.15f*b.y)*m*min(1.f,cam.sd+.12f);
  float alpha=.223f*fade*sat(1.5f-b.y*.27f);
  for(int k=0;k<6;k++){
   P q=pv(p)+P{.016f*sinf(T*8+17*k),.023f*(k-2)}*size;
   oval(q,fl*size*.65f,.082f*size,.35f*cosf(j+T*1.38f),shade,alpha*.31f);
  }
 }
 film.flush();
}
void drawTern(int j){
 V b=ternAt(j,T);
 P center=pv(b);
 if(center.x<-boat.scl||center.x>W+boat.scl||center.y<-boat.scl||center.y>H+boat.scl)return;
 V d=(ternAt(j,T+.033f)-ternAt(j,T-.033f)).unit();
 float bank=.32f*cosf(1.19f*T+j*.98f)+(j==2?-.24f:.21f);
 float dip=j==0?bell((T-82.179f)*4.41f):0;
 d.y=clamp(d.y,-.48f,.72f)-.46f*dip;d=d.unit();
 V axis=cross(up,d).unit(),y=cross(d,axis).unit();
 V across=axis*cosf(bank)-y*sinf(bank);
 V normal=cross(d,across);
 float phase=T*(17.41f+1.07f*j)+j*.72f;
 float flap=S(-.49f,.25f,sinf(T*2.57f+j*6.91f))*(1-.87f*dip);
 float scale=j==0?1.345f:j==1?1.237f:1.064f;
 b.y+=.052f*flap*cosf(phase-.21f);
 auto coord=[&](float x,float h,float z){return pv(b+(d*x+normal*h+across*z)*scale);};
 float m=boat.scl*scale*clamp(cam.dist/(cam.dist-b.y*cam.sd),.83f,1.66f);
 bool backlit=cam.sd<.35f;
 V dark=backlit?V{39,32,51}:V{25,34,52},slate=backlit?V{95,65,75}:V{77,97,118};
 V cream=backlit?V{235,153,110}:V{249,226,186},white=backlit?V{178,115,88}:V{231,233,223};
 V border=V{255,217,132};
 float opacity=S(j==2?79.95f:78.2f,j==2?80.86f:78.86f,T);
 float glint=S(.22f,.71f,cam.sd);
 dark=mix(V{36,30,49},V{25,34,52},glint);
 slate=mix(V{91,54,70},V{66,92,118},glint);
 cream=mix(V{236,177,119},V{255,233,187},glint);
 white=mix(V{142,85,86},V{249,247,233},glint);
 auto wing=[&](float side){
  auto point=[&](float t,float rear){
   float a=.19f+.61f*flap*sinf(phase-.72f*t);
   float r=.236f+(.51f*flap*sinf(phase-1.22f))-.36f;
   float z=min(.51f,t)*cosf(a)+max(0.f,t-.51f)*cosf(r);
   float h=min(.51f,t)*sinf(a)+max(0.f,t-.51f)*sinf(r);
   float fore=.05f+.037f*sinf(pi*t)-.196f*sq(sq(t))-.11f*sq(t);
   float chord=.137f*(1+.19f*sinf(t*pi))*(1-.98f*powf(t,2.5f));
   return coord(fore-rear*chord,.533f*h+.02f*sinf(pi*t)*(1-.31f*rear),side*z*.55f);
  };
  for(int k=0;k<13;k++){
   float t=k/13.f,f=(k+1)/13.f;
   V base=mix(white,slate,.15f+.72f*S(.54f,.97f,t));
   base+=V{12,9,1}*sinf(phase-.5f)*flap*glint;
   P aa=point(t,0),bb=point(f,0),cc=point(f,.993f),dd=point(t,1);
   polygon({aa,bb,cc,point((t+f)*.5f,1.164f),dd},base,opacity);
   stroke(aa,cc,base,m*.017f,opacity);
   stroke(aa,bb,k>9?slate:cream,.014f*m,opacity);
   stroke(dd,cc,k>5?dark:slate,.010f*m,opacity);
   if(k>5)stroke(point(t,.4f),dd,slate,.0081f*m,opacity*.67f);
  }
  curve(point(.04f,0),point(.38f,-.031f),point(.68f,-.064f),point(.93f,-.024f),border,.0088f*m,opacity*.79f);
 };
 float far=(across.z*cam.ca-across.x*cam.sa)*cam.cd-across.y*cam.sd>0?1:-1;
 wing(far);
 for(float sign:{-1.f,1.f}){
  polygon({coord(-.063f,0,sign*.031f),coord(-.273f,.017f,sign*.075f),coord(-.151f,-.011f,0)},white,opacity);
  stroke(coord(-.119f,.004f,sign*.028f),coord(-.266f,.02f,sign*.071f),slate,m*.011f,opacity);
 }
 P head=coord(.134f,.023f,0),tail=coord(-.159f,.01f,0);
 float ang=atan2f(head.y-tail.y,head.x-tail.x);
 oval(center,.157f*m,.049f*m,ang,slate,opacity);
 oval(center+P{0,-.01f*m},.142f*m,.043f*m,ang,white,opacity);
 oval(head,.061f*m,.042f*m,ang,cream,opacity);
 oval(head+P{0,-.014f*m},.055f*m,.033f*m,ang,dark,opacity);
 polygon({coord(.163f,.031f,-.013f),coord(.268f,.008f-.078f*dip,0),coord(.163f,.001f,.018f)},rgb(0xf89426),opacity);
 wing(-far);
}
void wings(){
 if(T<72.75f||T>89.78f)return;
 for(int i:{2,1,0})drawTern(i);
}
