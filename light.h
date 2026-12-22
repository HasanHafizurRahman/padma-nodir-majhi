#include "estuary.h"
// Light from scales. Wide diffuse scattering at depth and individual flecks nearer the surface.
// Inverse project the river plane first, then advect a domain-warped pair of currents.
void silverWater(){
 if(shot!=1&&shot!=2&&shot!=9&&shot!=8)return;
 if(shot==9){silverTurn();return;}
 bool after=shot>=8;
 float ti=after?T-74:T-11;
 float rise=after?S(79.1f,83.2f,T):S(11,20,T),m=boat.scl;
 float e=shot==8?.12f:(after?.04f+.68f*rise:.045f+.057f*rise);
 float stretch=after?1.25f+1.1f*rise:1;
 if(!after)e*=1-S(20.13,21.58,T);
 float drift=ti*.119f-.2f;
 int w=W/4+2,h=H/4+2;
 vector<V> depths(w*h);
 for(int j=0;j<h;j++){
  float yr=(4*j-cam.cy)/cam.f,n=cam.cd-yr*cam.sd,z0=cam.h/max(.02f,cam.sd+yr*cam.cd);
  for(int i=0;i<w;i++){
   float u=(4*i-.5f*W)/cam.f;
   float x=(cam.cx-boat.root.x+(cam.ca*u-cam.sa*n)*z0)/stretch;
   float z=(cam.cz-boat.root.z+(cam.ca*n+cam.sa*u)*z0)*1.18f/stretch;
   float r=sqrtf(x*x+z*z+.001f);
   float p=fb(x*.76f+35,z*.78f+.071f*ti,4);
   float a=.47f*r+drift+.42f*p;
   float c=cosf(a),s=sinf(a),xx=x*c+z*s,zz=z*c-x*s;
   float f=fb(.73f*xx+47.f-.12f*ti,.69f*zz+.27f*p,5);
   float v=fb(2.61f*xx+.9f*f,zz*2.33f+.36f*p,4);
   float cloud=sat(.48f+f*.89f+p*.57f+v*.53f);
   float arm=bell((zz+.89f*f+.427f*p-.16f)*.53f)*bell((r-3.25f+.55f*p)*.42f);
   float haze=(.38f+.59f*cloud)*bell((r-2.79f)*.35f);
   float cl=arm*(.47f+cloud*.88f)+.39f*haze;
   float pulse=bell((x-3.19f)*.91f)*bell((z+1.89f)*1.19f)*S(19.35,19.69,T);
   if(!after)cl+=.023f*pulse;
   float dust=sq(cloud)*(.33f+.67f*cl);
   V col=V{5,35,56}*haze+V{2,74,101}*(cl*(.32f+.87f*cloud))+V{59,48,114}*dust+V{119,155,121}*(sq(cl)*sq(cloud)*.83f);
   if(after)col+=V{24,48,74}*(rise*haze)+V{62,102,134}*(rise*sat(.31f+f+v*.43f)*cl*bell((xx-1.42f)*.32f));
   depths[j*w+i]=col*(e*S(10,5,r));
  }
 }
 float blue=after?shot==8?.62f-.18f*S(AFTERMATH_T,71.2f,T):.42f+.38f*rise:0;
 for(int j=0;j<H;j++){
  float b=(j%4)*.25f;
  for(int i=0;i<W;i++){
   int k=j/4*w+i/4;
   V fog=mix(mix(depths[k],depths[k+w],b),mix(depths[k+1],depths[k+w+1],b),(i%4)*.25f);
   auto&q=film.at(i,j);
   V c=rgb(q);
   float d=sat((c.y-14)*.008f);
   if(after){
    float h=S(122,221,c.x);
    V dim=c*V{.18f,.24f,.38f}+V{0,3,12};
    c=mix(c,dim,blue*(1-.27f*h));
    c+=V{4,7,11}*(d*blue);
   }else c=c*V{.69f,.72f,.76f};
   c+=fog*(.83f+.39f*d+.26f*sat((c.z-31)*.011f));
   q=pack(c);
  }
 }
}
