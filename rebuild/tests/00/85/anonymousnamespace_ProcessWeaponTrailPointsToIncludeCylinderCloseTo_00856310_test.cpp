#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <math.h>
#include <string.h>
// Compile the anonymous member in the test translation unit exactly once.
#include "00856310.cpp"
bool NGlobalConsole::GEnableCombatWeaponTrailExtension;
bool __fastcall GFAssertFailed(const char*, const char*, const char*, unsigned long) { return false; }
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
static C3DVector location;
#define FABLE_RETAIL_CTHING_POSITION_OWNER_PASS33
#include "engine/CThingPosition.h"
static void apply(TrailList& list,const CThing& thing)
{
    ProcessWeaponTrailPointsToIncludeCylinderCloseToCreatureAxis(list,thing);
}
static bool close(float actual,double expected)
{
    return fabs(double(actual)-expected)<0.00003*(1.0+fabs(expected));
}
static bool point_matches(const C3DVector& a,const double b[3])
{
    return close(a.X,b[0])&&close(a.Y,b[1])&&close(a.Z,b[2]);
}
static bool case_matches(const TrailPoint& before,const TrailPoint& after)
{
    double first[3]={before.first.X,before.first.Y,before.first.Z};
    double last[3]={before.second.X,before.second.Y,before.second.Z};
    double dx=last[0]-first[0],dy=last[1]-first[1];
    double xy2=dx*dx+dy*dy;
    if(NGlobalConsole::GEnableCombatWeaponTrailExtension && xy2>DELTA_NOTIONAL_ZERO) {
        double projection=((location.X-first[0])*dx+(location.Y-first[1])*dy)/xy2;
        if(projection<0 || projection>1) {
            double* end=projection<0?first:last;
            double closest[3];
            for(int j=0;j<3;++j) closest[j]=first[j]+projection*(last[j]-first[j]);
            for(int j=0;j<3;++j) end[j]=closest[j];
        }
    }
    return point_matches(after.first,first)&&point_matches(after.second,last);
}
int main()
{
    unsigned long creature_data[(sizeof(CThing)+3)/4]={0};
    const CThing& creature=*reinterpret_cast<CThing*>(creature_data);
    static const float coords[][6]={
        {0,0,0,0,0,3},{0,0,1,0.005f,0,-3},{0,0,1,0.011f,0,-3},{-2,0,3,2,0,-1},
        {1,-3,0,1,2,5},{0,0,-2,2,2,5},{3,-2,4,1,3,-5},{-2,1,1,3,2,-6}};
    unsigned checked=0;
    for(int active=0;active<=1;++active)for(int length=0;length<=8;++length)
      for(int px=-4;px<=4;++px)for(int py=-4;py<=4;++py)for(int pz=0;pz<2;++pz) {
       NGlobalConsole::GEnableCombatWeaponTrailExtension=active!=0;
       location.X=float(px);location.Y=float(py);location.Z=pz?250.0f:-5.0f;
       TrailPoint before[8],after[8]; 
       for(int i=0;i<8;++i) {
           before[i].first=C3DVector(coords[i][0],coords[i][1],coords[i][2]);
           before[i].second=C3DVector(coords[i][3],coords[i][4],coords[i][5]);
           after[i]=before[i];
       }
       TrailPoint* slots[3]={after,after+length,after+8};
       TrailList& list=*reinterpret_cast<TrailList*>(slots);
       unsigned long storage[(sizeof(CTCPhysicsBase)+3)/4]={0};
       CTCPhysicsBase* physics=active?reinterpret_cast<CTCPhysicsBase*>(storage):0;
       memcpy(creature_data+0x60/4,&physics,sizeof(physics));
       memcpy(storage+3,&location,sizeof(location));
       apply(list,creature);
       
       for(int j=0;j<8;++j) {
           if(j<length && !case_matches(before[j],after[j])){printf("position %d %d segment %d\n",px,py,j);return 1;}
           if(j>=length && memcmp(&before[j],&after[j],sizeof(TrailPoint)))return 1;
       }
       ++checked;
      }
    printf("%u cases\n00856310_TEST PASS\n",checked);return 0;
}
