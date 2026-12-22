// Minimal motion report made in the same pass as the lens survey. Retain the
// 3-D trajectories to permit inspection independently of the final projection.
FILE* physical;
void auditPose(int index,int view){
  if(T>=AFTERMATH_T)return;
  Form skeleton{};
  if(T<29){
   haul.pose();skeleton=haul.body;
  }else if(T<58.58f){
   act.pose();skeleton=act.body;
  }else if(T>61.02f&&T<63.04f)skeleton=survivor();
  else return;
  auto& a=skeleton;
  auto add=[&](const char* name,V p){
    P q=pv(p);
    fprintf(physical,"%d,%d,%.6f,%d,%s,%.6f,%.6f,%.6f,%.6f,%.3f,%.3f\n",
      index,frame,T,view,name,p.x,p.y,p.z,p.y-level(p),q.x,q.y);
  };
  add("head",a.skull);add("hip",a.hip);add("neck_base",a.top);
  for(int j:{0,1}){
    add(j?"shoulder1":"shoulder0",a.shoulder[j]);
    add(j?"elbow1":"elbow0",a.elbow[j]);
    add(j?"hand1":"hand0",a.hand[j]);
    add(j?"leg1":"leg0",a.leg[j]);
    add(j?"knee1":"knee0",a.knee[j]);
    add(j?"foot1":"foot0",a.foot[j]);
  }
  if(shot==2&&T>=15.55&&T<17.094)add("catch",haul.fish0);
  if(shot==2&&T>17.42&&T<=splashT)add("release",haul.fish1);
  if(T>61.025f&&T<63.04f){add("float",freeFloat());add("rope_grab",ropeGrab(T));}
  if(T>=34.49f&&T<48.71f){add("shaft",act.grip);add("blade",act.blade);}
}
