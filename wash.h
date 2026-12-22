// A skidding entry leaves a broken trough and sends separate sheets out from
// the near shoulder and the hip. The low-side rail lands after the swimmer.
void wash(float start,float cx,float cz,float sx,float sz,float lean,float size,int count,int seed,bool rail){
 float t=T-start;
 if(t<0||t>1.8f)return;
 auto waterAt=[&](float a,float b,float dy){
   V p={axis(T)+cx+a,0,cz+b};p.y=level(p)+dy;return p;
 };
 const float m=boat.scl;
 float decay=S(1.78,.31,t),wake=S(.0,.103,t)*decay;
 Rnd rand{u32(seed)};
 for(int band=0;band<7;band++){
   float angle=rand(0,tau),span=rand(.21f,1.12f),r=rand(.23f,.97f);
   P last={};
   for(int k=0;k<29;k++){
    float a=angle+span*k/28.f;
    float l=.92f+.062f*sinf(a*8+.3f*band)+.082f*sinf(a*13.7f+2.f*t);
    float rad=(.086f+.175f*r+sqrtf(t)*(.71f+.69f*r))*size*l;
    float ex=sx*rad*cosf(a),ez=sz*rad*sinf(a);
    V w=waterAt(ex+.12f*t+.04f*ez,ez-lean*.49f*t,.014f);
    P p=pv(w);
    float b=.17f+.83f*sinf(k*pi/28);
    float width=(.017f+.012f*sinf(4*a+7*band))*size*m;
    if(k&&(!rail||ez<0)){
     stroke(last+P{0,width},p+P{0,width},V{13,40,59},width*1.4f,.18f*b*wake);
     stroke(last,p,V{186,211,218},width,b*wake*rand(.13f,.58f));
    }else rand();
    last=p;
   }
 }
 for(int k=0;k<count;k++){
  float a=rand(0,tau),vel=rand(.1f,1.f),cloud=rand(),shear=rand(.43f,.91f);
  float lobe=.68f+.24f*cosf(3*a-1.4f)+.25f*sinf(6*a+.18f);
  float ex=cosf(a)*sx,ez=sinf(a)*sz;
  float d=t-rand(0,.114f);
  float sp=rand(.19f,1.95f)*size;
  float h=rand(.69f,4.21f)*size*lobe,tail=rand(.009f,.029f);
  float rt=rand(.009f,.052f)*size;
  float speed=rand(.007f,.031f)*m*size;
  float displacement=.07f+.38f*vel+.64f*d*sp;
  float x=ex*displacement+.32f*d+.045f*ez,z=ez*displacement-.49f*lean*d;
  if(d<=0||t>=1.69f)continue;
  V w=waterAt(x,z,.018f);
  V c=mix(V{73,132,159},V{224,242,239},cloud);
  P p=pv(w);
  float al=decay*shear*S(.004f,.086f,d);
  if(!rail||abs(z)>.43f||z<-.245f){
    oval(p,m*rt*1.34f,m*rt*.49f,atan2f(-ex,ez+.23f)+.26f,c,.68f*al);
    if(k%4==0)oval(p+P{-.007f,.014f}*m,m*rt*.49f,m*rt*.33f,0,V{25,66,96},.24f*al);
  }
  if(rail&&z>.26f)continue;
  if(d<h*.201f&&k%4!=1){
    float dy=(h-4.905f*d)*d;
    V o=waterAt((.14f+vel*.24f)*ex,(.14f+vel*.24f)*ez,.037f);
    V falling=o+V{(ex*sp+.35f)*d,dy,(ez*sp-lean)*d};
    V end=falling+V{ex*sp+.35f,h-9.81f*d,ez*sp-lean}*tail;
    float water=level(falling);
    float vis=S(-.06f,.093f,falling.y-water)*S(.76f,.29f,d)*shear;
    stroke(pv(falling),pv(end),c,speed,vis);
  }
 }
}
