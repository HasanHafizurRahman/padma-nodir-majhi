#include <bits/stdc++.h>
using namespace std;
using u32=uint32_t;
const float pi=3.141592654f, tau=2*pi;
inline float sat(float a){return min(max(a,0.f),1.f);}
inline float sq(float x){return x*x;}
inline float S(float a,float b,float x){x=sat((x-a)/(b-a));return x*x*(3-2*x);}
inline float bell(float x){return 1/sq(1+x*x);}
template<class A> A mix(A a,A b,float x){return a+(b-a)*x;}
struct Rnd{
 u32 s;float r(){s^=s<<13;s^=s>>17;s^=s<<5;return s*2.32830643654e-10f;}
 float operator()(float a=0,float b=1){return mix(a,b,r());}
};
struct V{
 float x=0,y=0,z=0;
 V operator+(V v) const{return {x+v.x,y+v.y,z+v.z};}
 V operator-(V v) const{return {x-v.x,y-v.y,z-v.z};}
 V operator*(float s) const{return {x*s,y*s,z*s};}
 V operator*(V v) const{return {x*v.x,y*v.y,z*v.z};}
 V operator/(float s) const{return (*this)*(1/s);}
 V &operator+=(V v){return *this=*this+v;}
 float len(){return sqrtf(x*x+y*y+z*z);}
 V unit(){return *this/(.000001f+len());}
};
extern "C"{
 void* fftwf_plan_dft_2d(int,int,void*,void*,int,unsigned);
 void fftwf_execute(void*);
}
using Z=complex<float>;
// Dispersive spectral field. Indexing in the river plane (x,z). Units are metres.
template<int N> struct Sea{
 struct Wave{int i;Z a;float om;};
 vector<Wave> w;
 Z grid[N*N];V grad[N*N];void* plan;float scale;
 void init(float period,float peak,float sigma,int seed,float orient){
  scale=N/period; Rnd R{u32(seed)};float rms=0;
  for(int i=0;i<N*N;i++){
   float kx=tau*(i%N>=N/2?i%N-N:i%N)/period,kz=tau*(i/N>=N/2?i/N-N:i/N)/period;
   float k=sqrtf(sq(kx)+sq(kz));if(k<.01||k>2.45f*scale) continue;
   float d=(kx*cosf(orient)+kz*sinf(orient))/k;
   float h=expf(-.52f*sq(tau/(peak*k)))*sqrtf(.03f+powf(max(0.f,d),5.f)+.15f*sq(d))/(k*k)*sqrtf(-logf(max(1e-6f,R())));
   if(h<.00000001f)continue;
   rms+=h*h*.5f; w.push_back({i,polar(h,R(0,tau)),sqrtf(9.81f*k*tanhf(k*7))+kx*.21f});
  }
  for(auto &a:w)a.a*=sigma/sqrtf(rms);
  plan=fftwf_plan_dft_2d(N,N,grid,grid,1,64);
 }
 void update(float t){
  memset(grid,0,sizeof(grid));for(auto &a:w)grid[a.i]=a.a*polar(1.f,-t*a.om);
  fftwf_execute(plan);
  for(int i=0;i<N*N;i++){
   int l=i/N*N;
   grad[i]={.5f*scale*(grid[l+((i+1)&(N-1))].real()-grid[l+((i-1)&(N-1))].real()),grid[i].real(),.5f*scale*(grid[(i+N)&(N*N-1)].real()-grid[(i-N)&(N*N-1)].real())};
  }
 }
 V get(float x,float z){
  x*=scale;z*=scale;int i=floorf(x),j=floorf(z);
  int k=(j&(N-1))*N,l=(j+1&(N-1))*N,a=i&(N-1),b=(i+1)&(N-1);
  return mix(mix(grad[k+a],grad[k+b],x-i),mix(grad[l+a],grad[l+b],x-i),z-j);
 }
};
Sea<512> swell;
Sea<256> fineW,bigW,crossW;
void seaInit(){crossW.init(41,6.19,.108,37493,-2.12);bigW.init(53,10.48,.271,94631,-1.33);swell.init(29,3.45,.038,15433,-.99);fineW.init(3.53,.36,.003,4428,-.84);}
constexpr float AFTERMATH_T=70.f;
float chop(float t){if(t>=AFTERMATH_T)return .72f-.14f*S(70,86.5f,t);return .181f+.34f*S(7,14,t)+.52f*S(12,28,t)+.23f*S(26,33,t)+.89f*S(32,48,t);}

