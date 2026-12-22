// Phase 6B: Organic, irregular moonlit fish pods drifting beneath the surface around the overturned hull.
// Replaces the artificial double-spiral galaxy symmetry with natural river schooling and calm dark channels.
void silverTurn(){
 float t=T-AFTER_SHOT_T;
 float m=boat.scl;
 float reveal=S(AFTER_SHOT_T,82.8f,T),deck=S(AFTER_SHOT_T,81.4f,T);
 if(T<=AFTER_SHOT_T)return;
 int w=W/4+2,h=H/4+2;
 vector<V> field(w*h);
 for(int j=0;j<h;j++){
  float yr=(4*j-cam.cy)/cam.f,look=cam.cd-yr*cam.sd,dist=cam.h/max(.018f,cam.sd+yr*cam.cd);
  for(int i=0;i<w;i++){
   float u=(4*i-.5f*W)/cam.f;
   float x=cam.cx-boat.root.x+(cam.ca*u-cam.sa*look)*dist;
   float z=cam.cz-boat.root.z+(cam.ca*look+cam.sa*u)*dist;
   float X=x*.14f,Z=z*.17f;
   // Soft broken underwater current shimmer with organic voids (no spiral arms).
   float n=fb(X*.95f+45,Z+.12f*t,4);
   float f=fb(X*2.1f+.65f*n,Z*2.4f-.08f*t,4);
   float v=fb(X*4.3f+18.f,Z*4.7f+.42f*f+.06f*t,4);
   float r=sqrtf(X*X+Z*Z)+.001f;
   float patch=S(-.05f,.62f,n+.45f*f-.18f)*S(.22f,.70f,r)*S(4.6f,2.1f,r);
   float glint=sat(patch*(.32f+.55f*v));
   V haze=V{4,20,38}*(patch*.48f)+V{18,52,78}*(glint*.68f)+V{48,88,118}*(sq(glint)*.45f);
   field[j*w+i]=haze;
  }
 }
 for(int j=0;j<H;j++){
  float b=(j%4)*.25f;
  for(int i=0;i<W;i++){
    int k=j/4*w+i/4;
    V haze=mix(mix(field[k],field[k+w],b),mix(field[k+1],field[k+w+1],b),(i%4)*.25f);
    auto &q=film.at(i,j);
    V c=rgb(q);
    float line=S(148,234,c.x);
    float unit=(.12f*deck+.52f*reveal)*(1-.64f*line);
    V blue=c*V{.18f,.26f,.44f}+V{0,5,18};
    V base=mix(c,blue,unit);
    base+=haze*(reveal*(.72f+.38f*S(59,157,c.y)));
    q=pack(base);
  }
 }
 if(t<-.15f)return;
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 Rnd r{774733};
 float emergence=S(79.35f,81.9f,T);
 // Four asymmetric, irregular natural pods meandering gently around the boat and disappearance side.
 const float px[4]={-3.2f, 2.8f, 0.4f, 4.9f};
 const float pz[4]={-2.6f, -3.4f, 2.9f, 1.4f};
 const float vx[4]={.34f, -.28f, .22f, -.31f};
 const float vz[4]={.12f, .21f, -.18f, -.14f};
 const float sx[4]={2.8f, 3.3f, 2.6f, 3.9f};
 const float sz[4]={1.4f, 1.6f, 1.2f, 1.9f};
 const float heading[4]={.32f, 2.48f, -.65f, 3.55f};
 for(int i=0;i<2400;i++){
   int pod=(i<1650)?(i%4):((i*3)%4);
   float rad=i<1650?sqrtf(r(0.f,1.f)):1.f+r(0.f,2.6f);
   float ang=r(0,tau);
   float lx=cosf(ang)*rad*sx[pod],lz=sinf(ang)*rad*sz[pod];
   float ch=cosf(heading[pod]),sh=sinf(heading[pod]);
   // Gentle domain-warped schooling meander.
   float cx=px[pod]+vx[pod]*t+.42f*sinf(t*.48f+pod*1.7f);
   float cz=pz[pod]+vz[pod]*t+.36f*cosf(t*.42f+pod*2.3f);
   float x=cx+lx*ch-lz*sh;
   float z=cz+lx*sh+lz*ch;
   float dist=sqrtf(x*x+z*z);
   float visibility=S(1.85f,3.35f,dist)*S(13.5f,4.5f,dist);
   float p=visibility*emergence*(i<1650?.88f:.45f);
   float light=r(),amp=r(.08f,1.f),flutter=r(1.1f,4.1f),noise=r(0,tau);
   float size=r(.072f,.165f),wave=r(.05f,.18f),vel=r(8,18);
   if(p<=.01f)continue;
   float sway=.28f*sinf(.9f*t+noise*.5f);
   float dirAng=heading[pod]+sway;
   V pos=boat.root+V{x,0,z},front=V{cosf(dirAng),0,sinf(dirAng)};
   P center=pv(pos);
   if(center.x<-29||center.x>W+29||center.y<-29||center.y>H+29)continue;
   float sparkle=sq(.5f+.5f*sinf(t*flutter+noise));
   // Cool moonlit silver/slate tones only — the lone amber-tailed fish remains visually unique.
   V tint=mix(V{76,138,176},V{206,224,242},amp);
   if(light>.78f)tint=V{164,198,226};
   if(i%3==1&&i<1650){
     P dir=pv(pos+front*size)-center;
     P side=dir.normal()*size*m;
     float wag=wave*sinf(t*vel+noise);
     P tip=center+dir,rear=center-dir*.88f+side*wag;
     float brightness=p*(.46f+.48f*sqrtf(sparkle))*(.48f+.50f*amp);
     curve(tip,center+side*.23f,center-side*.15f,rear,tint,max(1.05f*U,size*m*.24f),brightness);
     polygon({rear,rear-dir*.56f+side*.28f,rear-dir*.46f,rear-dir*.56f-side*.28f},tint,brightness);
     stroke(tip,center+side*.11f,V{226,238,250},max(.6f*U,size*m*.10f),brightness);
   }
   if(light<.42f)continue;
   float fire=(.08f+.72f*sparkle)*amp*p;
   float dot=(.9f+3.0f*sq(sq(light)))*U;
   if(fire>.12f){
    glow(film,center,dot,dot,tint*fire,1.2f);
    if(light>.74f)glow(film,center,3.6f*dot,3.2f*dot,tint*(.28f*fire),7);
   }
 }
 film.flush();
}
