// A school forming a broken double spiral. All tracks are projected into the same
// river plane. The shaft of morning light remains above the drifting wood.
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
   float X=x*.167f,Z=z*.21f;
   float n=fb(X*1.03f+45,Z+.2f*t,4);
   float r=sqrtf(X*X+Z*Z)+.001f;
   float phase=1.38f*r+.166f*t+.31f*n;
   float c=cosf(phase),s=sinf(phase),a=X*c+Z*s,b=Z*c-X*s;
   float f=fb(3.01f*a+.58f*n,5.18f*b-.1f*t,4);
   float curl=b+.247f*f+.108f*n-.13f*sinf(4.49f*a+.61f*t);
   float v=fb(a*4.46f+42.7f,curl*13.07f+.34f*f+.081f*t,5);
   float thread=bell(curl*3.55f);
   float gap=bell((r-1.59f-.28f*n)*.709f);
   float arm=(.21f+.47f*thread+.35f*bell((curl+.18f)*5.58f)+.23f*bell((curl-.29f)*6.09f));
   float fleck=bell((curl-.32f*v)*8.16f)+.41f*bell((curl+.25f-.18f*v)*10.33f);
   float pool=S(.18f,.622f,r)*S(4.99f,2.51f,r);
   float gain=gap*(.71f+.34f*v+.61f*f+.29f*n)*pool;
   float channel=bell((r-1.76f-.41f*n)*.78f)*(.661f+.53f*f+.43f*v);
   V foam=V{10,48,48}*(channel*pool)+V{12,87,92}*(arm*gain);
   foam+=V{63,132,136}*(fleck*gain*(.45f+.48f*f+.71f*v));
   foam+=V{94,142,178}*(gain*(.18f+.56f*fleck)*S(-.42f,.64f,a+v));
   foam+=V{7,26,48}*(.21f+.53f*n);
   field[j*w+i]=foam;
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
    float unit=(.13f*deck+.647f*reveal)*(1-.64f*line);
    V blue=c*V{.14f,.235f,.417f}+V{0,7,24};
    V base=mix(c,blue,unit);
    base+=haze*(reveal*(.82f+.45f*S(59,157,c.y)));
    base+=V{8,18,18}*(deck*bell((c.y-98)*.022f));
    q=pack(base);
  }
 }
 if(t<-.31f)return;
 // Scales catch the light in sequence. They form narrow streamers and more distant speckle.
 pen=film.c;cairo_surface_mark_dirty(film.surf);
 Rnd r{774733};
 float emergence=S(79.4f,82.1f,T);
 for(int i=0;i<5900;i++){
   int arm=i%2;
   float shift=r(.48f,1.4f),toss=r(-1,1),distr=r(-1,1);
   float radius=(i<3700?r(2.49f,18.78f):r(2.45f,34.f));
   float orbit=arm*pi+radius*.231f+.166f*t;
   float offset=i<3700?toss*.29f+.32f*distr*distr*distr:r(0,tau);
   float phase=orbit+offset+.25f*sinf(1.02f*orbit+.462f*radius+.64f*t)*shift+.072f*t*shift;
   float light=r(),amp=r(.04f,1.02f),flutter=r(1.2f,4.4f),noise=r(0,tau);
   float a=phase+.24f*sinf(.41f*radius+.29f*t);
   float x=cosf(a)*radius,z=.839f*sinf(a)*radius;
   float size=r(.072f,.179f),wave=r(.045f,.19f),vel=r(8,19);
   float visibility=S(2.07f,4.1f,radius)*S(5.45f+21.67f*reveal,2.54f+18.32f*reveal,radius);
   float p=visibility*emergence;
   if(p<=.005f)continue;
   V pos=boat.root+V{x,0,z},front=V{-sinf(a),0,cosf(a)*.839f}.unit();
   P center=pv(pos);
   if(center.x<-29||center.x>W+29||center.y<-29||center.y>H+29)continue;
   float sparkle=sq(.5f+.5f*sinf(t*flutter+noise));
   V tint=mix(V{88,162,198},V{214,228,244},amp);
   if((arm&&light>.55f)||light>.86f)tint=V{168,204,228};
   if(i%3==1&&i<3700){
     P dir=pv(pos+front*size)-center;
     P side=dir.normal()*size*m;
     float wag=wave*sinf(t*vel+noise);
     P tip=center+dir,rear=center-dir*.89f+side*wag;
     float brightness=p*(.54f+.46f*sqrtf(sparkle))*(.52f+.48f*amp);
     curve(tip,center+side*.23f,center-side*.15f,rear,tint,max(1.1f*U,size*m*.255f),brightness);
     polygon({rear,rear-dir*.58f+side*.29f,rear-dir*.48f,rear-dir*.58f-side*.29f},tint,brightness);
     stroke(tip,center+side*.116f,V{255,250,219},max(.64f*U,size*m*.11f),brightness);
   }
   if(light<.31f)continue;
   float fire=(.09f+.84f*sparkle)*amp*p;
   float dot=(.94f+3.8f*sq(sq(light)))*U;
   if(fire>.12f){
    glow(film,center,dot,dot,tint*fire,1);
    if(light>.66f)glow(film,center,4.19f*dot,3.73f*dot,tint*(.34f*fire),7);
   }
 }
 film.flush();
}
