#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_RESET
#define FABLE_RETAIL_RANGED_COMBAT_FIXTURE_PASS27
#define FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCSOLIDTOTHING_CTOR_PASS23
#define FABLE_RETAIL_MISSILE_COMPONENT_LIFETIMES_PASS31
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTCWEAPON_GETMISSILELOADCARRYSLOT
#define FABLE_RETAIL_CTCWEAPON_GETCREATEDSHOTDEFGLOBALINDEX
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
// 008d5aa0 CCreatureAction_FireMissileWeapon::PerformAction
// Flags: /Gr
// Leaf: ?PerformAction@CCreatureAction_FireMissileWeapon@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_FIREMISSILEWEAPON
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_SETLOADED
#define FABLE_RETAIL_CTCMULTIARROW_VSLOTS3
#define FABLE_RETAIL_CTCMULTIARROW_RELEASESHOT
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISABLETOBEDEFLECTED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
#include "rebuild_abi.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCMultiArrow.h"
#include "engine/CTCSolidToThing.h"
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"
#include "engine/NThingShotHelpers.h"
#include "engine/CTCAnimatingObject.h"
#define FABLE_RETAIL_MISSILE_RELEASE_BODY_PASS31
#include "engine/CCreatureAction_FireMissileWeapon.h"
#include "engine/CWorld.h"
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#include "engine/CTCHeroRangedAttacks.h"

// FableWin public ?last_shoot_frame@@3JA and the same store after CWorld::GetFrame.
extern long last_shoot_frame;

void CCreatureAction_FireMissileWeapon::PerformAction()
{
    long framey = CWorld::GetFrame();
    last_shoot_frame = framey;
    if (IS_THING_ALIVE(PCreature)) {
        {
            CTCCarrying* ptc_carry;
            if (!PCreature->GetTC(&ptc_carry))
                return;
            CThing* pcarried_thing = ptc_carry->GetThingInPrimarySlot();
            if (!IS_THING_ALIVE(pcarried_thing))
                return;
            CTCWeapon* ptc_weapon;
            if (!pcarried_thing->GetTC(&ptc_weapon))
                return;
            ptc_weapon->SetProjectileWeaponLoaded(false, 0);
        }
        PCreature->MakeNoise("SIMPLE_NOISE");
        CThing* pmissile = 0;
        CThing* pcarried_thing = 0;
        long global_index = -1;
        ReleaseMissile(&pmissile, &pcarried_thing, global_index);
        if (global_index) {
            long num_shots_to_create = 1;
            CTCMultiArrow* ptc_arrow = 0;
            if (PCreature->GetTC(&ptc_arrow) && ptc_arrow->GetShotsRemaining() > 0)
                num_shots_to_create = ptc_arrow->GetNumberInVolley();
            std::vector<std::pair<CThing*,CTCSolidToThing*> > shots_created;
            for (long c1 = 0; c1 < num_shots_to_create; ++c1) {
                CThing* pshot = 0;
                if (!pmissile) {
                    pshot = NThingShot::CreateShot(global_index, PCreature.Get(), pcarried_thing, PTarget.Get(),
                        ShotAccuracyPercentage, ShotDamageMultiplier, ShotBuildupTime, PSpecialShotDef, 0, 0);
                } else {
                    pshot = NThingShot::CreateShot(*pmissile, PCreature.Get(), pcarried_thing, PTarget.Get(),
                        ShotAccuracyPercentage, ShotDamageMultiplier, ShotBuildupTime, PSpecialShotDef, -1);
                    pmissile = 0;
                }
                if (IS_THING_ALIVE(pshot)) {
                    if (ptc_arrow && ptc_arrow->GetShotsRemaining() > 0) {
                        NThingShot::CTCShotDefinitionBase* ptc_orig_shot_def_base;
                        pshot->GetTC(&ptc_orig_shot_def_base);
                        CDefPointer<const CThingShotDef> pshot_def = ptc_orig_shot_def_base->GetPShotDef();
                        NThingShot::CTCShotDefinitionMultiArrow* ptc_shot =
                            GFDebugPDynamicCast(pshot->AddTC("CTCShotDefinitionMultiArrow",true,0), (NThingShot::CTCShotDefinitionMultiArrow*)0);
                        if (c1 == 0)
                            ptc_shot->SetStraightArrow(true);
                        ptc_shot->Init(pshot_def, PCreature.Get(), pcarried_thing, PTarget.Get(),
                            ShotAccuracyPercentage, ShotDamageMultiplier, ShotBuildupTime, PSpecialShotDef);
                        ptc_shot->SetCanBeDeflected(false);
                    }
                    NThingShot::CTCShotDefinitionBase* ptc_shot_defn;
                    pshot->GetTC(&ptc_shot_defn);
                    if (Decapitate)
                        ptc_shot_defn->SetDecapitate(true);
                    CTCSolidToThing* ptc_solid;
                    if (pshot->GetTC(&ptc_solid)) {
                        for (std::vector<std::pair<CThing*,CTCSolidToThing*> >::iterator it = shots_created.begin(); it != shots_created.end(); ++it) {
                            ptc_solid->AddThingNotSolidTo(it->first);
                            it->second->AddThingNotSolidTo(pshot);
                        }
                        shots_created.push_back(std::make_pair(pshot, ptc_solid));
                    }
                }
                if (ptc_arrow)
                    ptc_arrow->ReleaseShot();
            }
        }
    }
    ResetCreatureUseProjectileWeaponState();
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#define CHECK(x) do { if (!(x)) { printf("check %d at scene %d\n", __LINE__, scene); exit(1); } } while(0)
static int scene;
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) {}
CCharString::CCharString() : PStringData(0) {}

CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) {}
CTCBase::~CTCBase() {}
void CTCBase::OnSerialise(CPersistContext&, bool) {}
void CTCBase::OnRemove() {}
void CTCBase::ConstructFromParams(const CTCParamsBase&) {}
void CTCBase::OnCreate() {}
void CTCBase::InitialActivate() {}
void CTCBase::OnInitialActivate() {}
void CTCBase::RenderUpdate(float) {}
bool CTCBase::HasFrameUpdate() const { return false; }
void CTCBase::FrameUpdate() {}
void CTCBase::BulletTimeFrameUpdate() {}
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) {}
void CTCBase::Copy(const CTCBase&) {}
void CTCBase::OnDie() {}
void CTCBase::OnKill() {}
void CTCBase::OnLevelUnload() {}
void CTCBase::OnSetInLimbo(bool) {}
bool CTCBase::Validate(CCharString&) const { return true; }
bool CTCBase::IsFreeForDeletion() const { return true; }
bool CTCBase::IsSerialiseCreatable() const { return false; }
bool CTCBase::IsSerialisableForHeroState() const { return false; }
bool CTCBase::IsComponentSerialisable() const { return false; }
bool CTCBase::IsDriver() const { return false; }
bool CTCBase::IsCopyable() const { return false; }
void CTCBase::GlobalUpdate(bool) {}
void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) {}


using NThingShot::CTCShotDefinitionBase;
using NThingShot::CTCShotDefinitionMultiArrow;
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {delete PData;}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    if (!PData) PData = new CBaseObjectPointer;
    PData->object=item;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {return PData?PData->object:0;}
static const CCharString* activeName;
static const char* spelling;
CCharString::CCharString(const char* s,long len) : PStringData(0) {CHECK(len==-1 && !activeName);activeName=this;spelling=s;}
CCharString::~CCharString(){if (this==activeName) {activeName=0;spelling=0;}}
template<class Base> class Entity : public Base {
public:
    Entity(){memset(&this->UsingComponents,0,sizeof(this->UsingComponents));this->Dead=false;}
    void add(ETCInterfaceType k,CTCBase& c) {
        this->Components.push_back(std::make_pair(k,&c));
        this->UsingComponents[k]=true;
    }
    void enable(ETCInterfaceType k,bool b){this->UsingComponents[k]=b;}
    CTCBase** definitionSlot() {return &this->Components.LowerBound(TCI_SHOT_DEFINITION)->second;}
    void kill(bool flag){this->Dead=flag;}
};
class Definition : public CThingShotDef {
public:
    void Transfer(CPersistContext&) {abort();}
    void Copy(const CDefClassBase*) {abort();}
    unsigned long GetSizeofClass() { return sizeof(CThingShotDef); }
};
static Definition* expectedDef;
static int expectedReferences;
template<class T> class Component : public T {
public:
    Component(CThing& thing): T(thing) {}
    void prepareFlags() {this->Decapitate=false;this->CanBeDeflected=true;this->KnockDown=true;}
    bool isDecapitated() const {return this->Decapitate;}
    bool isDeflectable() const {return this->CanBeDeflected;}
    bool hasAdjacentFlag() const {return this->KnockDown;}
    void assignShot(const CThingShotDef* definition){this->PShotDef.Reset(definition);}
    ETCInterfaceType GetInterfaceType() const {abort();}
    CCharString GetClassTypeName() const {abort();}
};
CTCCarrying::CTCCarrying(CThing& thing):CTCBase(thing){}
CTCWeapon::CTCWeapon(CThing& thing):CTCBase(thing){}
CTCAnimatingObject::CTCAnimatingObject(CThing& thing):CTCBase(thing){}
CTCMultiArrow::CTCMultiArrow(CThing& thing):CTCBase(thing){}
CTCSolidToThing::CTCSolidToThing(CThing& thing):CTCBase(thing){}
CTCShotDefinitionBase::CTCShotDefinitionBase(CThing& thing):CTCBase(thing){}
CTCShotDefinitionBase::~CTCShotDefinitionBase(){}
CTCShotDefinitionMultiArrow::CTCShotDefinitionMultiArrow(CThing& thing):CTCShotDefinitionBase(thing){StraightArrow=false;}
CTCShotDefinitionMultiArrow::~CTCShotDefinitionMultiArrow(){}
CCreatureActionBase::~CCreatureActionBase(){}
CCreatureAction_FireMissileWeapon::CCreatureAction_FireMissileWeapon(CThingCreatureBase& creature,const CThing* target,
    float accuracy,float damage,float buildup,bool decapitate,CDefPointer<const CMeleeCombatAbilityDef> ability,long,long)
    : PTarget(target), ShotAccuracyPercentage(accuracy), ShotDamageMultiplier(damage), ShotBuildupTime(buildup), Decapitate(decapitate), PSpecialShotDef(ability) {
    PCreature.SetPItem((scene%7)==0?0:&creature);
}
CCreatureAction_FireMissileWeapon::~CCreatureAction_FireMissileWeapon(){}
static CThingCreatureBase* actor;
static CThing *item,*target,*missile,*shots[3];
static CTCSolidToThing* solids[3];
static CTCShotDefinitionBase* bases[3];
static CTCBase** definitionSlots[3];
static CTCShotDefinitionMultiArrow* extra[3];
static CTCMultiArrow* volley;
static int stage, salvos, remain, defIndex, slot, pattern, creates, pulls, resets, noises, unloads, anims, removed, releases, initCalls, disables, decaps, pairs, straight, nonStraight, numAdded;
static bool hasVolley, hasMissile, hasAnim, decap;
static bool linkedPair[3][3];
long last_shoot_frame;
long FABLE_FASTCALL CWorld::GetFrame(){return scene-11;}
CThing* CTCCarrying::GetThingInPrimarySlot() const {++pulls;return (stage==3 || (pulls==3 && scene%5==0))?0:item;}
CThing* CTCCarrying::GetThingInCarrySlot(long s) const {CHECK(s==slot);return hasMissile?missile:0;}
void CTCCarrying::RemoveThing(CThing& m) {CHECK(&m==missile);++removed;}
void CTCWeapon::SetProjectileWeaponLoaded(bool loaded,CThing* p){CHECK(!loaded && !p);++unloads;}
long CTCWeapon::GetMissileLoadCarrySlot() const{return slot;}
long CTCWeapon::GetCreatedShotDefGlobalIndex() const{return defIndex;}
void CTCAnimatingObject::PlayAnimation(const CCharString& n,long p,bool loop){CHECK(&n==activeName && !strcmp(spelling,"PROJECTILE_WEAPON_FIRE") && p==5 && !loop);++anims;}
void CThingCreatureBase::MakeNoise(const CCharString& n){CHECK(this==actor && &n==activeName && !strcmp(spelling,"SIMPLE_NOISE"));++noises;}
CTCHeroRangedAttacks::CTCHeroRangedAttacks(CThing& thing):CTCBase(thing){}
CTCHeroRangedAttacks::~CTCHeroRangedAttacks(){}
void CTCHeroRangedAttacks::OnCreate(){abort();}
void CTCHeroRangedAttacks::FrameUpdate(){abort();}
bool CTCHeroRangedAttacks::HasFrameUpdate()const{abort();}
ETCInterfaceType CTCHeroRangedAttacks::GetInterfaceType()const{return TCI_HERO_RANGED_ATTACKS;}
CCharString CTCHeroRangedAttacks::GetClassTypeName()const{abort();}
void CTCHeroRangedAttacks::CancelAimingWeapon(){++resets;}
void CCreatureAction_FireMissileWeapon::ResetCreatureUseProjectileWeaponState()
{
    if (IS_THING_ALIVE(PCreature)) {
        CThing* pmissile=0;
        CThing* pweapon;
        long def_index;
        ReleaseMissile(&pmissile,&pweapon,def_index);
        CTCHeroRangedAttacks* ptc_hero_ranged_attacks;
        if (PCreature->GetTC(&ptc_hero_ranged_attacks))
            ptc_hero_ranged_attacks->CancelAimingWeapon();
    }
}

static void args(CThing* who,CThing* weapon,const CThing* aim,float a,float dam,float b) {
    CHECK(who==actor && weapon==item && aim==target && a==0.25f && dam==1.5f && b==2.75f);
}
static CThing* produced(){CHECK(creates<3);int i=creates++;return (pattern==1 && i==0)?0:shots[i];}
CThing* FABLE_FASTCALL NThingShot::CreateShot(long idx,CThing* who,CThing* weapon,const CThing* aim,float a,float dam,float b,
    const CDefPointer<const CMeleeCombatAbilityDef>&,const C3DVector* p,const CRightHandedSet* rhs) {
    CHECK(idx==(defIndex<0?-1:defIndex) && !p && !rhs && (creates||!hasMissile||slot<0));args(who,weapon,aim,a,dam,b);return produced();
}
CThing* FABLE_FASTCALL NThingShot::CreateShot(CThing& m,CThing* who,CThing* weapon,const CThing* aim,float a,float dam,float b,
    const CDefPointer<const CMeleeCombatAbilityDef>&,long idx) {
    CHECK(&m==missile && creates==0 && hasMissile && slot>=0 && idx==-1);args(who,weapon,aim,a,dam,b);return produced();
}
CTCBase* CThing::AddTC(const CCharString& n,bool activate,const CTCParamsBase* params){
    CHECK(this==shots[creates-1] && &n==activeName && !strcmp(spelling,"CTCShotDefinitionMultiArrow") && activate && !params);
    ++numAdded; if(scene%3==1)*definitionSlots[creates-1]=extra[creates-1]; return extra[creates-1];
}
void CTCShotDefinitionBase::Init(CDefPointer<const CThingShotDef> def,CThing* who,CThing* weapon,const CThing* aim,float a,float dam,float b,const CDefPointer<const CMeleeCombatAbilityDef>&){
    CHECK(this==extra[creates-1] && (def.IsNull()==(expectedDef==0)));args(who,weapon,aim,a,dam,b);if (expectedDef) CHECK(def.GetRefCount()==unsigned(expectedReferences+2));
    ++initCalls; InitMovement();
}
void CTCShotDefinitionBase::SetCanBeDeflected(bool value){CanBeDeflected=value;}
void CTCShotDefinitionBase::SetDecapitate(bool value){Decapitate=value;}
void CTCMultiArrow::ReleaseShot(){CHECK(this==volley);--NumberOfShots;++releases;}
void CTCSolidToThing::AddThingNotSolidTo(const CThing* thing) {
    int x=0,y=0;while(x<3 && solids[x]!=this)++x;while(y<3 && shots[y]!=thing)++y;
    CHECK(x<3 && y<3 && x!=y && !linkedPair[x][y]);linkedPair[x][y]=true;++pairs;
}
class ShotComponents {
public:
    Entity<CThing> entity;
    Component<CTCSolidToThing> solid;
    Component<CTCShotDefinitionBase> base;
    Component<CTCShotDefinitionMultiArrow> multi;
    ShotComponents():solid(entity),base(entity),multi(entity) {entity.add(TCI_SOLID_TO_THING,solid);entity.add(TCI_SHOT_DEFINITION,base);}
};
typedef std::pair<CThing*,CTCSolidToThing*> ShotPair;
class ShotList : public std::vector<ShotPair> {
public:
    void growAt(unsigned pos,const ShotPair& value,unsigned count) {
        _M_insert_overflow(pos?begin()+pos:begin(),value,std::__false_type(),count,pos==size());
    }
};
static void pairCases(ShotComponents (&live)[3]) {
    for(int n=0;n<=5;++n) for(int pos=0;pos<=n;++pos) for(int which=-1;which<n;++which) for(int k=1;k<=7;++k){
        ShotList values;
        ShotPair outer(&live[1].entity,&live[2].solid);
        for(int i=0;i<n;++i) values.push_back(ShotPair(&live[i%3].entity,&live[(2*i)%3].solid));
        const ShotPair& input=which<0?outer:values[which];
        ShotPair copy=input;
        values.growAt(pos,input,k);
        CHECK(values.size()==unsigned(n+k));
        for(int i=0;i<n+k;++i) {
            if(i>=pos && i<pos+k) CHECK(values[i].first==copy.first && values[i].second==copy.second);
            else {int j=i<pos?i:i-k;CHECK(values[i].first==&live[j%3].entity && values[i].second==&live[(2*j)%3].solid);}
        }
        unsigned initial=values.size();
        values.push_back(values[pos]);
        CHECK(values.size()==initial+1 && values[initial].first==copy.first && values[initial].second==copy.second);
    }
}
int main(){
    Entity<CThingCreatureBase> creature;Entity<CThing> weapon,loaded,aim;
    Component<CTCCarrying> carry(creature);Component<CTCWeapon> wt(weapon);
    Component<CTCMultiArrow> arrow(creature);Component<CTCAnimatingObject> animation(weapon);
    CTCHeroRangedAttacks ranged(creature);
    creature.add(TCI_CARRYING,carry);creature.add(TCI_HERO_RANGED_ATTACKS,ranged);creature.add(TCI_MULTI_ARROW,arrow);weapon.add(TCI_WEAPON,wt);weapon.add(TCI_ANIMATING_OBJECT,animation);
    actor=&creature;item=&weapon;missile=&loaded;volley=&arrow;
    Definition details;
    ShotComponents series[3]; pairCases(series);
    for(int i=0;i<3;++i){shots[i]=&series[i].entity;solids[i]=&series[i].solid;bases[i]=&series[i].base;extra[i]=&series[i].multi;definitionSlots[i]=series[i].entity.definitionSlot();}
    for(scene=0;scene<16384;++scene){
        stage=scene%7;int k=scene/7;
        salvos=k%5-1;remain=(k/5)%4;hasVolley=(k%11)!=0;hasMissile=(k%3)==0;
        defIndex=k%13==0?0:k%13==1?-7:91;slot=k%8==0?-1:4;pattern=(k/11)%4;
        hasAnim=(k%2)==1;decap=(k%7)<3;target=(k%4)?&aim:0;
        creature.enable(TCI_HERO_RANGED_ATTACKS,k%2==0);
        arrow.NumberInVolley=salvos;arrow.NumberOfShots=remain;
        creature.kill(stage==1);weapon.kill(stage==4);
        creature.enable(TCI_CARRYING,stage!=2);creature.enable(TCI_MULTI_ARROW,hasVolley);
        weapon.enable(TCI_WEAPON,stage!=5);weapon.enable(TCI_ANIMATING_OBJECT,hasAnim);
        for(int i=0;i<3;++i){series[i].entity.kill(pattern==2 && i==0);series[i].entity.enable(TCI_SOLID_TO_THING,pattern!=3 || i!=0);}
        expectedDef=(k%2)?&details:0;
        for(int i=0;i<3;++i)series[i].base.assignShot(expectedDef);
        expectedReferences=expectedDef?details.GetRefCount():0;
        for(int i=0;i<3;++i) {
            *definitionSlots[i]=bases[i];
            series[i].base.prepareFlags();
            series[i].multi.prepareFlags();
            // Exercise the setters in both directions and preserve the adjacent flag.
            for(int m=0;m<4;++m) {
                series[i].base.SetCanBeDeflected((m&1)!=0);series[i].base.SetDecapitate((m&2)!=0);
                CHECK(series[i].base.isDeflectable()==((m&1)!=0) && series[i].base.isDecapitated()==((m&2)!=0) && series[i].base.hasAdjacentFlag());
            }
            series[i].base.prepareFlags();
        }
        creates=pulls=resets=noises=unloads=anims=removed=releases=initCalls=disables=decaps=pairs=numAdded=0;
        memset(linkedPair,0,sizeof(linkedPair));last_shoot_frame=-9999;
        CCreatureAction_FireMissileWeapon action(creature,target,0.25f,1.5f,2.75f,decap,CDefPointer<const CMeleeCombatAbilityDef>(),0,0);
        action.PerformAction();CHECK(last_shoot_frame==scene-11 && !activeName);
        bool active=stage==6;
        int n=active && defIndex!=0?(hasVolley && remain>0?salvos:1):0;if(n<0)n=0;
        int live=0,solidCount=0,modified=0;
        for(int i=0;i<n;++i)if(i!=0 || (pattern!=1 && pattern!=2)){
            ++live;if(hasVolley && remain>i)++modified;if(i!=0 || pattern!=3)++solidCount;
        }
        CHECK(creates==n && pulls==(active?3:stage>=3?1:0) && resets==(active && k%2==0));
        int releasesWithItem=active?(scene%5==0?1:2):0;
        CHECK(unloads==(active?1+releasesWithItem:0) && noises==active && anims==(hasAnim?releasesWithItem:0) && removed==((slot>=0 && hasMissile)?releasesWithItem:0));
        CHECK(releases==(hasVolley?n:0) && initCalls==modified && numAdded==modified);
        for(int i=0;i<3;++i) {
            bool alive=i<n && (i!=0 || (pattern!=1 && pattern!=2));
            bool added=alive && hasVolley && remain>i;
            bool replaced=added && scene%3==1;
            CHECK(series[i].base.isDecapitated()==(alive && decap && !replaced));
            CHECK(series[i].multi.isDecapitated()==(alive && decap && replaced));
            CHECK(series[i].base.isDeflectable() && series[i].multi.isDeflectable()==!added);
            CHECK(series[i].base.hasAdjacentFlag() && series[i].multi.hasAdjacentFlag());
        }
        if(expectedDef) CHECK(details.GetRefCount()==expectedReferences);
        CHECK(pairs==solidCount*(solidCount-1));
    }
    puts("008d61a0_TEST PASS");return 0;
}

void CTCMultiArrow::FrameUpdate() { abort(); }
void NThingShot::CTCShotDefinitionBase::InitMovement() { abort(); }
void NThingShot::CTCShotDefinitionBase::UpdateFacingDirection() { abort(); }
float NThingShot::CTCShotDefinitionBase::GetShotDamage() const { abort(); }
bool NThingShot::CTCShotDefinitionBase::GetStatToModifyOnHit(EHeroExperienceStatCategory &) { abort(); }
void NThingShot::CTCShotDefinitionMultiArrow::InitMovement() { CHECK(StraightArrow==(creates==1)); StraightArrow=false; }
bool CCreatureActionBase::WaitForMeshToLoad() const { abort(); }
void CCreatureActionBase::OnAnimationLoaded() { abort(); }
bool CCreatureActionBase::CanAnimationTransitionOut() const { abort(); }
bool CCreatureActionBase::AllowsCombinationAnims() const { abort(); }
bool CCreatureActionBase::OverrideFaceWithDefault() const { abort(); }
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { abort(); }
float CCreatureActionBase::GetActionSpeedParameter() const { abort(); }
float CCreatureActionBase::GetFrameUpdateTime() const { abort(); }
void CCreatureActionBase::InitialiseActionMovement() { abort(); }
void CCreatureActionBase::UpdateActionMoveToPos() { abort(); }
bool CCreatureActionBase::IsMovementUsingPhysics() const { abort(); }
bool CCreatureActionBase::IsUsingForcedMovement() const { abort(); }
bool CCreatureActionBase::IsUsingAnimationMovement() const { abort(); }
void CCreatureActionBase::FrameUpdate() { abort(); }
bool CCreatureActionBase::PreventSneaking() const { abort(); }
bool CCreatureActionBase::IsDecapitatingAttack() const { abort(); }
void CCreatureActionBase::UpdateActionRunningTime() { abort(); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { abort(); }
void CCreatureActionBase::OnBlowBlocked(bool) { abort(); }
bool CCreatureActionBase::IsPreventingLookTurning() const { abort(); }
bool CCreatureActionBase::IsPreventingNormalMovement() const { abort(); }
bool CCreatureActionBase::IsPlayHitResponse() const { abort(); }
bool CCreatureActionBase::IsAbleToBeAttacked() const { abort(); }
bool CCreatureActionBase::IsToCauseRecoil() const { abort(); }
bool CCreatureActionBase::IsToEvadeAllHits() const { abort(); }
float CCreatureActionBase::GetTotalTimeSeconds() const { abort(); }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { abort(); }
void CCreatureActionBase::SetHitPosition(C3DVector) { abort(); }
void CCreatureActionBase::SetHitDirection(C3DVector) { abort(); }
void CCreatureActionBase::SetHitter(CThing const &) { abort(); }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { abort(); }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { abort(); }
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { abort(); }
bool CCreatureActionBase::IsToHaveEmptyHands() const { abort(); }
bool CCreatureActionBase::IsClearingMovementVector() const { abort(); }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { abort(); }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { abort(); }
bool CCreatureActionBase::IsPhysicsPushableByHero() const { abort(); }
bool CCreatureActionBase::IsAffectedByHeroStats() const { abort(); }
bool CCreatureActionBase::IsAffectedByHaste() const { abort(); }
bool CCreatureActionBase::IsBlockable() const { abort(); }
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(C3DVector const &) const { abort(); }
bool CCreatureActionBase::IsActionReadyForInterruption() const { abort(); }
bool CCreatureActionBase::IsQueuable() const { abort(); }
void CCreatureActionBase::OnFrameUpdate(float) { abort(); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { abort(); }
CCharString CCreatureActionBase::GetStrikeEventHelperName() const { abort(); }
bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const { abort(); }
bool CCreatureActionBase::IsMeleeFlourish() const { abort(); }
bool CCreatureActionBase::IsBlockCounter() const { abort(); }
bool CCreatureActionBase::IsKnockdownStrike() const { abort(); }
bool CCreatureActionBase::IsVitalStrike() const { abort(); }
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const { abort(); }
bool CCreatureActionBase::IsPartOfComboChain() const { abort(); }
bool CCreatureActionBase::IsStrikeAction() const { abort(); }
bool CCreatureActionBase::IsStrikeEventActive() const { abort(); }
bool CCreatureActionBase::IsStrikeEvent(long) const { abort(); }
void CCreatureActionBase::Initialise() { abort(); }
unsigned long CCreatureActionBase::GetAnimExtraFlags() const { abort(); }
long CCreatureActionBase::GetAnimationTransitionOutTime() const { abort(); }
long CCreatureActionBase::GetAnimationTransitionInTime() const { abort(); }
long CCreatureActionBase::GetAnimationIndex() const { abort(); }
long CCreatureActionBase::GetAnimDelayTime() const { abort(); }
bool CCreatureActionBase::IsPlayingAnimation() const { abort(); }
void CCreatureActionBase::FinishAction() { abort(); }
void CCreatureActionBase::EditUpdate(float) { abort(); }
void CCreatureAction_FireMissileWeapon::FrameUpdate() { abort(); }
void CCreatureAction_FireMissileWeapon::Initialise() { abort(); }
CCreatureActionBase * CCreatureAction_FireMissileWeapon::Clone() const { abort(); }
long CCreatureAction_FireMissileWeapon::GetAnimationTransitionOutTime() const { abort(); }
void CCreatureAction_FireMissileWeapon::FinishAction() { abort(); }
bool CThingCreatureBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { abort(); }
void CThingCreatureBase::OnHit(CHitParameters &) { abort(); }
void CThingGameObject::OnHit(CHitParameters &) { abort(); }

#include "engine/CDefString.h"
CResource::CResource() { IVRefCount=1; }
void CResource::ResetDebugMemoryInUse() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::UnloadResource() { abort(); }
void CIVCountedPointeeBase::Delete() const { abort(); }
CResource::~CResource() {}

CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CParentDefClassBase::GetPSubDefInfoMap() {abort();}
void CDefClassBase::Validate(CValidateDefinitionInitBase const &,CCharString const &) const {abort();}
void CParentDefClassBase::InternalLoadBinary(CDataInputStream &) {abort();}
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream &) {abort();}
void CDefClassBase::PostTransfer() {abort();}
bool CParentDefClassBase::IsParentDef() const {abort();}
CDefClassBase::CSubDefInfo * CParentDefClassBase::GetPSubDefInfo(CCharString const &) {abort();}
CDefClassBase::CSubDefInfo const * CParentDefClassBase::GetPSubDefInfo(CCharString const &) const {abort();}
void CParentDefClassBase::RemoveSubDef(CCharString const &) {abort();}
void CParentDefClassBase::AddSubDef(CCharString const &,long,long) {abort();}
void CParentDefClassBase::SetInstantiationName(CDefString) {abort();}
CDefString CParentDefClassBase::GetInstantiationName() const {abort();}
bool CDefClassBase::UnloadResource() {abort();}
CParentDefClassBase::~CParentDefClassBase() {}

CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> > * CDefClassBase::GetPSubDefInfoMap() {abort();}
void CDefClassBase::InternalLoadBinary(CDataInputStream &) {abort();}
void CDefClassBase::InternalSaveBinary(CDataOutputStream &) {abort();}
bool CDefClassBase::IsParentDef() const {abort();}
CDefClassBase::CSubDefInfo * CDefClassBase::GetPSubDefInfo(CCharString const &) {abort();}
CDefClassBase::CSubDefInfo const * CDefClassBase::GetPSubDefInfo(CCharString const &) const {abort();}
void CDefClassBase::RemoveSubDef(CCharString const &) {abort();}
void CDefClassBase::AddSubDef(CCharString const &,long,long) {abort();}
void CDefClassBase::SetInstantiationName(CDefString) {abort();}
CDefString CDefClassBase::GetInstantiationName() const {abort();}
