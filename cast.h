// Small-region depth renderer. Positions in the same metre coordinates as the hull.
// Smooth per-vertex colours, MSAA coverage and local occlusion at the surface.
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
P pv(V p){return cam.project(p);}
V bq(float x,float y,float z){return boat.place(x,y,z);}
V surface(float x,float z,float offset=0){V a{x+axis(T),0,z};a.y=level(a)+offset;return a;}
inline V onBoat(V p){return bq(p.x,p.y,p.z);}
inline V relative(V p){return onBoat(p)-boat.root;}
inline V normalTo(V u,V ref){return cross(cross(u,ref),u).unit();}
inline V turnVector(V x,V n,float a){return x*cosf(a)+cross(n,x)*sinf(a)+n*(dot(n,x)*(1-cosf(a)));}
const V Y{0,1,0},X{1,0,0},Zed{0,0,1};
struct Vertex{P image;float z;V rgb;float alpha;};
struct Face{Vertex a,b,c;};
struct Raster {
 int samples,x0,y0,x1,y1;
 vector<Face> faces;
 V eye,toLamp,blue,lightHalf,lightPos;
 bool immerse=false;
 float ember,storm;
 void begin(bool clip=false,int aa=2){
   eye=V{cam.cx,cam.h,cam.cz};blue=V{.38f,.71f,.68f}.unit();lightPos=bq(-.48,.69,-.36);
   storm=S(26,48,T);ember=lightPower*(1-.56f*storm);
   samples=aa;x0=W;y0=H;x1=0;y1=0;faces.clear();immerse=clip;
 }
 Vertex rawVertex(V p,V col,float a=1){
   P q=pv(p);V r=p-eye;
   return {q,cam.cd*(r.z*cam.ca-r.x*cam.sa)-cam.sd*r.y,col,a};
 }
 Vertex vertex(V p,V n,V dye,float gloss=.07f,float ao=1){
   V view=(eye-p).unit(),dl=lightPos-p;
   float d2=dot(dl,dl);dl=dl.unit();
   float kd=1.00f*ember/(.77f+d2);
   float sky=sat(.35f+.65f*n.y);
   float edge=1-sat(dot(view,n)),facing=sq(edge)*edge;
   float warm=sat((dot(n,dl)+.14f)*.90f);
   float moon=sat(dot(n,blue));
   float cold=sat(.24f+dot(n,V{.64f,.33f,-.37f}));
   float shine=sq(sq(sq(sq(sat(dot(n,(view+blue).unit()))))));
   float flash=sq(sq(sq(sq(sat(dot(n,(view+dl).unit()))))));
   float deep=1-.39f*storm;
   V diffuse=V{.097f,.105f,.14f}+V{.173f,.29f,.445f}*((.186f+.76f*sky+.49f*cold+.68f*moon)*deep+bolt*(.23f+1.16f*sky));
   diffuse+=V{1.07f,.45f,.106f}*(kd*(.18f+1.41f*warm));
   V col=(dye*diffuse+V{3.4f,5,9})*ao;
   col+=V{91,146,180}*(ao*(.51f+.48f*deep+bolt)*(.66f*facing*(.14f+.86f*sky)+gloss*(shine+.14f*cold)+.32f*sq(moon)));
   col+=V{253,133,42}*(ao*kd*(.81f*warm*facing+.111f*sq(warm)+gloss*flash));
   float a=1.f;
   if(immerse){
    float depth=p.y-level(p);
    col=mix(col,V{46,89,110},.67f*S(.055f,-.118f,depth));
    col+=V{116,171,198}*(.63f*bell((depth-.006f)*71));
    a=S(-.111f,.001f,depth);
   }
   return rawVertex(p,col,a);
 }
 void tri(Vertex a,Vertex b,Vertex c){
   if(a.alpha+b.alpha+c.alpha<.001f)return;
   faces.push_back({a,b,c});
   for(P p:{a.image,b.image,c.image}){x0=min(x0,int(p.x));y0=min(y0,int(p.y));x1=max(x1,int(p.x)+1);y1=max(y1,int(p.y)+1);}
 }
 void quad(Vertex a,Vertex b,Vertex c,Vertex d){tri(a,b,c);tri(a,c,d);}
 void finish(Buf &dest,float alpha=1){
  if(alpha<=.0001f||faces.empty())return;
  int ss=samples;
  x0=clamp(x0-1,0,W);x1=clamp(x1+1,0,W);
  y0=clamp(y0-1,0,H);y1=clamp(y1+1,0,H);
  int w=(x1-x0)*ss,h=(y1-y0)*ss;
  if(w<=0||h<=0)return;
  struct Pixel{float depth=1e6f;V col;float opacity=0;};
  vector<Pixel> buf(w*h);
  for(const Face& f:faces){
    auto convert=[&](P p){return (p-P{float(x0),float(y0)})*ss-P{.5f,.5f};};
    P a=convert(f.a.image),b=convert(f.b.image),c=convert(f.c.image);
    int lo=max(0,int(ceilf(min({a.x,b.x,c.x})))),hi=min(w-1,int(floorf(max({a.x,b.x,c.x}))));
    int low=max(0,int(ceilf(min({a.y,b.y,c.y})))),high=min(h-1,int(floorf(max({a.y,b.y,c.y}))));
    P v=b-a,u=c-a;float det=v.x*u.y-v.y*u.x;
    if(lo>hi||low>high||fabsf(det)<.00001f)continue;
    float k=1/det;
    for(int j=low;j<=high;j++)for(int i=lo;i<=hi;i++){
      float x=i-a.x,y=j-a.y;
      float r=(x*u.y-y*u.x)*k,s=(v.x*y-v.y*x)*k,l=1-r-s;
      if(min(l,min(r,s))<-.0001f)continue;
      Pixel &out=buf[w*j+i];
      float z=f.a.z*l+f.b.z*r+f.c.z*s;
      if(z>=out.depth)continue;
      out.depth=z;out.col=f.a.rgb*l+f.b.rgb*r+f.c.rgb*s;
      out.opacity=f.a.alpha*l+f.b.alpha*r+f.c.alpha*s;
    }
  }
  dest.flush();
  for(int j=0;j<h;j+=ss)for(int i=0;i<w;i+=ss){
    V total{};float a=0;
    for(int b=0;b<ss;b++)for(int g=0;g<ss;g++){
     auto &p=buf[w*(j+b)+i+g];a+=p.opacity;total+=p.col*p.opacity;
    }
    if(a<.0002f)continue;
    float op=alpha/(ss*ss);a*=op;
    auto &q=dest.at(x0+i/ss,y0+j/ss);
    q=(pack(rgb(q)*(1-a)+total*op)&0xffffffu)|(u32(clamp(int(.5f+(q>>24)*(1-a)+255*a),0,255))<<24);
  }
  cairo_surface_mark_dirty(dest.surf);
 }
 template<class Fn>void strip(int n,int m,Fn sample){
   vector<Vertex> a(m+1),b(m+1);
   for(int i=0;i<=n;i++){
     for(int j=0;j<=m;j++){
       b[j]=sample(float(i)/n,float(j)/m);
       if(i&&j)quad(a[j-1],b[j-1],b[j],a[j]);
     }
     a.swap(b);
   }
 }
} clay;
