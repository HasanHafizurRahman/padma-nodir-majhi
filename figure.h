// Lofted sections use local anatomical axes. Wrapped cloth shares the spine
// and leg axes. No screen-space limb rotations are used.
namespace Fisher {
V complexion{149,79,47},fabric{73,111,126},hair{15,12,14},cloth{150,40,16},check{48,89,76};
V tone(float amt=1){return complexion*(amt*(1-.14f*wet));}
void ell(V c,V a,V b,V d,V col,float hilite=.1f,float shadow=1,int seg=12){
 clay.strip(max(5,seg/2),seg,[&](float t,float v){
   float x=cosf(tau*v)*sinf(pi*t),y=-cosf(pi*t),z=sinf(tau*v)*sinf(pi*t);
   V n=a*(x/(.0000001f+dot(a,a)))+b*(y/(.0000001f+dot(b,b)))+d*(z/(.0000001f+dot(d,d)));
   return clay.vertex(c+a*x+b*y+d*z,n.unit(),col,hilite,shadow);
 });
}
void capsule(V a,V b,V ref,float w1,float w2,V colour,float gloss=.07f,float shade=1,int n=8){
 V axis=(b-a).unit(),wide=normalTo(axis,ref),thin=cross(wide,axis);
 clay.strip(4,n,[&](float t,float v){
  V n=wide*cosf(v*tau)+thin*sinf(v*tau);
  V c=mix(a,b,t)+n*mix(w1,w2,t);
  return clay.vertex(c,n,colour,gloss,shade);
 });
}
struct Ring{float u,rx,rz,dx=0,dz=0;};
Ring section(initializer_list<Ring> rows,float u){
 auto i=rows.begin();
 while(i<rows.end()-2 && u>(i+1)->u)i++;
 auto j=i+1;float f=sat((u-i->u)/(j->u-i->u));
 return {u,mix(i->rx,j->rx,f),mix(i->rz,j->rz,f),mix(i->dx,j->dx,f),mix(i->dz,j->dz,f)};
}
void profile(V a,V b,V front,initializer_list<Ring> rings,int type,V col,float shine,int seg=24,int line=18){
 V d=(b-a).unit(),x=normalTo(d,front),z=cross(x,d);
 clay.strip(line,seg,[&](float u,float v){
  Ring r=section(rings,u);
  auto left=section(rings,u-.023f),right=section(rings,u+.023f);
  float co=cosf(v*tau),si=sinf(v*tau);
  V n=(x*(co*r.rz)+z*(si*r.rx)).unit();
  float dL=(right.u-left.u)*(b-a).len();
  float slant=(right.rx-left.rx)*co*co+(right.rz-left.rz)*si*si+(right.dx-left.dx)*co+(right.dz-left.dz)*si;
  V normal=(n-d*clamp(slant/(.00005f+dL),-2.5f,2.5f)).unit();
  V p=mix(a,b,u)+x*(r.rx*co+r.dx)+z*(r.rz*si+r.dz);
  V dye=col;float ao=1;
  if(type==1||type==3){
    float side=abs(si);
    float y=6.283f*(u+.083f*si+.056f*cosf(v*tau*2)+.033f*co*u);
    float nr=type==1?1:.52f;
    float crease=sinf(6*y+1.83f*co)*(.71f-.32f*u)+.43f*sinf(11*y+3.0f*si)+.34f*sinf(4*y-6*co);
    float tension=sin(6*tau*v-4.3f*u+.77f*sinf(u*6-2.4f*si));
    float fold=.0096f*(crease+.751f*tension)*nr;
    p+=n*fold;
    float perturb=.19f*nr*(cosf(6*y+1.83f*co)+.43f*cosf(11*y+3.0f*si));
    normal=(normal-d*perturb+cross(n,d)*(.13f*tension)).unit();
    float seam=bell((v-.25f)*136)+bell((v-.75f)*136);
    float collar=type==1?S(.89f,.993f,u):S(.68f,.754f,u)*S(.986f,.96f,u);
    dye=mix(col*(.89f+.159f*crease+.13f*tension+.14f*seam),V{115,149,144}*(.87f+.17f*crease),.82f*collar);
    if(type==3&&u>.81f&&u<.855f)dye=dye*.53f;
    ao=(.68f+.32f*S(0,.21f,u))*(1-.17f*side)*(1-.19f*S(.76f,1,u));
  }
  if(type==2){
    float grain=.45f*cosf(tau*v*9+.6f*sin(u*5.11f))+.43f*sinf(tau*v*5-5*u);
    float line1=abs(sinf((u+.018f*grain+.017f*co)*pi*5.26f)),line2=abs(sinf(v*tau*5+.37f*sin(4*u)));
    dye=mix(col,V{135,83,51},.52f*sat((line1<.69f?1.f:0.f)+(line2<.4f?.65f:0.f)));
    dye=mix(dye,V{203,170,112},.64f*(line1<.24f||line2<.19f));
    if(u>.89f)dye=mix(dye,V{169,127,60},.5f);
    dye=dye*(.92f+.17f*grain);p+=n*(.012f*grain);normal=(normal+cross(n,d)*.21f*grain).unit();
    ao=.61f+.30f*u;
  }
  if(type==4){
   float chin=S(.46f,.285f,u)*S(.14f,.44f,co);
   dye=mix(dye,V{39,31,30},.92f*chin);
   ao=1-.22f*bell((u-.584f)*27)-.12f*bell((u-.32f)*12);
  }
  return clay.vertex(p,normal,dye,shine,ao);
 });
}
void face(Form& f){
 V a=f.headDir,b=f.headUp,c=cross(a,b).unit(),q=f.skull;
 auto loc=[&](float x,float y,float z){return q+a*x+b*y+c*z;};
 auto chip=[&](float x,float y,float z,float dx,float dy,float dz,V dye,float sh=.09f){
   ell(loc(x,y,z),a*dx,b*dy,c*dz,dye,sh,.97f,10);
 };
 capsule(f.top-f.up*.032f,loc(-.019f,-.057f,0),f.side,.082f,.066f,tone(.89f),.087,.8f);
 profile(loc(0,-.125f,0),loc(0,.113f,0),a,
  {{0,.013,.011,.061},{.047,.043,.042,.056},{.16,.075,.067,.025},{.29,.094,.078,.003},
   {.466,.103,.084,.0},{.568,.10,.083,-.003},{.714,.106,.086,-.004},{.84,.098,.081,-.008},
   {.957,.055,.054,-.017},{1,.001,.001,-.019}},4,tone(1.27f),.125f,28,28);
 // A slightly hooked bridge, orbital shadows, beard and lower lip.
 chip(.098f,-.003f,0,.016,.039,.014,tone(1.17f));
 chip(.115,-.022f,0,.017,.014,.018,tone(1.32f));
 chip(.097,-.053,0,.014,.007,.044,hair);
 chip(.10,-.063f,0,.009,.005,.027,tone(.79f));
 chip(.082,-.098f,0,.028,.029,.039,hair*1.56f);
 for(int k:{-1,1}){
   float s=k;
   chip(-.008f,-.011f,.084f*s,.018f,.033f,.013f,tone(1.36f));
   chip(-.009,-.007,.094f*s,.009,.017,.003,tone(.53f));
   chip(.080f,-.012f,.048f*s,.013f,.021f,.022f,tone(1.15f));
   chip(.091f,.008f,.037f*s,.006f,.007f,.018f,V{34,20,19});
   chip(.094f,.011f,.035f*s,.003,.002,.004,V{161,111,80});
   capsule(loc(.105,.026,.009f*s),loc(.075,.027,.063f*s),b,.007,.005,hair);
   capsule(loc(.003,-.011,.082f*s),loc(.067,-.088,.047f*s),b,.008,.019,hair*1.53f);
 }
 V h=hair*1.2f;
 chip(-.019,.071,0,.127f,.075f,.095f,h,.18f);
 chip(-.065,.019,0,.063,.084,.081f,h,.12f);
 Rnd r{84137};
 for(int i=0;i<60;i++){
   float az=r(0,tau),tilt=r(.015f,1.62f),c0=cosf(az),c1=sinf(az);
   float x=-.024f+.105f*c0*sinf(tilt),y=.061f+.068f*cosf(tilt)+.034f*c0,z=.081f*c1*sinf(tilt);
   float rad=r(.012f,.026f);
   V p=loc(x,y,z);
   ell(p,a*rad*1.46f,b*rad*(1-.25f*wet),c*rad,h*r(.71,1.76),.16f+.12f*wet,.89f,7);
   capsule(p+a*rad+b*(rad*.51f),p-a*(rad*1.74f)+b*(rad*.34f),b,.005f,.0016f,h*2.1f,.24f,.89f,5);
 }
}
void hand(Form& f,int j){
 V axis=(f.hand[j]-f.elbow[j]).unit();
 V palm=f.hand[j],ahead=f.fingers[j].unit();
 float s=j?1:-1,g=sat(f.closure[j]);
 V targetY=Y;
 if(f.underwater)targetY=V{-.12f,.96f,.16f};
 V sideways=cross(ahead,targetY).unit();if(sideways.len()<.5f)sideways=f.side;
 V normal=cross(sideways,ahead).unit();
 V knuckle=palm+ahead*.019f;
 V wrist=palm-axis*.062f;
 capsule(wrist,palm,sideways,.029f,.033f,tone(1.04f),.166,.88f);
 ell(palm,ahead*.052f,normal*.024f,sideways*.041f,tone(1.21f),.135f);
 for(int i=0;i<4;i++){
   float offset=(i-1.5f)*.018f;
   float spread=(i-1.5f)*(.20f-.17f*g);
   float l=1-.092f*abs(i-1)-.13f*(i==3);
   V k=knuckle+sideways*offset;
   V mid=k+(ahead*(.055f-.027f*g)+sideways*spread*.054f+normal*(g*.035f))*l;
   V tip=mid+(ahead*(.037f-.055f*g)+sideways*spread*.038f+normal*(.036f*g+.005f))*l;
   capsule(k,mid,normal,.0113f,.0089f,tone(1.18f),.13f,1,6);
   ell(mid,ahead*.009f,normal*.009f,sideways*.009f,tone(1.3f),.125f,.9f,6);
   capsule(mid,tip,normal,.0095f,.0066f,tone(1.37f),.178f,1,6);
 }
 V k=palm-sideways*(.033f*s)-ahead*.022f;
 V mid=k-sideways*(s*(.032f-.009f*g))+normal*.037f+ahead*.021f;
 capsule(k,mid,ahead,.017f,.014f,tone(1.24f),.17f);
 capsule(mid,mid+ahead*.034f+sideways*(s*.021f*g)+normal*.012f,sideways,.014f,.009f,tone(1.4f),.16f);
}
void arms(Form& f,int j,V shirt){
 V a=f.shoulder[j],e=f.elbow[j],w=f.hand[j],b=(e-a).unit();
 V ref=normalTo(b,f.face);
 profile(a,e,ref,{{0,.029,.030},{.24,.065,.062},{.51,.059,.055,.008},{.70,.052,.053,.003},{.92,.043,.041},{1,.042,.04}},0,tone(),.09f);
 profile(a-b*.072f,e-b*.087f,ref,
  {{0,.032,.032},{.12,.073,.072},{.26,.088,.092},{.55,.077,.085},{.77,.073,.077},{.80,.081,.083},{.96,.078,.076},{1,.06,.061}},3,shirt,.067f+.12f*wet,19,22);
 ell(e,X*.043f,Y*.044f,Zed*.043f,tone(.935f),.16f);
 V d=(w-e).unit();
 profile(e,w-d*.058f,b,
  {{0,.042,.039},{.21,.05,.047,.004},{.39,.045,.04,.005},{.74,.031,.028,.003},{.91,.026,.024},{1,.029,.027}},0,tone(1.15f),.111f+.08f*wet);
 hand(f,j);
}
void legs(Form& f,int i){
 V h=f.leg[i],k=f.knee[i],a=f.foot[i];
 V upper=(k-h).unit(),lower=(a-k).unit();
 V toe=normalTo(lower,(upper+f.face*.39f).unit());
 profile(k,a,upper,{{0,.055f,.058f},{.14f,.068,.059,-.014f},{.34f,.073f,.059f,-.015},{.60f,.054,.045,-.011},{.83f,.034,.039},{1,.038f,.034}},0,tone(),.104f,14,12);
 ell(k,X*.069f,Y*.064f,Zed*.071f,tone(1.04f));
 V edge=cross(toe,lower).unit();
 ell(a+toe*.044f+lower*.052f,toe*.111f,lower*.051f,edge*.047f,tone(.82f));
 ell(a+toe*.134f+lower*.078f,toe*.061f,lower*.028f,edge*.051f,tone(.91f));
 // Checked lungi gathered just above the knee.
 profile(h-upper*.09f,k+upper*.036f,f.up,{{0,.052,.045},{.16,.14,.104},{.39,.135,.11},{.72,.105,.105},{.90,.108,.097},{.975,.102,.086},{1,.080,.071}},2,check,.058f,34,36);
}
}
namespace Fisher {
void gamcha(Form& f){
 V x=f.face,y=f.up,z=f.side;
 auto neck=[&](float a,float b){
   float fall=.095f*S(.21f,.94f,cosf(a));
   return f.top+x*(.123f*cosf(a))+z*(.158f*sinf(a))+y*(.052f-fall+b*.064f+.016f*sinf(a*3+5*b));
 };
 clay.strip(39,12,[&](float u,float v){
   float a=u*tau,b=v-.5f;
   V n=(x*cosf(a)+z*sinf(a)+y*(.28f+.54f*sinf(v*7))).unit();
   V p=neck(a,b)+n*(.015f+.006f*cosf(5*b));
   V dye=mix(cloth,V{238,141,62},(.04f+((v<.1f||v>.9f)?.71f:.03f)));
   return clay.vertex(p,n,dye*1.39f,.103f);
 });
 float flight=S(56.986f,57.791f,T),crouch=S(33.f,36.f,T);
 // Sharp gust whips his gamcha right as the fish scatter (screen ~8.5-10.5 s).
 float scatterWhip=S(19.80f,20.55f,T)*S(23.5f,22.0f,T);
 float wind=clamp(gust(T)*.72f+.35f*S(3.755f,4.69f,T)*S(5.63f,5.17f,T)+.62f*scatterWhip,.03f,1.0f);
 for(int k=0;k<2;k++){
   V at=neck(3.83f+.18f*k,0);
   V trail[32];trail[0]=at;
   for(int j=1;j<=31;j++){
     float u=j/31.f,g=T-.232f*u;
     float phase=(11.98f+5.8f*scatterWhip)*g-4.13f*u+.42f*k+.73f*sinf(4.77f*g);
     V fall={-.19f-.96f*wind,-1.11f+1.22f*wind+.15f*crouch,.246f-.33f*k};
     V spill=V{-.33f,.59f,.79f};
     if(f.underwater)fall=V{-.23f,-.13f,-.87f};
     else fall=mix(fall,spill,flight);
     V flutter=V{.074f*sinf(phase+.74f),.42f*cosf(phase)+.14f*sinf(phase*1.61f),.39f*sinf(phase)}*(.11f+.82f*wind+.34f*u+.22f*scatterWhip);
     V dir=(fall+flutter-x*(.30f*(1-u))).unit();
     trail[j]=trail[j-1]+dir*((k?.485f:.625f)/31);
   }
   clay.strip(31,9,[&](float u,float v){
     int i=roundf(u*31);V tangent=(trail[min(31,i+1)]-trail[max(0,i-1)]).unit();
     float twist=.56f*sin(8*T-8*u)+.84f*k;
     V e=turnVector(normalTo(tangent,z*.67f+Y*.53f),tangent,twist);
     V n=cross(tangent,e);if(dot(n,clay.eye-trail[i])<0)n=n*-1;
     V p=trail[i]+e*((.119f-.047f*u)*(v-.5f))+n*(.014f*sinf((v+u)*pi*2));
     V dye=mix(cloth*1.15f,V{232,154,77},.82f*(i==25||i==28||v<.13f||v>.92f));
     return clay.vertex(p,(n+e*(.61f*cosf((v+u)*tau))).unit(),dye,.069f,k?.74f:1);
   });
   for(int j=-4;j<=4;j++){
     V at=trail[31]+z*(j*.006f);
     capsule(at,at+(trail[31]-trail[30])*(.69f+.4f*cosf(3.5f*j)),x,.0023f,.0011f,cloth*1.75f,.07f,.83f,4);
   }
 }
}
void build(Form& f){
 V shirt=fabric*(1.18f-.24f*wet);
 profile(f.hip-f.up*.092f,f.top+f.up*.057f,f.face,
  {{0,.122f,.167f},{.067,.153f,.192f,-.013f},{.139,.138f,.177f,-.011f},{.289,.128,.151,-.013},
   {.423,.132,.159,.004},{.62,.144,.174,.01f},{.761,.144,.194f,.017f},{.869,.129,.216f},
   {.931,.107,.205f},{.998f,.075f,.083f}},1,shirt,.082f+.11f*wet,36,37);
 for(int j:{0,1}){
  legs(f,j);
  arms(f,j,shirt);
 }
 face(f);gamcha(f);
}
}
