// A silver river fish. The caudal wave is integrated along the spine so the
// length stays constant during flexion. Fins follow their attachment stations.
struct RiverFish{
 V pos,headway,back,side; float L,beat,power,bank,air,amber,glint;
 V centre[101],upDir[101],flank[101],along[101];
 static float stations(const float* table,float t){
  float x=sat(t)*10;int i=min(9,int(x));return mix(table[i],table[i+1],x-i);
 }
 float girth(float u){
  static const float r[]={.011f,.061f,.092f,.111f,.115f,.108f,.087f,.061f,.040f,.030f,.018f};
  return L*stations(r,u);
 }
 float crossW(float u){
  static const float h[]={.008f,.042f,.058f,.063f,.063f,.058f,.043f,.027f,.016f,.014f,.005f};
  return L*stations(h,u);
 }
 V field(V* a,float t){float x=100*sat(t);int k=min(99,int(x));return mix(a[k],a[k+1],x-k);}
 V tube(float t,float a){
   return field(centre,t)+field(upDir,t)*(cosf(a)*girth(t))+field(flank,t)*(sinf(a)*crossW(t));
 }
 void setup(V mid,V forward,V dorsal,float len,float phase,float gain,float roll,float em,float marker){
   L=len;beat=phase;power=gain;bank=roll;air=em;amber=marker;
   headway=forward.unit();back=normalTo(headway,dorsal);side=cross(headway,back);
   glint=.33f+.67f*sq(sinf(.53f*phase+roll));
   for(int i=0;i<=100;i++){
    float t=i*.01f;
    float ang=power*(.069f*sinf(beat+1.3f)+(.047f+.735f*t*t)*sinf(beat-5.31f*t));
    float incline=.087f*power*sinf(beat-4.3f*t-.89f)*t;
    V r=turnVector(side,headway,bank),d=turnVector(back,headway,bank+.079f*power*sinf(beat-2*t));
    along[i]=(headway*cosf(ang)+r*sinf(ang)+d*incline).unit();
    upDir[i]=normalTo(along[i],d);flank[i]=cross(along[i],upDir[i]);
    if(i)centre[i]=centre[i-1]-(along[i]+along[i-1])*(L*.00397f);else centre[0]={};
   }
   V offset=mid-centre[47];for(V &p:centre)p+=offset;
 }
 V colour(V p,V n,float t,float a){
   V eye=(clay.eye-p).unit();
   float y=cosf(a),light=sat(.37f+.68f*dot(n,V{-.34f,.86f,-.35f})),height=.65f+.35f*light;
   float midline=(-.035f+.08f*sinf(pi*t)),band=bell((y-midline)*22.f);
   float gill=bell((t-.258f-.047f*y+.036f*y*y)*92);
   float glimmer=sq(sq(sq(sat(dot(n,(eye+V{-.34f,.87f,.37f}).unit())))));
   float blue=sq(sq(sat(dot(n,(eye+V{.3f,.38f,-.78f}).unit()))));
   float roll=.5f+.5f*sinf(beat*.63f+4*t);
   float az=t*32+.41f*sinf(a*5)-.56f*y;
   float yy=y*6.4f;
   float cell=cosf(tau*(az+.5f*floorf(yy)))+.74f*cosf(tau*yy);
   float scale=(S(.56f,1.69f,cell)-.27f)*S(.21f,.37f,t)*S(.97f,.78f,t)*S(.87f,.53f,abs(y));
   V c=mix(V{224,216,180},V{132,172,181},S(-.81f,.36f,y));
   c=mix(c,V{15,47,59},S(.18f,.86f,y+.054f*cosf(t*50)));
   c+=V{43,50,38}*(blue*(.48f+.48f*roll))+V{160,162,147}*(glimmer*(.36f+.66f*glint));
   c+=V{63,68,46}*scale+V{21,39,44}*band;
   c=c*(height*(1-.54f*gill-.27f*bell((y-.13f)*23)));
   c+=V{105,46,19}*(bell((t-.281f-.047f*y)*57)*S(.2f,-.1f,y));
   c+=V{51,51,37}*bell((t-.234f-.04f*y+.02f*y*y)*77);
   c=c*(1-.49f*bell((y+.17f)*20)*S(.108f,.072f,t));
   if(T<29){
     float lamp=sat(dot(n,(clay.lightPos-p).unit()));
     c=c*V{.93f,.994f,1.046f}+V{99,56,17}*(lamp*lamp);
   }
   V submerged= T<29 ? V{9,43,57}+c*V{.35f,.59f,.65f} : V{17,62,74}+c*V{.42f,.57f,.52f};
   return mix(submerged,c,air);
 }
 void paint(){
   clay.strip(62,32,[&](float t,float u){
     float a=tau*u;
     V p=tube(t,a),n=cross(tube(t,a+.017f)-tube(t,a-.017f),tube(t+.01f,a)-tube(t-.01f,a)).unit();
     if(dot(n,p-field(centre,t))<0)n=n*-1;
     return clay.rawVertex(p,colour(p,n,t,a));
   });
   auto fin=[&](int kind,int sign,float at,float to,float a,float sweep,float size){
     clay.strip(22,6,[&](float u,float v){
       float t=mix(at,to,u);
       V base=tube(t,a),p=base;
       float r=sinf(pi*u),edge=sqrtf(max(.0001f,r))*(1.16f-.44f*u);
       V off=field(upDir,t)*(sign*size);
       if(kind==1)off=field(flank,t)*(sign*size)+field(upDir,t)*(-.071f);
       if(kind==2){
         float z=2*u-1,spread=z*(.138f+.027f*S(-1,1,z));
         edge=1;
         off=field(upDir,t)*spread+field(flank,t)*(.049f*sinf(beat-5.5f)*v*power);
         p=field(centre,.922f)+field(upDir,t)*(.027f*z*L);
         sweep=.132f+.145f*powf(abs(z),1.56f);
       }
       p+=(off-field(along,t)*sweep)*(L*v*edge);
       float ribs=.74f+.26f*sq(sinf(34.56f*u+.79f*v));
       V tone= kind==2?mix(V{72,95,106},V{205,119,44},amber):V{100,124,128};
       tone=mix(tone,kind==2&&amber>.2f?V{253,187,90}:V{218,210,166},.41f*v+.28f*S(.88f,1,v));
       if(!air)tone=tone*V{.61f,.82f,.88f};
       return clay.rawVertex(p,tone*ribs,.93f-.31f*v+.08f*ribs);
     });
   };
   fin(2,1,.921f,.936f,0,.208f,.14f);
   fin(0,1,.365f,.645f,0,.071f,.091f);
   fin(0,-1,.669f,.85f,pi,.062f,.052f);
   for(int s:{-1,1}){
     fin(1,s,.24f,.365f,s*1.82f,.115f,.075f);
     fin(0,-1,.428f,.506f,s*2.78f,.093f,.052f);
     V o=tube(.136f,s*1.356f)+field(flank,.136f)*(.002f*L*s);
     auto button=[&](float r,V dye,float dd,V delta=V{}){
       clay.strip(10,12,[&](float x,float y){
         V p=field(upDir,.136f)*(cosf(tau*y)*x)+field(along,.136f)*(sinf(tau*y)*x);
         return clay.rawVertex(o+delta*L+p*(r*L)+field(flank,.136f)*((dd+.009f*(1-x*x))*L*s),dye);
       });
     };
     button(.026f,{71,60,36},.001);button(.021f,{216,179,94},.005);
     button(.016f,{5,15,20},.01);button(.0067f,{255,253,212},.018,field(upDir,.136f)*.008f+field(along,.136f)*.005f);
   }
 }
};
