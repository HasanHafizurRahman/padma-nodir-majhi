#include "sky.h"
float lightPower;
P impact;
const float splashT=19.375f;
// Project a regular set of lines along the camera frustum. Fill the nearest
// segments first, so the back slopes behind a breaking wave disappear.
vector<float> projectedField;
const int stepX=3;
void displacement(){
 int N=(W+stepX-1)/stepX+1;
 projectedField.resize(N*H);
 for(int ix=0;ix<N;ix++){
  float u=(ix*stepX-W*.5f)/cam.f;
  int top=H-1;
  float py=H+800*U,h0=0;
  for(int j=H+int(420*U);j>max(-int(390*U),int(cam.hor)+1);j-=2){
   float yr=(j-cam.cy)/cam.f,n=cam.cd-yr*cam.sd;
   float zd=max(.0001f,cam.sd+yr*cam.cd),z0=cam.h/zd;
   if(z0>=160.f)break;
   float x=cam.cx+(cam.ca*u-cam.sa*n)*z0,z=cam.cz+(cam.ca*n+cam.sa*u)*z0;
   float d=max(abs(x-boat.root.x)*1.12f,z);
   float h=channel(x,z).y;
   if(d>19.f)h=mix(h,bigW.get(x,z).y*force+swell.get(x,z).y*(.72f*chop(T)),S(19,34,d));
   h*=S(98,44,z0);
   float y=cam.cy+cam.f*(yr*z0-h*cam.cd)/(z0-h*cam.sd);
   if(y<py&&top>=y){
    float di=(h0-h)/(py-y+.00001f);
    for(;top>=y&&top>=0;--top)projectedField[top*N+ix]=h+(top-y)*di;
   }
   py=y;h0=h;
   if(top<0)break;
  }
  for(;top>=0;--top)projectedField[top*N+ix]=0;
 }
}
#include "squallWater.h"
void river(){
 if(T>=29){roughRiver();return;}
 const float m=boat.scl,slope=boat.tilt;
 const float sx=boat.center.x,sy=boat.center.y;
 const float wl=chop(T);
 const float dt=T-splashT;
 const V cold={177,213,232},warm={255,135,33};
 float mu=(cam.mx-.5f*W)/cam.f,alt=(cam.hor-cam.my)/cam.f;
 float ca=cam.ca,sa=cam.sa;
 vector<V> env(W),behind(W);
 if(cam.sky)for(int i=0;i<W;i++){
  env[i]=rgb(film.at(i,int(cam.hor-19*U)));
  behind[i]=rgb(film.at(i,int(cam.hor-84*U)));
 }
 // Trace the moving river under a tilted frustum. Limit the intersection
 // offset near grazing incidence, where small facets merge within one pixel.
 for(int j=cam.sky?int(cam.hor)+int(2*U):0;j<H;j++){
  float yr=(j-cam.cy)/cam.f,n=cam.cd-yr*cam.sd;
  float zd=max(.002f,cam.sd+yr*cam.cd),z0=cam.h/zd;
  float v=zd/max(n,.34f);
  float high=S(.172f,.54f,zd),lid=S(.13,.79,zd);
  float near=S(110,12,z0);
  float far=sat(.006f/v);float resolved=.29f+.71f*S(.001,.094,v);
  for(int i=0;i<W;i++){
   float u=(i-.5f*W)/cam.f;
   float dirx=ca*u-sa*n,dirz=ca*n+sa*u;
   float x=cam.cx+dirx*z0,z=cam.cz+dirz*z0;
   float dx=(i-sx)/m;
   float dy=(j-sy)/m-dx*clamp(slope,-1.83f,1.83f);
   if(T>=30)dy=(j-sy)/m-clamp(dx*slope,-1.66f,1.66f);
   float gustfront=S(-.57f,.22f,(T-7)-float(i)/W*1.44f-.31f*j/H);
   if(T<=7)gustfront=0;
   float off;
   if(T<30)off=-swell.get(x,z).y*wl/(zd+.065f);
   else{
    int k=j*((W+stepX-1)/stepX+1)+i/stepX;
    float h=mix(projectedField[k],projectedField[k+1],float(i%stepX)/stepX);
    off=-h/zd;
   }
   x+=dirx*off;z+=dirz*off;
   V A=T<30?swell.get(x,z)*wl:channel(x,z);
   V B=fineW.get(x,z);
   float ripples=(.28f+.26f*gustfront+.23f*wind+.49f*force)*(.6f+.40f*near);
   V w=(A+B*(ripples*resolved))*sqrtf(resolved);
   if(dt>0&&dt<2.08f&&abs(i-impact.x)<2.2f*m&&abs(j-impact.y)<2.2f*m){
    float a=(i-impact.x)/m-.09f*dt,b=(j-impact.y)/(m*max(.177f,cam.sd));
    float r=sqrtf(a*a+b*b)+.003f;
    float ring=(r-.96f*dt+.025f*n2(x*4,z*3));
    float q=.151f*cosf(42*ring)*bell(6*ring)*(1-S(.1,1.85,dt));
    w.x+=a*q/r;w.z-=b*q/r;
   }
   float nx=w.x*ca+w.z*sa, nzr=w.z*ca-w.x*sa;
   float facing=v+nzr+nx*u;
   float rv=v+2*nzr+2*nx*u;
   float ru=u-2*nx*(v+nzr);
   float fresnel=1-sat(abs(facing)*1.42f);
   float mdx=ru-mu;
   float shine=bell(mdx*5.8f);
   float sh=bell((rv-alt)*8.3f);
   float raised=1/(1+sq(8*rv));
   float occl=S(-.037,.045,rv);
   V c=V{5,14,24}+V{19,38,56}*(raised*.71f+.23f);
   float scud=1-.31f*gustfront;
   V sheen=(V{41,61,80}+cold*(.48f*shine*sh*moon))*(raised*.81f+.19f);
   c+=sheen*(fresnel*occl*scud*(1-.36f*dark));
   if(cam.sky)c=mix(c,env[i]*.77f,bell(rv*36)*.66f*(1-.2f*wind));
   if(cam.sky)c=mix(c,behind[i]*.68f,bell((rv-.029f)*47)*.29f);
   c=c*(.65f+.35f*occl);
   float lobe=bell(mdx*36)*bell((rv-alt)*17);
   float glint=bell(mdx*75)*bell((rv-alt)*46);
   c+=cold*((glint*2.71f+lobe*.59f)*moon*(.78f+.22f*near)*(.69f+.31f*fresnel));
   c+=V{35,47,59}*(.22f*near*(1+wind)*bell((rv-.084f)*12)*sat(nzr*13));
   c+=V{17,25,31}*(max(0.f,w.y*8)*wind);
   c=mix(c,V{65,97,121}*(1-.38f*dark),far*.42f);
   if(cam.sky&&v<.09f){
    float close=1-S(.0001,.073,v);
    float curtain=squall(1920.f*i/W,(cam.hor-j)/U,T);
    float estuary=1-S(.0001,.026,v);
    V band=mix(env[clamp(int(i+nx*480),0,W-1)]*.77f,V{39,61,84},curtain);
    c=mix(c,band,estuary*.78f+.06f*close);
    c+=V{26,34,42}*(close*.32f);
   }
   c+=V{23,34,42}*(bell(u*3)*dark*bell((v-.087f)*12)*(.36f+.64f*occl));
   if(cam.sky&&shot!=0&&j<cam.hor+12*U){
    u32 land=shore.at(i,clamp(int(j+H*.45f-cam.hor),0,H-1));
    float opacity=(land>>24)/255.f;
    if(opacity>0){
     float curtain=squall(1920.f*i/W,0,T);
     c=mix(c,mix(V{12,28,41},V{43,69,89},curtain),opacity);
    }
    for(P l:lights){
     float d=(i-l.x)/U-59*nx;
     if(abs(d)<6)c+=warm*(.39f*bell(d*.56f)*bell((rv-.005f)*49)*(1-S(22.56f+6.4f*l.x/W,23.2f+6.4f*l.x/W,T)));
    }
   }
   // Scattered skylight and a narrow specular column for the overhead passes.
   float gr = min(1.f,1.4f*lid+.2f)*(.25f+.75f*S(.035,.23,v));
   float hh=nx*.45f+nzr*.89f;
   float signedN=hh/(.046f+.076f*wl+.27f*force);
   float skyGap=bell((u+.09f+(T<12?-.08f:.08f)*sa+nx*.59f)*4.2f);
   float caust=bell((signedN-.63f)*2.f)*(.36f+.64f*skyGap);
   float flake=bell((signedN-.70f)*4.f)*bell((u+.093f+nx*.91f)*18);
   float bright=1-.36f*dark;
   float tint=1+.2f*n2(.276f*x-.28f*T,.237f*z+T*.24f);
   float highFace=sat((w.y+.13f*force)*2.61f);
   V overhead=V{11,24,36}+V{34,57,81}*(bright*tint*(.61f+.42f*skyGap+.47f*signedN/sqrtf(1+signedN*signedN)));
   overhead+=V{109,146,175}*(bright*(.31f*caust+.72f*flake+.23f*highFace));
   float lane=bell((u+nx*1.6f-mu)*19);
   overhead+=V{139,179,195}*(lane*moon*(.24f+1.01f*caust)*(.61f+.39f*tint));
   c=mix(c,overhead,gr);
   if(T<=30&&cam.sky){
    float sl=bell((u-mu+nx*.76f)*10.3f);
    float reflection=sl*(.47f+.51f*sh)+.43f*bell((u-mu)*7);
    c+=V{42,61,76}*(reflection*moon*(.33f+.58f*sat(rv*6)));
   }
   if(force>0){
     float longSlope=nzr+.26f*nx;
     float edge=S(-.12,.39,longSlope);
     float height=S(-.28,.55,A.y);
     V ridge=mix(V{5,17,33},V{25,76,94},height*.52f+edge*.48f);
     ridge+=V{33,61,66}*(edge*height);
     float threshold=.296f-.066f*force;
     float head=S(threshold,.68,A.y+.168f*hh)*(.55f+.45f*S(-.21,.37,hh));
     float comb=n2(x*2.9f+T*.51f,z*4+T*6)+.67f*n2(x*11,z*15+T*12)+.38f*n2(x*36+T*5,z*41+T*18);
     float lace=S(-.14,.73,comb+.43f*head);
     float spray=force*S(.23,.59,hh)*lace*S(-.12,.55,A.y);
     float opaque=sat((head*(.24f+.71f*lace)+.4f*spray)*(.79f+.21f*high));
     c=mix(c,ridge,(.49f+.14f*force)*S(0,.41,force));
     c+=V{23,39,55}*(force*(edge*edge+.62f*flake));
     c+=V{23,49,42}*(force*height*sat(.51f+.46f*comb));
     c=mix(c,V{180,217,228}+V{33,28,19}*comb,opaque);
     c+=V{68,91,111}*((.17f+.38f*force)*S(21,85,z0));
     c=c*(1-.14f*force);
     c+=V{125,157,189}*(bolt*(.12f+skyGap*(.41f+.96f*caust)+.54f*flake));
   }
   if(cam.sky && v<.14f){
    float haze=(1-S(.003f,.142f,v))*.88f;
    V mist=V{44,73,98}*(1-.34f*dark)+V{49,70,84}*(moon*bell((u-mu)*5.7f));
    mist+=V{65,84,85}*(moon*bell((u-mu)*17.f));
    mist+=V{86,124,160}*bolt;
    if(T>=38.f)mist=mix(mist,env[i]*.98f+V{46,74,93}*.025f,S(.057f,.0f,v));
    c=mix(c,mist,haze);
   }
   if(abs(dx)<4&&dy>-.97f){
    // Broken planar bounce, using the same projected hull and actor as the main pass
    float k=dy+(.7f+1.25f*dy)*nzr*3.72f+w.y;
    int tx=i+nx*m*(.72f+2*dy);
    int ty=sy+m*(dx*slope-k);
    float shadow=bell(dx*.45f)*bell(dy*(3.21f-1.59f*cam.sd));
    c=c*(1-.71f*shadow);
    if(cam.sd<.56f&&tx>=0&&tx<W&&ty>=0&&ty<H&&dy>-.075f){
     u32 b=props.at(tx,ty);
     c=over(c,b,.95f*(1-S(.04,1.6,dy))*(.95f-.28f*wind)*S(-.085,.017,dy));
    }
    float lx=(i-boat.lamp.x)/m;
    float yy=T>=30?(j-boat.lamp.y)/m-.33f:dy-.06f;
    float rap=(1+boat.load*.49f)*max(.47f,cam.cd);
    float lambda=yy/rap;
    float deflect=lx-nx*(1.62f+3.1f*yy);
    float refl=(lambda-.625f+nzr*(7.7f+4.1f*lambda));
    float trans=S(-.09,.26,(T>=30?yy:dy))*lightPower*(1-S(1,2.7,dy));
    float l=bell(deflect/(.107f+.067f*abs(yy)))*bell(refl*1.84f);
    float l2=bell(deflect/(.245f+.083f*abs(yy)))*bell(refl*.83f);
    c+=V{219,84,13}*((l*1.64f+l2*.61f)*trans);
    c+=V{66,122,83}*(l*l*trans);
    c+=V{81,32,4}*(bell(lx*2.4f)*bell(yy*.92f)*trans);
   }
   if(T<30){
     float g=1-S(20.6,26.25,T);
     float lum=(.25f*c.x+.57f*c.y+.18f*c.z);
     V night=c*V{.324f,.326f,.40f}+V{2,2,10};
     night+=V{57,79,102}*S(112,215,lum);
     if(cam.sky){
       float ds=(u-mu);
       float gleam=bell((ds+nx*.38f)*15)*bell((rv-.105f)*7.3f);
       float dots=bell((ds+nx*1.13f)*61)*bell((rv-.114f)*22);
       night+=V{52,64,86}*(gleam*.82f+1.48f*dots);
       night+=V{28,24,45}*(bell((rv-.19f)*27)*moon*.49f);
       night=night*.86f;
       float lit=bell((u-mu)*6.35f);
       night+=V{12,21,26}*(lit*bell((v-.085f)*6.8f)+.31f*bell((v-.24f)*4));
       if(v<.022f){
        for(P p:lights){
          float d=(i-p.x)/U-108*nx;
          if(abs(d)<7)night+=V{221,125,43}*(.82f*bell(d*.56f)*bell((rv-.006f)*50));
        }
       }
       float dust=bell((v-.008f)*64.f);
       if(v<.086f)night=mix(night,V{36,49,85}+V{18,20,26}*fb(i*.003f/U-.058f*T,v*46,3),.69f*dust);
     }else{
       night=night*V{.76f,.86f,.94f};
       float pooled=bell((u+.123f+.64f*nx)*5.93f);
       float facet=bell((signedN-.62f)*2.73f);
       night+=V{29,57,77}*(pooled*(.26f+.76f*facet)*(.94f+.17f*tint));
       night+=V{44,74,109}*(.71f*bell((u+.066f+nx*.64f)*28)*facet);
       night+=V{7,9,18}*(.55f+ .41f*n2(x*.7f,z*.8f));
     }
     if(abs(dx)<3.3f){
      float lx=(i-boat.lamp.x)/m;
      float rel=dy-.036f;
      float mirror=bell((lx-nx*(1.4f+3.6f*rel))*6)*bell((rel-.54f+6.2f*nzr)*1.92f);
      night+=V{234,67,4}*(lightPower*mirror*S(-.1,.18,rel)*(1-S(.08,.5,cam.sd)));
      night+=V{93,38,7}*(bell(lx*2.7f)*bell((j-boat.lamp.y)/m-.38f));
     }
     if(abs(dx)<3.64f&&abs(dy)<2.4f){
       float tx=(x-boat.root.x)*cosf(boat.yaw)+(z-boat.root.z)*sinf(boat.yaw);
       float ty=(z-boat.root.z)*cosf(boat.yaw)-(x-boat.root.x)*sinf(boat.yaw);
       float side=abs(ty)-.51f*(1-sq(tx*.42f));
       float wave=side-.23f*sat(.62f-.35f*tx)+.046f*n2(tx*4+T,ty*6);
       float turn= (.58f+.37f*sinf(4.1f*tx-3.4f*T+ty*8)+.34f*n2(tx*19,ty*43+T*4));
       float band=bell((wave+.037f)*20)+.53f*bell((wave-.138f)*26);
       night+=V{61,103,128}*(turn*band*S(3.f,1.87f,abs(tx))*(.52f+.39f*wind));
       float b=bell((ty+.487f)*5)*bell((tx+.48f)*1.46f);
       night+=V{59,27,4}*(b*(1+.24f*turn));
     }
     // A slanting band of wind shadows the silver column and reaches the hull.
     float first=shot==1?S(9.66f,10.53f,T):shot==2?S(17.89f,21.96f,T):0.f;
     if(first>0){
       float line=shot==1?(x-axis(T))+.47f*z+11.27f-5.81f*(T-10):(x-axis(T))-.554f*z+7.19f-3.05f*(T-17.9f);
       float windward=S(1.52f,-2.03f,line+1.3f*n2(x*.83f,z*.72f+T*.57f));
       float patch=windward*first;
       night=night*V{1-.203f*patch,1-.31f*patch,1-.383f*patch}+V{4,8,12}*patch;
       night+=V{11,16,21}*(first*bell((line-.65f)*.93f)*S(-.18f,.21f,nx));
     }
     if(shot==0){
      float shade=S(3.88f,5.67f,T)*S(.23f,-.17f,u-mu-.44f*(T-4.55f));
      night=night*V{1.f-.64f*shade,1.f-.53f*shade,1.f-.42f*shade};
     }
     c=mix(c,night,g);
   }
   film.at(i,j)=pack(c);
  }
 }
}
void composite(){
 float m=boat.scl;
 for(int j=max(0,int(boat.center.y-4.5f*m));j<min(H,int(boat.center.y+6.2f*m));j++)
  for(int i=max(0,int(boat.center.x-6.2f*m));i<min(W,int(boat.center.x+6.2f*m));i++){
   u32 b=props.at(i,j);if(!b)continue;
   float x=(i-boat.center.x)/m,y=(j-boat.center.y)/m-x*boat.tilt;
   float wl=.033f+.047f*(1-sq(x/2.4f))+.011f*sinf(x*16+6*T)-swell.get(boat.root.x+x,boat.root.z-.51f+x*boat.yaw).y*chop(T);
   wl+=cam.sd*.445f*sat(1-sq(x/2.41f))+.025f;
   float a=1-S(wl-.018,wl+.012,y);
   if(T>=29 || cam.sd>.48 || (T>17.39&&T<20.05&&x>1.1f)|| (y<.03f+cam.sd*.68f&&x>1.025f)) a=1;
   if(abs(x)>2.46||T>splashT-.02f&&T<splashT+.52f&&x>1.61f)a=1;
   if(T>=29&&T<57.18f&&abs(x)<2.45f&&abs(boat.tilt)<1.f){
    float sampleZ=boat.root.z-.51f+x*boat.yaw;
    float wline=.506f*cam.sd*sat(1-sq(x/2.44f))+.111f-clamp(channel(boat.root.x+x,sampleZ).y-boat.root.y-x*boat.pitch,-.29f,.25f)*cam.cd;
    if(y<.92f)a=1-.84f*S(wline-.04f,wline+.049f,y)*S(.92,.73,y);
   }
   auto &q=film.at(i,j);
   q=pack(over(rgb(q),b,a));
  }
 P l=boat.lamp;
 glow(film,l,m*1.37f,m*1.23f,V{92,38,8}*lightPower,13);
 glow(film,l,m*.48f,m*.54f,V{170,80,16}*lightPower,12);
 glow(film,l,m*.139f,m*.16f,V{150,150,83}*lightPower,2);
}
void initAll(){
 Rnd r{18847};for(auto& a:nz)for(auto& b:a)b=r(-1,1);
 seaInit();film.init(W,H);shore.init(W,H);props.init(W,H);fg.init(W,H);
}
void prep(int f){
 frame=f;T=playtime(f);
 dark=.30f*S(7,10,T)+.70f*S(10,22,T);
 moon=1-.38f*S(7,9,T)-.62f*S(9,16,T);wind=gust(T);
 lightPower=1+.046f*sinf(T*13)+.027f*sinf(T*27)+.036f*n2(T*9,7);
 force=heave(T);wet=S(37.97,45.54,T);bolt=electric(T);
 int old=shot;swell.update(T);lightPower*=lamplight(T);if(T>=29)bigW.update(T);if(T>=29&&T<AFTERMATH_T){crossW.update(T);cam.setup(T);surf.update();}
 cam.setup(T);
 if(cam.sky&&(old!=shot||lights.empty()))bank();
 fineW.update(T);
 boat.setup();props.clear();pen=props.c;
}
void raw(Buf &b){
 fwrite(b.p.data(),4,b.w*b.h,stdout);
}
