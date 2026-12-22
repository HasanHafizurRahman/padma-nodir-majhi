#include "tide.h"
extern "C"{
typedef void Ctx;
void *cairo_image_surface_create_for_data(unsigned char*,int,int,int,int);
void cairo_surface_destroy(void*);void cairo_surface_flush(void*);void cairo_surface_mark_dirty(void*);
Ctx* cairo_create(void*); void cairo_destroy(Ctx*);
void cairo_set_line_cap(Ctx*,int);void cairo_set_line_join(Ctx*,int); void cairo_set_line_width(Ctx*,double);
void cairo_set_source_rgba(Ctx*,double,double,double,double);void cairo_move_to(Ctx*,double,double);
void cairo_line_to(Ctx*,double,double);void cairo_curve_to(Ctx*,double,double,double,double,double,double);
void cairo_close_path(Ctx*); void cairo_stroke(Ctx*);void cairo_fill(Ctx*);void cairo_new_path(Ctx*);
void cairo_arc(Ctx*,double,double,double,double,double);void cairo_save(Ctx*);void cairo_restore(Ctx*);
void cairo_scale(Ctx*,double,double);void cairo_translate(Ctx*,double,double);void cairo_rotate(Ctx*,double);
}
struct P{
 float x=0,y=0;
 P operator+(P b)const{return {x+b.x,y+b.y};}
 P operator-(P b)const{return {x-b.x,y-b.y};}
 P operator*(float s)const{return {x*s,y*s};}
 P normal(){float f=1/sqrtf(.0000001f+x*x+y*y);return {-y*f,x*f};}
};
inline V rgb(int c){return {float(c>>16&255),float(c>>8&255),float(c&255)};}
inline int pack(V c){return 0xff000000|((int)clamp(c.x,0.f,255.f)<<16)|((int)clamp(c.y,0.f,255.f)<<8)|(int)clamp(c.z,0.f,255.f);}
int W,H,frame,shot;bool vert,block;float T,U;
struct Buf{
 vector<u32> p;void* surf=0;Ctx* c;int w,h;
 void init(int a,int b){
  w=a;h=b;p.resize(w*h);
  surf=cairo_image_surface_create_for_data((unsigned char*)p.data(),0,w,h,4*w);
  c=cairo_create(surf);cairo_set_line_cap(c,1);cairo_set_line_join(c,1);
 }
 void clear(){fill(p.begin(),p.end(),0);cairo_surface_mark_dirty(surf);}
 void flush(){cairo_surface_flush(surf);}
 u32& at(int x,int y){return p[y*w+x];}
 void blur(int r,int count=2){
  if(!r)return;
  flush();vector<u32> tmp(w*h);
  for(int z=0;z<count;z++)for(int dir=0;dir<2;dir++){
   int n=dir?h:w,m=dir?w:h;
   for(int j=0;j<m;j++){
    int a=0,b=0,d=0,e=0;
    auto add=[&](int i,int s){u32 q=p[j*n+clamp(i,0,n-1)];a+=s*(q&255);b+=s*((q>>8)&255);d+=s*((q>>16)&255);e+=s*(q>>24);};
    for(int i=-r;i<=r;i++)add(i,1);
    int k=2*r+1;
    for(int i=0;i<n;i++){
     tmp[i*m+j]=((a+r)/k)|((b+r)/k<<8)|((d+r)/k<<16)|(u32((e+r)/k)<<24);
     add(i-r,-1);add(i+r+1,1);
    }
   }
   p.swap(tmp);
  }
  cairo_surface_mark_dirty(surf);
 }
};
Buf film,shore,props,fg;
Ctx* pen;
void ink(V v,float a=1){cairo_set_source_rgba(pen,v.x/255,v.y/255,v.z/255,a);}
void moveP(P p){cairo_move_to(pen,p.x,p.y);}
void lineP(P p){cairo_line_to(pen,p.x,p.y);}
void bend(P a,P b,P c){cairo_curve_to(pen,a.x,a.y,b.x,b.y,c.x,c.y);}
void fillP(V c,float a=1){ink(c,a);cairo_fill(pen);}
void endP(V c,float width,float al=1){ink(c,al);cairo_set_line_width(pen,max(.01f,width));cairo_stroke(pen);}
void stroke(P a,P b,V c,float w,float al=1){moveP(a);lineP(b);endP(c,w,al);}
void curve(P a,P b,P c,P d,V col,float w,float al=1){moveP(a);bend(b,c,d);endP(col,w,al);}
void polygon(initializer_list<P> pts,V c,float a=1){auto i=pts.begin();moveP(*i++);while(i!=pts.end())lineP(*i++);fillP(c,a);}
void oval(P p,float a,float b,float ang,V c,float al=1){
 if(a<=0||b<=0)return;
 cairo_save(pen);cairo_translate(pen,p.x,p.y);cairo_rotate(pen,ang);cairo_scale(pen,a,b);cairo_arc(pen,0,0,1,0,tau);cairo_restore(pen);fillP(c,al);
}
inline V over(V c,u32 q,float w=1){return c*(1-w*(q>>24)/255.f)+rgb(q)*w;}
void glow(Buf &b,P p,float rx,float ry,V c,float tight=1){
 for(int j=max(0,int(p.y-ry));j<=min(b.h-1,int(p.y+ry));j++)
  for(int i=max(0,int(p.x-rx));i<=min(b.w-1,int(p.x+rx));i++){
   float d=sq((i-p.x)/rx)+sq((j-p.y)/ry);
   if(d<1){auto& a=b.at(i,j);a=pack(rgb(a)+c*(sq(1-d)/(1+tight*d)));}
  }
}
float nz[512][512];
float n2(float x,float y){
 int i=floorf(x),j=floorf(y);float a=x-i,b=y-j;
 a=a*a*(3-2*a);b=b*b*(3-2*b);
 return mix(mix(nz[j&511][i&511],nz[j&511][(i+1)&511],a),mix(nz[(j+1)&511][i&511],nz[(j+1)&511][(i+1)&511],a),b);
}
float fb(float x,float y,int oct=6){
 float h=0,k=.55;
 for(int i=0;i<oct;i++){h+=k*n2(x,y);float u=x*1.73f+y*1.21f;y=y*1.73f-x*1.21f+43;x=u+21;k*=.51f;}
 return h;
}
#include "aerial.h"
#include "weather.h"
struct Boat{
 V root;float pitch,roll,yaw,scl,load;
 P center,lamp,left,right;
 float tilt;
 V place(float x,float y,float z){
  float a=z*cosf(roll)-y*sinf(roll),b=y*cosf(roll)+z*sinf(roll);
  return root+V{x*cosf(yaw)-a*sinf(yaw),b+pitch*x,a*cosf(yaw)+x*sinf(yaw)};
 }
 P q(float x,float y,float z=0){return cam.project(place(x,y,z));}
 void setup();
} boat;
float lean(float t){return S(1.09,1.93,t)*(1-S(2.53,3.65,t));}
float stopTime(float t){return min(t,25.37f)-.22f*S(25.03,25.37,t);}
const float hauls[]={11.96f,13.89f,15.52f,22.18f,23.56f,24.86f};
float pull(float t){
 float f=0; t=stopTime(t);
 for(float k:hauls){float d=t-k; f+=S(0,.38,d)*.26f+S(.48,.97,d)*.74f-S(1,1.52,d);}
 return f;
}
float slip(float t){return S(17.2,18.08,t)*(1-S(18.78,19.48,t));}
void Boat::setup(){
 float t=T;
 root={axis(t)+.04f*sinf(t*1.7f),0,.1f*sinf(.7f*t)};
 yaw=yawAt(t);
 auto sample=[&](float x,float z){V p=place(x,0,z);return level(p);};
 pitch=roll=0;
 float front=sample(1.48,0),back=sample(-1.48,0),near=sample(0,-.5),far=sample(0,.5);
 load=lean(t-.17f)+.41f*slip(t-.14f)+.32f*pull(t-.194f);
 if(t<27.f){
   float drag=pull(t-.098f)-pull(t-.391f);
   root.x-=.024f*drag;root.z-=.036f*load;
   yaw+=.017f*drag;
 }
 root.y=(front+back+near+far)*.25f-.015f*load;
 if(t>=29&&t<AFTERMATH_T){
   // Waterplane weighting, with a short lag approximated by down-current stations.
   float dy=0,dx=0,dz=0,n=0,side=0;
   for(float X:{-1.86f,-1.26f,-.63f,0.f,.63f,1.26f,1.86f}){
    float w=1-.735f*sq(X/1.91f),half=.46f*(1-.74f*sq(X/1.87f));
    for(float Z:{-half,half}){
      V u=place(X,0,Z);
      float b=.51f*level(u)+.32f*level(u+V{.064f,0,-.242f})+.17f*level(u+V{.11f,0,-.446f});
      dy+=b*w;dx+=b*w*X;dz+=b*w*Z;n+=w;side+=w*Z*Z;
    }
   }
   float braced=.53f*S(34.55,35.98,t)+.35f*S(47.3,48.08,t);
   float deck=dy/n;
   root.y=.23f*root.y+.77f*deck-.038f*S(47.31,47.82,t)-.023f*braced;
   float halfP=dx/(n*1.131f);
   front=mix(front,deck+1.48f*halfP,.74f);back=mix(back,deck-1.48f*halfP,.74f);
   float quarter=dz/side;
   near=mix(near,deck-.5f*quarter,.82f);far=mix(far,deck+.5f*quarter,.82f);
 }
 pitch=(front-back)*.32f-.024f*load+.004f*sinf(3.35f*t);
 roll=(far-near)*.83f+.165f*load+.046f*(pull(t-.18f)-pull(t-.61f))+.019f*sinf(3.32f*t)+.027f*gust(t)*sinf(4.2f*t);
 float storm=heave(t);
 if(t>=29&&t<AFTERMATH_T){
    float drive=0;
    for(float t0:{35.97f,37.87f,39.94f,41.56f,43.34f,45.23f,46.82f}){
      drive+=bell((t-t0-.52f)*3.77f)-.50f*bell((t-t0-1.14f)*4.28f);
    }
    roll+=.094f*drive+.067f*S(47.32,48.2,t)-.062f*S(50.18,53.37,t);
    pitch+=.039f*drive-.032f*S(47.32,48.2,t);
    root.y-=.025f*drive;
    yaw+=.035f*drive;
 }
 if(t>=30){
   roll=roll/sqrtf(1+sq(roll*1.81f));
   pitch=pitch/sqrtf(1+sq(pitch*3.21f));
 }
 float turn=.25f*bell((t-47.51f)*2.4f)+.195f*bell((t-50.25f)*2.73f);
 // Massive rogue wave (62.22-62.88 s) lifts and shoves the overturned hull violently away from him.
 float roguePush=(t<AFTERMATH_T)?S(62.22f,62.88f,t):S(71.5f,70.0f,t);
 float rogueCrest=(t<AFTERMATH_T)?bell((t-62.46f)*3.4f):0.f;
 roll=(roll+.039f*storm*sinf(t*3.18f)+turn+.24f*bell((t-55.37f)*3.4f)-.164f*bell((t-55.94f)*2.7f))*(1-.82f*S(56.95,57.91,t)) + rollover(t) + .30f*rogueCrest;
 if(t>=AFTERMATH_T){roll=pi+.57f*(roll-pi);pitch*=.75f;}
 root.x+=.58f*roguePush;
 root.z+=.96f*roguePush;
 yaw-=.18f*roguePush;
 root.y+=-.079f*spill(t)+(t<AFTERMATH_T?.305f:.21f)*S(57.78,59.43,t)+.56f*rogueCrest;
 center=q(0,0);left=q(-2.4,0);right=q(2.4,0);scl=cam.f/cam.dist;
 tilt=(right.y-left.y)/(right.x-left.x);
 lamp=q(-.48f,.675f,-.36f);
}
