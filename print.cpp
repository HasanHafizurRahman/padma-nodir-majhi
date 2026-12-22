// Grade a native BT.709 studio-range 4:2:0 camera master, preserving presentation timestamps.
// Curves operate in code space. Highlights roll off before chroma is restored.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
static inline float sq(float a){return a*a;}
static inline float ease(float a,float b,float t){float s=clamp((t-a)/(b-a),0.f,1.f);return s*s*(3.f-2.f*s);}
static inline float lerpC(float a,float b,float t){return a+(b-a)*t;}
static inline float easeK(float a,float b,float t){return 1.f/(1.f+sq((t-a)/b));}
struct Frame{
 int w,h,W,H,port;
 vector<unsigned char> yuv;
 vector<float> wide,tmp,local;
 Frame(int p):w(p?1080:1920),h(p?1920:1080),W(w/4),H(h/4),port(p),yuv(w*h*3/2),wide(W*H),tmp(W*H),local(W*H){}
 void softbox(vector<float>&s,int r){
  for(int j=0;j<H;j++){
   auto a=s.data()+j*W;
   float sum=a[0]*(r+1);
   for(int x=1;x<=r;x++)sum+=a[x];
   for(int x=0;x<W;x++){
    tmp[j*W+x]=sum;sum+=a[min(x+r+1,W-1)]-a[max(x-r,0)];
   }
  }
  for(int x=0;x<W;x++){
   float sum=tmp[x]*(r+1);
   for(int j=1;j<=r;j++)sum+=tmp[j*W+x];
   for(int j=0;j<H;j++){
    s[j*W+x]=sum/sq(2*r+1);sum+=tmp[min(j+r+1,H-1)*W+x]-tmp[max(j-r,0)*W+x];
   }
  }
 }
 inline float sample(const vector<float>&b,int x,int j){
  int ix=x>>2,iy=j>>2;
  int ax=max(0,ix-(x%4==0)),bx=min(ix+(x%4!=0),W-1);
  int ay=max(0,iy-(j%4==0)),by=min(iy+(j%4!=0),H-1);
  float f=(x%4==0?.75f:.25f),g=(j%4==0?.75f:.25f);
  return lerpC(lerpC(b[ay*W+ax],b[ay*W+bx],f),lerpC(b[by*W+ax],b[by*W+bx],f),g);
 }
 void grade(int t){
  auto Y=yuv.data(),Cb=Y+w*h,Cr=Cb+w*h/4;
  float rise=ease(893.f,939.f,t),sun=ease(925.f,945.f,t)*(1-ease(982,1047,t));
  float night=1-ease(338,427,t),storm=(1-night)*(1-rise);
  float blue=ease(1078,1158,t);
  float fade=1-ease(1176,1199,t);
  // 9 and 32 pixel surrounds light the dark midtones with no frame autoexposure.
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   int s=0;for(int j=0;j<4;j++){
    auto row=Y+(y*4+j)*w+x*4;s+=row[0]+row[1]+row[2]+row[3];}
   local[y*W+x]=s/16.f;
  }
  wide=local;softbox(local,2);softbox(local,2);softbox(wide,8);softbox(wide,7);
  float L[256],plusB[256],plusR[256],sat[256],protect[256];
  for(int y=0;y<256;y++){
   float low=ease(18.f,46.f,y)*(1-ease(56.f,115.f,y));
   float light=ease(123.f,206.f,y),hi=ease(188,235,y);
   float mid=ease(24,78,y)*(1-ease(122,222,y));
   float shade=(1-ease(33,109,y))*ease(16,30,y);
   float toe=ease(16,32,y);
   float level=night*(6.1f*low+3.6f*mid+2.1f*light)+storm*(1.4f*low-.9f*mid+2.7f*light)+rise*(-2.1f*low+2.5f*mid);
   level+=port*(1.01f*low+.57f*mid);
   L[y]=y+(level+1.41f*(1-toe)-2.72f*hi)*fade;
   // Opposing blue and amber lobes. Deepest blues keep their hue in the silver.
   plusB[y]=fade*(night*(.96f*shade-.97f*mid-2.09f*light)+storm*(-1.72f*mid-2.31f*light-1.4f*shade)+rise*(1.25f*shade-(1.05f+1.35f*sun)*mid-2.55f*light));
   plusR[y]=fade*(night*(-2.41f*shade-2.36f*mid+1.22f*light)+storm*(-1.f*shade+.17f*mid+3.22f*light)+rise*(-2.45f*shade-.83f*mid+1.86f*light+2.71f*sun*mid));
   sat[y]=1.f+fade*(.038f*night-.132f*storm+rise*(.039f+sun*.067f-blue*.022f)-.113f*hi);
   protect[y]=fade*ease(18.f,37.f,y)*(1-ease(172.f,232.f,y));
  }
  for(int j=0;j<h;j+=2)for(int i=0;i<w;i+=2){
   int k=(j*w+i),q=(j*w/2+i)/2;
   auto a=Y+k;int y=(a[0]+a[1]+a[w]+a[w+1]+2)/4;
   float base=sample(local,i,j),dist=sample(wide,i,j);
   float detail=(y-base)*(.17f+.041f*night-.066f*storm)+(base-dist)*(.132f+.034f*rise);
   float localC=clamp(detail,-6.f,7.7f)*protect[y];
   float warm=ease(128.f,168.f,Cr[q])*(1-ease(113,154,Cb[q]))*fade;
   float gold=warm*(night+storm+.31f*rise);
   float rim=ease(147.f,229.f,base)*(1-ease(161.f,225.f,y))*fade;
   float grade=localC+gold*(3.3f+4.4f*storm)+rim*5.1f;
   float c=sat[y]+gold*(.074f+.125f*storm);
   float u=(Cb[q]-128)*c+128+plusB[y]-gold*2.61f-rim*1.25f;
   float v=(Cr[q]-128)*c+128+plusR[y]+gold*3.6f+rim*1.48f;
   Cb[q]=clamp(int(u+.5f),16,240);Cr[q]=clamp(int(v+.5f),16,240);
   auto tone=[&](int z){return (unsigned char)clamp(int(.5f+grade+L[z]),16,235);};
   a[0]=tone(a[0]);a[1]=tone(a[1]);a[w]=tone(a[w]);a[w+1]=tone(a[w+1]);
  }
 }
};
int main(int argc,char**argv){
 if(argc<2)return 2;
 Frame x(atoi(argv[1]));
 int num=0;
 for(int i=0;;i++){
  size_t s=fread(x.yuv.data(),1,x.yuv.size(),stdin);
  if(!s)break;
  if(s!=x.yuv.size())return 3;
  x.grade((argc>2)?atoi(argv[2])+i:i);
  if(fwrite(x.yuv.data(),1,s,stdout)!=s)return 4;
  num++;
 }
 return argc>2||num==1200?0:5;
}
