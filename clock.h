#include "ranges.h"
// Phase 6A: 44 s (1,056 frames at 24 fps), single-night timeline with a 4 s empty-water hold
// and a third ending knock before hard cut to black.
constexpr int total=1314, nShots=11;
constexpr int ed[]={0,162,264,450,582,714,816,948,1092,1134,1242,1314};
constexpr int world[]={0,240,342,696,864,1104,1302,1464,1680,1896,2004};
constexpr float DISAPPEAR_T=63.f;
constexpr float HOLD_END_T=67.f;
constexpr float AFTER_SHOT_T=79.f;
constexpr float KNOCK_END_1=84.f+2.f/24.f;
constexpr float KNOCK_END_2=84.f+11.f/24.f;
constexpr float KNOCK_END_3=85.f+14.f/24.f;
constexpr float CUT_BLACK_T=86.f;
constexpr float FILM_END_T=86.5f;
inline int cutID(int f){return clamp(int(upper_bound(ed,ed+nShots,f)-ed)-1,0,nShots-1);}
inline float playtime(int f){int a=cutID(f);
 // J and K share one continuous night-aftermath clock.
 if(a>=9)return (world[9]+f-ed[9])/24.f;
 return (world[a]+f-ed[a])/24.f;}
