#include "bank.h"
void expose(int i,bool full){
 prep(i);beauty(full);
 if(i>=1219&&i<1297&&full){
   auto base=film.p;
   float v=S(1219,1231,i)*S(1297,1282,i);
   T+=.018f*v;cam.setup(T);boat.setup();props.clear();pen=props.c;
   beauty(false);
   for(int k=0;k<W*H;k++){
     u32 a=base[k],b=film.p[k];
     film.p[k]=(a&b)+(((a^b)&0xfefefefeu)>>1);
   }
 }
 raw(film);
}
int main(int argc,char** argv){
 if(argc<5)return 1;
 vert=atoi(argv[1]);W=atoi(argv[2]);U=W/(vert?1080.f:1920.f);H=roundf((vert?1920:1080)*U);
 initAll();
 if(!strcmp(argv[3],"list")){
  for(int i=4;i<argc;i++){expose(atoi(argv[i]),true);}
 }else for(int i=atoi(argv[3]);i<atoi(argv[4]);i+=argc>5?atoi(argv[5]):1){
  expose(i,argc<7);
 }
}
