#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00871a80.cpp"
#else
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_ASSERT_DEAD_ARM

#define FABLE_RETAIL_ACTION_EVENT_PARTICLE_PASS32
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_TINT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_STLP_MAP
#include "fable_assert.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCarrying.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCreatureActionEvents.h"
#include "engine/ThingAlive.h"

#include "engine/CCreatureActionBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCWeapon.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefPointer.h"


#endif
#include "engine/CDefinitionManager.h"
namespace event = NCreatureAction;
namespace ga = NGraphicAppearance;
static unsigned long ev[12], actor[160], carried[160], particle[160], carry[12], weapon_component[12],
    appearance[2][8], def[2][32], effects[48], physics[48], emitter[144], action_mem[160];
static unsigned long map_source[2], map_weapon[2];
static void* physics_vt[75];
static C3DVector pos[2];
static unsigned char orientation[24];
static unsigned cases,checks,errors,active,attach_mode,weapon_mode,effect_mode;
static bool add, moved, turned, attached, seen_helper, seen_dummy, resolving, deleting;
static unsigned flags_;
static unsigned long& field(unsigned long* mem,unsigned off) { return mem[off/4]; }
#define REQUIRE(v) do {++checks; if (!(v)) {++errors; if(errors<12)printf("case %u failed line %d\n",cases,__LINE__);}} while(0)
static void* chosen() { return active?(void*)carried:(void*)actor; }
static float marker() { return (flags_&4)?7.0f:((flags_&2)?8.0f:9.0f); }
const char CCharString::NullChar=0;
CCharString::CCharString(const char* str,long length):PStringData(0) {
    REQUIRE(str && strcmp(str,"CSpecialEffectsDef")==0 && length==-1);
}
CCharString::~CCharString() {}
unsigned long FABLE_FASTCALL CCRC::Calc(unsigned long seed,const void* data,unsigned long length) {
    REQUIRE(seed==0 && data && length==0 && resolving);return 47;
}
typedef std::pair<const unsigned long,long> Entry;
typedef std::_Rb_tree<unsigned long,Entry,std::_Select1st<Entry>,std::less<unsigned long>,std::allocator<Entry> > EffectTree;
static unsigned long found_node[8];
namespace std {
template<> EffectTree::const_iterator EffectTree::find(const unsigned long& k) const {
    REQUIRE(k==47 && this==(void*)((unsigned char*)effects+0x28));
    found_node[4]=47;found_node[5]=effect_mode==2?0:21;
    return effect_mode==1?end():EffectTree::const_iterator((std::_Rb_tree_node<Entry>*)found_node);
}
}
static unsigned long info[2];
static void* definition_table[25];
static const CDefClassBase::CSubDefInfo* FABLE_FASTCALL lookup_definition(const CDefClassBase* self,void*,const CCharString&) {
    REQUIRE(self==(void*)def[active]);resolving=true;info[0]=38;
    return effect_mode?(const CDefClassBase::CSubDefInfo*)info:0;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    REQUIRE(this==(void*)action_mem && index==38);
    CDefPointer<CDefClassBase> out;
    ++effects[1];*(void**)&out=effects;return out;
}
CThing* CTCCarrying::GetThingInPrimarySlot() const {
    REQUIRE(this==(void*)carry && weapon_mode>=2);
    return weapon_mode==2?0:(CThing*)carried;
}
const C3DVector& CThing::GetPos() const {
    REQUIRE(this==chosen());return pos[active];
}
CThing* FABLE_FASTCALL CTCDParticleEmitter::Create(long which,const C3DVector& value,bool flag) {
    REQUIRE(which==21 && !flag && &value==&pos[active]);return effect_mode==3?0:(CThing*)particle;
}
void CCreatureActionBase::AddDependentThing(CThing& item) {
    REQUIRE(this==(void*)action_mem && &item==(void*)particle);add=true;
}
bool ga::CTCGraphicAppearance::HasHelperPoint(const CCharString& name) const {
    REQUIRE(this==(void*)appearance[active] && (const void*)&name==(unsigned char*)ev+0x18);seen_helper=true;return attach_mode!=2;
}
bool ga::CTCGraphicAppearance::HasDummyObject(const CCharString& name) const {
    REQUIRE(this==(void*)appearance[active] && (const void*)&name==(unsigned char*)ev+0x18);seen_dummy=true;return true;
}
bool ga::CTCGraphicAppearance::GetHelperPoint(const CCharString& name,long index,unsigned long mode,C3DVector& point,float f) const {
    REQUIRE(this==(void*)appearance[active] && (const void*)&name==(unsigned char*)ev+0x18 && index==0 && mode==0 && f==1);
    point.X=marker();return attach_mode!=2;
}
bool ga::CTCGraphicAppearance::GetDummyObject(const CCharString& name,long index,unsigned long mode,C3DVector& point,CRightHandedSet& rhs,float f) const {
    REQUIRE(this==(void*)appearance[active] && (const void*)&name==(unsigned char*)ev+0x18 && index==0 && mode==0 && f==1);
    point.X=marker();memcpy(&rhs,orientation,sizeof(orientation));return attach_mode!=2;
}
static const CRightHandedSet& FABLE_FASTCALL GetRH(const CTCPhysicsBase* self,void*) {
    REQUIRE(self==(void*)physics);return *(const CRightHandedSet*)orientation;
}
CRightHandedSet::CRightHandedSet(const CRightHandedSet& rhs) {memcpy(this,&rhs,sizeof(*this));}
void CTCDParticleEmitter::SetEmitterPosition(const C3DVector& point) {
    REQUIRE(this==(void*)emitter && point.X==marker() && add);moved=true;
}
void CTCDParticleEmitter::SetEmitterOrientation(const CRightHandedSet& rhs) {
    REQUIRE(this==(void*)emitter && !memcmp(&rhs,orientation,sizeof(orientation)) && moved);turned=true;
}
void CTCDParticleEmitter::AttachToThing(CThing& who,long f,const CCharString& name,long index,float offset) {
    REQUIRE(this==(void*)emitter && &who==chosen() && f==(long)(flags_|0x20));
    REQUIRE((const void*)&name==(unsigned char*)ev+0x18 && index==0 && offset==0 && add);attached=true;
}
int main() {
    unsigned flag_choices[]={0,2,4,6};
    physics_vt[72]=(void*)GetRH;physics[0]=(unsigned long)physics_vt;
    ((float*)physics)[3]=9.0f;memset(orientation,0x39,sizeof(orientation));
    for(weapon_mode=0;weapon_mode<6;++weapon_mode)
    for(effect_mode=0;effect_mode<5;++effect_mode)
    for(unsigned fi=0;fi<4;++fi)
    for(attach_mode=0;attach_mode<3;++attach_mode) {
        flags_=flag_choices[fi];active=weapon_mode==5;memset(ev,0,sizeof(ev));memset(actor,0,sizeof(actor));memset(carried,0,sizeof(carried));
        field(ev,0xc)=(unsigned long)actor;field(ev,0x14)=flags_;((unsigned char*)ev)[0x20]=weapon_mode>0;
        ((unsigned char*)ev)[0x21]=attach_mode!=0;
        field(actor,0x28)=weapon_mode>=2?0x40:0;field(carried,0x28)=active?0x100:0;((unsigned char*)carried)[0x91]=weapon_mode==3;
        map_source[0]=0x46;map_source[1]=(unsigned long)carry;field(actor,0x44)=(unsigned long)map_source;field(actor,0x48)=(unsigned long)(map_source+2);
        map_weapon[0]=0x48;map_weapon[1]=(unsigned long)weapon_component;field(carried,0x44)=(unsigned long)map_weapon;field(carried,0x48)=(unsigned long)(map_weapon+2);
        field(actor,0x64)=(unsigned long)appearance[0];field(carried,0x64)=(unsigned long)appearance[1];
        definition_table[14]=(void*)lookup_definition;
        def[0][0]=def[1][0]=(unsigned long)definition_table;
        def[0][7]=def[1][7]=(unsigned long)action_mem;
        field(actor,0x70)=(unsigned long)def[0];field(carried,0x70)=(unsigned long)def[1];
        field(actor,0x60)=field(carried,0x60)=(unsigned long)physics;field(particle,0x28)=0x800;field(particle,0x5c)=(unsigned long)emitter;
        effects[1]=1;add=moved=turned=attached=seen_helper=seen_dummy=resolving=deleting=false;
        ((event::CActionEventTriggerParticle*)ev)->event::CActionEventTriggerParticle::Dispatch(*(CCreatureActionBase*)action_mem);
        bool run=effect_mode==4;
        REQUIRE(resolving && effects[1]==1 && add==run && attached==(run && attach_mode==0));
        REQUIRE(seen_helper==(effect_mode>=3 && (flags_&4)!=0));
        REQUIRE(seen_dummy==(effect_mode>=3 && (flags_&2)!=0 && (!(flags_&4) || attach_mode!=2)));
        bool drop=run && attach_mode!=0 && (!flags_ || attach_mode!=2);
        REQUIRE(moved==drop && turned==(drop && !(flags_&4)));
        REQUIRE(field(ev,0x14)==(attached?flags_|0x20:flags_));++cases;
    }
    printf("00871a80_TEST %s cases=%u checks=%u errors=%u\n",errors?"FAIL":"PASS",cases,checks,errors);return errors!=0;
}
