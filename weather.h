float force,bolt,wet,impactGain;
float heave(float t){if(t>=AFTERMATH_T)return .24f-.06f*S(70,86.5f,t);return .13f*S(28,32,t)+.29f*S(31,39,t)+.38f*S(36,46,t)+.20f*S(44,54,t);}
// An irregular cross current interferes with the upwind train. Three steep,
 // finite-length packets pass the fishing station in time with the sound.
struct Surface {
 static constexpr int N=1024;
 static constexpr float per=15.5f;
 struct Cell {float x,y,z,cap;};
 vector<Cell> wave;
 float center;
 Cell get(float x,float z){
  float u=clamp((x-center)*per+N*.5f,0.f,float(N-2)),v=clamp(z*per+N*.42f,0.f,float(N-2));
  int i=int(u),j=int(v);
  auto lerp=[](Cell a,Cell b,float t){
    return Cell{a.x+t*(b.x-a.x),a.y+t*(b.y-a.y),a.z+t*(b.z-a.z),a.cap+t*(b.cap-a.cap)};};
  Cell *p=wave.data()+j*N+i;
  return lerp(lerp(p[0],p[1],u-i),lerp(p[N],p[N+1],u-i),v-j);
 }
 void update(bool hullOnly=false){
  center=axis(T);wave.resize(N*N);
  float gain=force*1.093f, capgain=S(31.32,42.68,T);
  float maxX=(vert?W*1.04f:W*.85f)/U;
  // Conservatively bound the patch by camera, lens and shot.
  int x0=0,x1=N,z0=1,z1=N-1;
  if(!cam.sky){
   float size=31.f/cam.dist;
   float pad=(vert?1.15f:1.39f)*cam.dist+4.f;
   x0=max(0,int(N*.5f-pad*per));x1=N-x0;
   z0=max(1,int(N*.42f-pad*per));z1=min(N-1,int(N*.42f+pad*per*1.42f));
  }
  if(hullOnly){x0=441;x1=581;z0=345;z1=498;}
  const float ch=chop(T);
  vector<float> strip(N*N);
  // Generate height once. Derive the normal and the foam threshold from this same patch.
  struct Edge {float a,x,A,B,p0,p1,p2,p3;};Edge edge[N];
  for(int i=max(0,x0-5);i<min(x1+5,N);i++){
   float a=(i-N*.5f)/per,x=center+a;
   float bend=.223f*sinf(.93f*a+.71f*T)+.282f*sinf(.45f*a-.54f*T);
   float A=.81f*bell((a-.13f)*.147f),B=1.08f*bell((a+.92f)*.132f);
   float pulse=.267f*sinf(.39f*a-.727f*T);
   float p0=3.43f*(T-55.276f)-.22f*a+bend,p1=3.83f*(T-57.096f)+.19f*a+.67f*bend;
   // p2 crests right as he grips the wet rope (62.38 s), lifting the hull and tearing him loose.
   float p2=3.65f*(T-62.38f)+.21f*a-.61f*bend,p3=3.715f*(T-47.303f)-.24f*a-.37f*bend;
   edge[i]={a,x,A,B,p0,p1,p2,p3};
  }
  for(int j=max(0,z0-5);j<min(z1+5,N);j++){
   for(int i=max(0,x0-5);i<min(x1+5,N);i++){
    const auto& [a,x,A,B,p0,p1,p2,p3]=edge[i];
    float z=(j-N*.42f)/per;
    float u=bigW.get(x,z).y;
    float secondary=crossW.get(x,z).y;
    float group=n2(x*.152f-T*.043f,z*.18f+T*.25f);
    float longLow=bigW.get(x*.7f-9.6f,z*.555f+2.55f).y;
    float large=(u*(1.07f+.16f*group)+.49f*longLow+.81f*secondary)*gain;
    float shortChop=swell.get(x+.156f*large,z+.51f*large).y*ch;
    float d=z+p0,e=z+p1,f=z+p2,g=z+p3;
    // Two distinct swells roll across the empty water during the 4 s overhead hold (63..67 s).
    float h1=z+3.25f*(T-64.10f)+.18f*a,h2=z+3.10f*(T-65.72f)-.15f*a;
    float holdWaves=.68f*bell((a-.45f)*.16f)*(bell(h1*1.12f)+.86f*bell(h2*1.04f))*S(63.05f,63.35f,T);
    // Massive rogue wall-of-water slamming between the boat and the fisherman (62.20-62.82 s),
    // shoving the overturned dingi away and forcing him underwater.
    float rw=z+4.15f*(T-62.46f)-.18f*a;
    float rogueWall=1.75f*bell((a-.62f)*.145f)*(bell(rw*.96f)-.34f*bell((rw-1.35f)*1.10f))*S(61.95f,62.22f,T)*S(63.35f,62.85f,T);
    float action= A*(bell(d*.981f)-.37f*bell((d-1.42f)*1.11f))
                  +B*(bell(e*.87f)-.33f*bell((e-1.59f)*1.112f))
                  +.95f*bell((a-.31f)*.162f)*bell(f*1.283f)
                  +.49f*bell((a-.81f)*.18f)*bell(g*.875f)
                  +holdWaves+rogueWall;
    float clean=S(50.21f,54.05f,T)*bell(a*.156f)*bell((z+1.24f)*.241f);
    float q=large*(1-.22f*clean);
    strip[j*N+i]=q*(.983f+.32f*q)+shortChop*(.97f+.35f*group)+action;
   }
  }
  for(int j=z0;j<z1;j++)for(int i=max(x0,1);i<min(N-1,x1);i++){
   float *p=strip.data()+j*N+i;
   float x=(p[1]-p[-1])*(.5f*per),z=(p[N]-p[-N])*(.5f*per);
   float top=(4*p[0]-p[1]-p[-1]-p[N]-p[-N]);
   int s=clamp(min(min(j,N-1-j),min(i,N-1-i)),1,5);
   float shoulder=4*p[0]-p[s]-p[-s]-p[N*s]-p[-N*s];
   float fold=S(.07f,.45f,p[0]+.11f*z);
   float crest=fold*S(.085f,.56f,shoulder+.068f*top*per+.15f*z+.22f*p[0]+.035f*abs(x));
   float froth=(crest*.84f+.41f*fold*S(.31f,.965f,p[0]))*capgain;
   wave[j*N+i]={x,p[0],z,froth};
  }
 }
} surf;
V channel(float x,float z){
 if(T<29)return swell.get(x,z)*chop(T);
 if(T<AFTERMATH_T){auto c=surf.get(x,z);return {c.x,c.y,c.z};}
 return swell.get(x,z)*chop(T)+bigW.get(x,z)*force;
}
float level(V p){return channel(p.x,p.z).y;}
float cap(float t){return S(57.12,59.51,t);}
float spill(float t){return S(54.97,55.6,t);}
float drop(float t){return S(57.05,57.92,t);}
float yawAt(float t){if(t>=AFTERMATH_T)return -.106f+.022f*(t-AFTERMATH_T)+.065f*sinf((t-AFTERMATH_T)*.32f);return .19f+.035f*sinf(t*.56f)+.09f*gust(t)-.48f*S(30.1,32.2,t)+.21f*S(33,36,t)+.36f*S(38,44,t)+.46f*S(45.2,46.98,t)-.88f*S(47.11,51,t)+.31f*S(51.6,53.32,t)-.23f*S(56.2,59.83,t);}
float rollover(float t){return .39f*S(56.76,57.21,t)+.83f*S(57.13,57.94,t)+2.05f*S(57.71,59.16,t)-.19f*S(59.14,59.79,t)+.065f*S(59.78,60.55,t);}

