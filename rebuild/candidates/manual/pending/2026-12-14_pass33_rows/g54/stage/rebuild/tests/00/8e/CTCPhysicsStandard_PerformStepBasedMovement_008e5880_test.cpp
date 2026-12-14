#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
// Inline-budget: the initial step count expands. The two response paths call the same helper.
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_STEP_DISTANCE_PASS32
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_FLAGS
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_IMPULSE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CPHYSICSCOLLIDERESPONSE_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C3DVECTOR

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_STRONGESTTHEME
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_THING_TYPE_IDS
#include "engine/ECollideType.h"
#include "engine/CThing.h"
#include "engine/CPhysicsCollideResponse.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPhysicsStandard.h"
#include "engine/CThingManager.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorldMap.h"
#include "engine/CEngineThemeDef.h"
#include <stdio.h>
#include <string.h>

extern const float DELTA_NOTIONAL_ZERO=0.0001f;
float g_fStepBasedMovementStepSize=0.15f;
struct MotionProbe : CTCPhysicsStandard {
    static void checkDependencies();
    void move(std::vector<CThing*>& list, C3DVector& p) { PerformStepBasedMovement(list,p); }
};
template<class T> union Image {
    double alignment;
    unsigned char storage[sizeof(T)];
    T* clear() { memset(storage,0,sizeof(storage)); return reinterpret_cast<T*>(storage); }
};
static Image<MotionProbe> motion;
static Image<CThing> parent, object;
static Image<CTCPhysicsBase> obstacle;
static Image<CWorldMap> grid;
static Image<CGameDefinitionManager> defs;
static Image<CEngineThemeDef> surface;
static MotionProbe* subject;
static CTCPhysicsBase* other;
static CThing *owner,*thing;
static CEngineThemeDef* theme;
static int errors, checks, scenario;
static bool landscape, hit, cause, cylinder, impulse, inside, touch;
static int height, normal, tested, interactions, impulses, responses, contacts, finishes, lookups, slope, groundTests;
static void expect(bool b,int line) {
    ++checks;
    if(!b && ++errors<6) printf("case %d line %d\n",scenario,line);
}
#define CHECK(b) expect((b),__LINE__)
static bool nearValue(float a,float b){return fabs(a-b)<0.00001;}
static void set(C3DVector& p,float x,float y,float z){p.X=x;p.Y=y;p.Z=z;}
static bool __fastcall terrain(MotionProbe* self,void*) { CHECK(self==subject);return landscape; }
static bool __fastcall contact(MotionProbe* self,void*,const CTCPhysicsBase& target,const C3DVector& start,
    const C3DVector& finish,CPhysicsCollideResponse& r)
{
    CHECK(self==subject && &target==other);
    ++tested;
    if (!hit) return false;
    set(r.CollideNormal,1,0,normal?1.0f:0.0f);
    set(r.CollidePos,finish.X,finish.Y,height==0?start.Z:(height==1?start.Z-1:finish.Z+1));
    r.Friction=-4;
    return true;
}
static bool __fastcall ground(MotionProbe* self,void*,const C3DVector& end,CPhysicsCollideResponse& r)
{
    CHECK(self==subject); ++groundTests;
    if(!touch)return false;
    set(r.CollideNormal,0,0,1); set(r.CollidePos,end.X,end.Y,6);
    r.Friction=-2;
    return true;
}
static void __fastcall notify(CThing* self,void*,ECollideType type,const C3DVector& p,const C3DVector& n,CThing* t)
{
    ++contacts;
    CHECK(self==owner && type==COLLIDE_TYPE_MAP && !t && n.Z==1 && p.Z==6);
}
inline bool CTCPhysicsStandard::IsCollisionWithThingToCauseResponse(const CTCPhysicsBase& target) const
{
    CHECK(this==subject && &target==other && hit);
    return cause;
}
inline bool CTCPhysicsBase::IsPhysicsMeshTypeCylinder() const { CHECK(this==other);return cylinder; }
inline void CTCPhysicsBase::ModifyResponseForNearVerticalSlopes(CPhysicsCollideResponse& r) const
{
    CHECK(this==subject && r.Friction==1); ++slope;
}
inline bool CTCPhysicsBase::ImpulseRespondToCollisonWithCylinder(const CPhysicsCollideResponse& r,C3DVector& v) const
{
    CHECK(this==subject && r.Friction==1);
    ++impulses;
    if(impulse)set(v,0,0,0);
    return impulse;
}
inline void CTCPhysicsBase::RespondToCollision(const CPhysicsCollideResponse& r,C3DVector& v) const
{
    CHECK(this==subject);
    CHECK(r.Friction==(r.CollidePos.Z==6?(inside?0.375f:0):1));
    ++responses; set(v,0,0,0);
}
inline void CTCPhysicsStandard::UpdateCollisionGameInteractions(CThing& t,const CPhysicsCollideResponse& r)
{
    CHECK(this==subject && &t==thing && r.Friction==(cause?1:-4)); ++interactions;
}
inline void CTCPhysicsBase::UpdateCollisionGroundIneractions(const C3DVector& p)
{
    CHECK(this==subject && p.Z==6 && contacts==1); ++finishes;
}
inline const CWorldMap& CTCBase::PeekWorldMap() const { CHECK(this==subject);return *grid.clear(); }
inline const CGameDefinitionManager& CTCBase::GetDefinitionManager() const { CHECK(this==subject);return *defs.clear(); }
inline bool CWorldMap::IsPosInMap(const C3DVector& p) const { CHECK(p.Z==6);return inside; }
inline long CWorldMap::GetStrongestEngineThemeAt(const C3DVector& p,long& power) const
{
    CHECK(inside && p.Z==6); power=12; return 77;
}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const
{
    CHECK(index==77); ++lookups;
    CDefPointer<const CDefClassBase> result;
    result.Object=theme; ++theme->IVRefCount;
    return result;
}

static void exercise(int flags,int step,int side)
{
    ++scenario;
    subject=motion.clear(); owner=parent.clear(); thing=object.clear(); other=obstacle.clear();
    theme=surface.clear(); theme->Friction=0.375f; theme->IVRefCount=3;
    void* vtable[93]={0}; void* callbacks[42]={0};
    vtable[59]=(void*)terrain; vtable[90]=(void*)contact; vtable[92]=(void*)ground;
    callbacks[41]=(void*)notify;
    *reinterpret_cast<void***>(subject)=vtable;
    *reinterpret_cast<void***>(owner)=callbacks;
    *reinterpret_cast<CThing**>(motion.storage+4)=owner;
    *reinterpret_cast<CTCPhysicsBase**>(object.storage+0x60)=other;
    bool player=(flags&1)!=0, present=(flags&2)!=0;
    *reinterpret_cast<unsigned long*>(parent.storage+0x10)=player?THING_TYPE_PLAYER_CREATURE:0;
    landscape=(flags&4)!=0; hit=(flags&8)!=0; cause=(flags&16)!=0;
    cylinder=(flags&32)!=0; impulse=(flags&64)!=0;
    touch=(flags&128)!=0;inside=(flags&256)!=0;normal=(flags&512)!=0;
    height=side;
    tested=interactions=impulses=responses=contacts=finishes=lookups=slope=groundTests=0;
    C3DVector p; set(p,1,2,3);
    C3DVector& speed=*reinterpret_cast<C3DVector*>(motion.storage+0x28);
    const float distances[]={0,0.00005f,0.1f,0.15f,0.54f,0.1f};
    float d=distances[step];
    bool vertical=step==5;
    set(speed,vertical?0:d,0,vertical?d:0);
    motion.storage[0x84]=0xb2;
    std::vector<CThing*> list;
    if(present)list.push_back(thing);
    subject->move(list,p);
    bool direct=!present && !landscape;
    int steps=direct?0:(step<2?0:(step==4?3:1));
    bool objectHit=steps && present && hit;
    bool push=objectHit && cause && cylinder && player;
    bool rejected=player && vertical && !normal && side!=0;
    bool stopped=objectHit && cause && (push?impulse:!rejected);
    bool landed=steps && !stopped && landscape && touch;
    // A rejected cylinder impulse leaves speed unchanged. On the second
    // contact the remaining count falls from three to two (one step taken).
    int runs=stopped || landed?1:(push && steps==3?2:steps);
    CHECK(tested==(present?runs:0) && interactions==(objectHit?runs:0));
    CHECK(impulses==(push?runs:0) && slope==(objectHit && cause?runs:0));
    CHECK(responses==int(landed || (stopped && !push)));
    CHECK(contacts==int(landed) && finishes==int(landed) && lookups==int(landed && inside));
    CHECK(groundTests==(landscape && !stopped?runs:0));
    CHECK(motion.storage[0x84]==(direct || landed?0xb2:0xa2));
    float delta=direct?d:(stopped?0:(step==4?0.15f:d)*runs);
    CHECK(nearValue(p.X,vertical?1:1+delta) && p.Y==2 && nearValue(p.Z,landed?6:(vertical?3+delta:3)));
    CHECK(nearValue(speed.X+speed.Z,landed || stopped?0:d) && speed.Y==0 && theme->IVRefCount==3);
}
template<class Member> static void dependency(Member method) { CHECK(method != 0); }
void MotionProbe::checkDependencies()
{
    dependency(&MotionProbe::IsCollisionWithThingToCauseResponse);
    dependency(&MotionProbe::IsPhysicsMeshTypeCylinder);
    dependency(&MotionProbe::ModifyResponseForNearVerticalSlopes);
    dependency(&MotionProbe::ImpulseRespondToCollisonWithCylinder);
    dependency(&MotionProbe::RespondToCollision);
    dependency(&MotionProbe::UpdateCollisionGameInteractions);
    dependency(&MotionProbe::UpdateCollisionGroundIneractions);
    dependency(&MotionProbe::PeekWorldMap);
    dependency(&MotionProbe::GetDefinitionManager);
    dependency(&CWorldMap::IsPosInMap);
    dependency(&CWorldMap::GetStrongestEngineThemeAt);
}
int main()
{
    MotionProbe::checkDependencies();
    for(int flags=0;flags<1024;++flags)
        for(int step=0;step<6;++step)
            for(int side=0;side<3;++side) exercise(flags,step,side);
    printf("%d scenarios, %d checks, %d failures\n",scenario,checks,errors);
    if(!errors) puts("008e5880_TEST PASS");
    return errors!=0;
}
