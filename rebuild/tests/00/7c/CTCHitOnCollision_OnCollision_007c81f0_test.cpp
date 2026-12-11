// Test for 0x007C81F0 CTCHitOnCollision::OnCollision (Codex pass 32 test; C32X port to the repo contract: the verifier links the test with
//   the row object only, and a test carries no linker pragma). Changes, the checks and the 4096 x 2 case loop unchanged:
//   1. FABLE_TEST_LINK_SUBJECT: the declarations come from the shared headers (the row's own defines), the row is linked.
//   2. CHitParameters' map / augmentation-vector members are modelled as the header's raw 12-byte storage here (DAMAGEMAP / AUGMENTATIONS
//      off, ADDDAMAGE on for AddDamageWithAttribute): the layout is the same, and the test's ~CHitParameters (the row calls it out of line,
//      0x00789358) then destroys no member. It replaces the linker-alias on ??1CHitParameters.
//   3. The row's out-of-line std::map<EDamageAttribute,float> constructor is defined as an explicit member specialization (was a
//      linker-alias on ??0?$map...).
//   4. The unused FABLE_TEST_REAL_APPEND arm (a linker-alias on _M_insert_overflow) is dropped.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "007c81f0.cpp"
#else
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_VIRTUALS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL_VIRTUALS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CHITPARAMETERS_HIT_CTOR
#define FABLE_RETAIL_CHITPARAMETERS_SETWEAPON
#define FABLE_RETAIL_CHITPARAMETERS_SETBLOCKABLE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS
#define FABLE_RETAIL_CHITPARAMETERS_ADDDAMAGE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CTCPhysicsBase.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
// The mapped 00789238 constructor is a size-optimised, frame-pointer owner.
#include "engine/CHitParameters.h"
#pragma optimize("", on)
#include "engine/CTCSolidToThing.h"
#include "engine/CTCHitOnCollision.h"
#include "stlport/fable_algorithm.h"
#include "engine/EDamageAttribute.h"
#include "stlport/fable_map.h"

#endif

static unsigned long owner[96], subject[96], component[16], physics[100], action[16], solid[4];
static void* thing_table[68];
static void* physics_table[71];
static void* action_table[16];
static unsigned long pairs[4];
static CThingGameObject* list[6];
static C3DVector owner_pos, subject_pos, hit_at, contact_normal;
static int direction, state, checks, errors, cases, hits, adds, recorded, solid_calls, destroyed;
static int direction_calls, half_turns, param_writes, base_sets, damage_ctor, got_name;
static unsigned long& field(void* ptr, unsigned offset) { return ((unsigned long*)ptr)[offset/4]; }
static unsigned char& flag(void* ptr,unsigned offset) { return ((unsigned char*)ptr)[offset]; }
#define VERIFY(expr) do { ++checks; if (!(expr)) { if(errors<3) printf("failed line %d state %d\n",__LINE__,state); ++errors; } } while(0)
static bool same(const C3DVector& a,const C3DVector& b) { return a.X==b.X && a.Y==b.Y && a.Z==b.Z; }
unsigned long GFastOneOverSqrtTable[128];
const C3DVector& CThing::GetPos() const {
    VERIFY(this==(void*)owner || this==(void*)subject);
    return this==(void*)owner ? owner_pos : subject_pos;
}
void C3DVector::RotateXY(float turns) {
    if (turns==-0.25f) { VERIFY(X==1 && Y==0);X=0;Y=1;++direction_calls; }
    else { VERIFY(turns==0.5f && X==0 && Y==1);Y=-1;++half_turns; }
}
static C3DVector* __fastcall facing(void* self,void*,C3DVector* output) {
    VERIFY(self==(void*)physics);*output=C3DVector(1,0,0);return output;
}
static bool __fastcall striking(const void* self,void*) {
    VERIFY(self==(void*)action);return (state&16)!=0;
}
CBaseIntelligentPointer::CBaseIntelligentPointer() { field(this,4)=0; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { field(this,4)=(unsigned long)item;++base_sets; }
const char CCharString::NullChar=0;
CCharString::CCharString(const char* value,long length):PStringData(0) {
    VERIFY(value && strcmp(value,"CTCSolidToThing")==0 && length==-1);++got_name;
}
CCharString::~CCharString() {}
void CHitParameters::SetWeapon(CThing& thing) {
    VERIFY(&thing==(void*)owner && field(this,0x54)==(unsigned long)owner && field(this,0x5c)==0);
    field(this,0x5c)=(unsigned long)&thing;++param_writes;
}
void CHitParameters::AddDamageWithAttribute(EDamageAttribute attribute,float amount) {
    VERIFY(attribute==0 && amount==7.5f && damage_ctor==1);++param_writes;
}
static void __fastcall hit(void* self,void*,CHitParameters& p) {
    VERIFY(self==(void*)subject && param_writes==2 && base_sets==2);++hits;
    VERIFY(field(&p,0x54)==(unsigned long)owner && field(&p,0x5c)==(unsigned long)owner);
    VERIFY(flag(&p,0)==1 && flag(&p,1)==1 && flag(&p,0x1a)==1 && flag(&p,0x1c)==!!(state&64));
    C3DVector expected_direction=contact_normal, expected_position=hit_at;
    if (state&32) {
        expected_direction=C3DVector(0,(float)-direction,0);
        expected_position=C3DVector(subject_pos.X, subject_pos.Y+expected_direction.Y,subject_pos.Z);
    }
    VERIFY(same(p.GetHitPosition(),expected_position));VERIFY(same(p.GetHitDirection(),expected_direction));
    flag(&p,0x26)=(state&128)!=0;flag(&p,0x27)=(state&256)!=0;
}
CTCBase* CThing::AddTC(const CCharString&,bool activate,const CTCParamsBase* params) {
    VERIFY(this==(void*)owner && !activate && params==0 && got_name==1);++adds;
    if(state&2048) field(owner,0x28)|=1u<<13;
    return (CTCBase*)solid;
}
void CTCSolidToThing::AddThingNotSolidTo(const CThing* thing) {
    VERIFY(this==(void*)solid && thing==(void*)subject);++solid_calls;
}
namespace std {
template<> map<EDamageAttribute,float>::map() : _M_t(less<EDamageAttribute>(), allocator<pair<const EDamageAttribute,float> >())
{ memset(this,0,12);++damage_ctor; }
}
CHitParameters::~CHitParameters() { VERIFY(this && hits==1);++destroyed; }
namespace std {
template<> void vector<CThingGameObject*>::push_back(CThingGameObject* const& x) {
    VERIFY(x==(void*)subject && hits==1 && _M_finish < _M_end_of_storage._M_data);
    *_M_finish++=x; ++recorded;
}
}
int main() {
    action_table[15]=(void*)striking;thing_table[65]=(void*)hit;physics_table[70]=(void*)facing;
    for (int i=0;i<128;++i) GFastOneOverSqrtTable[i]=255;
    for(state=0;state<4096;++state) for(direction=-1;direction<=1;direction+=2) {
        memset(owner,0,sizeof(owner));memset(subject,0,sizeof(subject));memset(component,0,sizeof(component));
        field(component,4)=(unsigned long)owner;field(physics,0)=(unsigned long)physics_table;
        field(owner,0x60)=(unsigned long)physics;field(action,0)=(unsigned long)action_table;
        field(subject,0)=(unsigned long)thing_table;field(subject,0x100)=state&8?(unsigned long)action:0;
        flag(subject,0x6c)=state&1?8:0;
        flag(component,0x18)=!!(state&4);flag(component,0x19)=!!(state&64);
        flag(component,0x1a)=!!(state&512);flag(component,0x1b)=!!(state&32);
        *(float*)((unsigned char*)component+0x1c)=7.5f;
        list[0]=0;list[1]=state&2 ? (CThingGameObject*)subject : (CThingGameObject*)owner;
        field(component,12)=(unsigned long)list;field(component,16)=(unsigned long)(list+2);
        field(component,20)=(unsigned long)(list+6);
        if (state&1024) field(owner,0x28)=1u<<13;
        pairs[0]=77;pairs[1]=(unsigned long)solid;pairs[3]=0;
        field(owner,0x44)=(unsigned long)pairs;field(owner,0x48)=(unsigned long)(pairs+2);
        owner_pos=C3DVector(3,4,5);subject_pos=C3DVector(3,4+(float)direction,5);
        hit_at=C3DVector(-5,0,-3);contact_normal=C3DVector(0.5f,0,-0.75f);
        hits=adds=recorded=solid_calls=destroyed=direction_calls=half_turns=param_writes=base_sets=damage_ctor=got_name=0;
        ((CTCHitOnCollision*)component)->OnCollision(hit_at,contact_normal,*(CThing*)subject);
        bool expected=(state&1) && !(state&2) && !((state&4) && (state&8) && (state&16));
        bool remember=expected && ((state&512) || !(state&(128|256)));
        VERIFY(hits==int(expected) && destroyed==int(expected) && damage_ctor==int(expected));
        VERIFY(direction_calls==int(expected && (state&32)));
        VERIFY(half_turns==int(expected && (state&32) && direction>0));
        #ifndef FABLE_TEST_REAL_APPEND
        VERIFY(recorded==int(remember));
#endif
        VERIFY(field(component,16)==(unsigned long)(list+2+remember));
        if(remember) VERIFY(list[2]==(void*)subject);
        VERIFY(adds==int(remember && !(state&1024)));VERIFY(solid_calls==int(remember && (state&(1024|2048))));
        ++cases;
    }
    printf("007c81f0_TEST %s cases=%d checks=%d errors=%d\n",errors?"FAIL":"PASS",cases,checks,errors);
    return errors!=0;
}