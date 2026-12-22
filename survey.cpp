#include "bank.h"
#include "stations.h"
int main(){
 physical=fopen("performance.csv","w");
 if(!physical)return 1;
 fprintf(physical,"frame,source_frame,world_time,format,point,x,y,z,clearance,pixel_x,pixel_y\n");
 FILE *report=fopen("blocking.csv","w");
 if(!report)return 1;
 fprintf(report,"frame,seconds,view,world_seconds,eye_y_m,boat_x_px,boat_y_px,stern_x_px,stern_y_px,bow_x_px,bow_y_px,height_m,trim_slope,roll_rad,swimmer_x_px,swimmer_y_px,lamp,local_trough_m,local_crest_m,hand_x_px,hand_y_px,float_x_px,float_y_px\n");
 for(int v:{0,1}){
  vert=v; W=vert?1080:1920;H=vert?1920:1080;U=1;initAll();
  int index=0;
  for(int s=0;s<11;s++){
   int minX=9999,maxX=0,minY=9999,maxY=0;
   for(int i=in4c[s];i<out4c[s];i++,index++){
    frame=i;T=playtime(i);cam.setup(T);force=heave(T);
    swell.update(T);if(T>=29)bigW.update(T);
    if(T>=29&&T<66.5){crossW.update(T);surf.update(true);}
    boat.setup();auditPose(index,v);P tip[2];int j=0;
    for(float x:{-2.4f,2.4f}){
     P p=tip[j++]=rim(x);
     minX=min(minX,(int)p.x);maxX=max(maxX,(int)p.x);minY=min(minY,(int)p.y);maxY=max(maxY,(int)p.y);
    }
    P body{-1,-1},hand{-1,-1},bob{-1,-1};
    if(T>=57.04&&T<=hit+.08){act.pose();body=pv(act.head);}
    if(T>61.03&&T<63.62){
      float r=S(61.59,62.29,T)*(1-S(62.7,63.53,T)),u=S(61.03,61.56,T)*(1-S(62.96,63.62,T));
      body=pv(swimPosition());hand=pv(stretch());bob=pv(freeFloat());
    }
    float l=100,h=-100;
    for(int x=-14;x<15;x++)for(int z=-17;z<17;z++){
      float a=level({boat.root.x+.232f*x,0,boat.root.z+.237f*z});l=min(l,a);h=max(h,a);
    }
    fprintf(report,"%d,%.6f,%s,%.6f,%.5f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.6f,%.6f,%.6f,%.4f,%.4f,%.6f,%.5f,%.5f,%.3f,%.3f,%.3f,%.3f\n",index,index/24.f,v?"portrait":"landscape",T,cam.h,boat.center.x,boat.center.y,tip[0].x,tip[0].y,tip[1].x,tip[1].y,boat.root.y,boat.pitch,boat.roll,body.x,body.y,lamplight(T),l,h,hand.x,hand.y,bob.x,bob.y);
   }
   printf("%d %d  %d %d %d %d\n",v,s,minX,W-maxX,minY,H-maxY);fflush(stdout);
  }
 }
 fclose(report);fclose(physical);
}
