#include "stage.h"
int main(){
 puts("frame,seconds,source_frame,shot,format,width,height,eye_X_m,eye_Y_m,eye_Z_m,yaw_rad,focal_px,principal_x_px,horizon_y_px,moon_x_px,moon_y_px,depression_deg,principal_y_px,wind_strength,chop_gain");
 int index=0;for(int s=0;s<11;s++)for(int i=in4c[s];i<out4c[s];i++,index++)for(int port:{0,1}){
  vert=port;W=vert?1080:1920;H=vert?1920:1080;U=1;frame=i;T=playtime(i);cam.setup(T);
  printf("%d,%.7f,%d,%c,%s,%d,%d,%.6f,%.6f,%.6f,%.7f,%.3f,%d,%.4f,%.4f,%.4f,%.6f,%.6f,%.6f,%.6f\n",
    index,index/24.f,i,65+shot,port?"portrait":"landscape",W,H,cam.cx,cam.h,cam.cz,cam.ang,cam.f,W/2,cam.hor,cam.mx,cam.my,cam.dep*180/pi,cam.cy,gust(T),chop(T));
 }
}
