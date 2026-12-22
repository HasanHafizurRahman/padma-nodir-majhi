#include "ranges.h"
// Each segment is shot at real-time speed. The edit skips over time between setups.
constexpr int total=1320, nShots=11;
constexpr int ed[]={0,162,264,450,582,714,816,948,1014,1056,1122,1320};
constexpr int world[]={0,240,342,696,864,1104,1302,1464,1644,1776,1962};
inline int cutID(int f){return clamp(int(upper_bound(ed,ed+nShots,f)-ed)-1,0,nShots-1);}
inline float playtime(int f){int a=cutID(f);
 // J and K are one camera rise. Keep the earlier sound offsets for the stems.
 if(a>=9)return (world[10]+f-ed[10])/24.f;
 return (world[a]+f-ed[a])/24.f;}
