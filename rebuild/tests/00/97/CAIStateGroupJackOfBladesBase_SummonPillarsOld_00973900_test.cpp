#define FABLE_PILLARS_LINK_PRODUCTION
// Test external world services against the genuine row and shared action class layouts.
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
// Leaf: ?SummonPillarsOld@CAIStateGroup_JackOfBladesBase@@IAEXXZ
// Flags:
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONONCE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACKOFBLADESBASE_SUMMONPILLARSOLD
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_UNPAREN
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_HEIGHTZ
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_CTHINGAICREATUREINIT_CTOR_BODY
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTHINGOBJECTDEF
#define FABLE_RETAIL_CTCANIMATINGOBJECT
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION_NAME
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CSPECIALEFFECTSDEF
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_JackOfBladesBase.h"
#include "engine/CJackOfBladesBattleDef.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/ThingAlive.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingAICreatureInit.h"
#include "engine/CThingObject.h"
#include "engine/CThingObjectDef.h"
#include "engine/CTCAnimatingObject.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CTCDParticleEmitter.h"

#ifndef FABLE_PILLARS_LINK_PRODUCTION
void CAIStateGroup_JackOfBladesBase::SummonPillarsOld()
{
    const long def_num = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("OBJECT_FRESCO_DOME_PILLAR_01");
    CThingAICreatureInit init;
    CDefPointer<const CJackOfBladesBattleDef> p_jack_def;
    GetCreature().PeekBaseDef().GetSubDef(&p_jack_def);
    CDefPointer<const CThingObjectDef> def;
    CGameDefinitionManager::Get().GetDef(def_num, &def);
    CDefPointer<const CSpecialEffectsDef> pspecial_fx;
    long fx_index = 0;
    const long num_pillars_to_summon = PillarMarkers.size();
    long pillars_summoned = 0;
    if (num_pillars_to_summon == 0)
        return;
    const float time_between_pillars = p_jack_def->TimeBetweenPillars;
    long last_summon_frame = 0;
    EAIActionReturn ret;
    do {
        const long frame = GetWorld().GetFrame();
        if ((frame - last_summon_frame) * CMainGameComponent::GetConstantFPS() > time_between_pillars) {
            last_summon_frame = frame;
            if (IS_THING_ALIVE(PillarMarkers[pillars_summoned])) {
                C3DVector create_pos = PillarMarkers[pillars_summoned]->GetPos();
                CThingObject* p_pillar = CThingObject::Create(def_num, create_pos, GetCreature().GetPlayerNumber(), 0, 0, "");
                if (p_pillar) {
                    if (IS_THING_ALIVE(PArenaCentre)) {
                        C3DVector direction_to_face = PArenaCentre->GetPos() - p_pillar->GetPos();
                        direction_to_face.Normalise();
                        p_pillar->GetPhysicsTC()->SetFacingAngleXY(direction_to_face.GetAngleXY());
                    }
                    CTCAnimatingObject* ptc_animating_object;
                    p_pillar->GetTC(&ptc_animating_object);
                    ptc_animating_object->PlayAnimation("RISE", 0, false);
                    fx_index = 0;
                    p_pillar->GetPBaseDef()->GetSubDef(&pspecial_fx);
                    if (pspecial_fx.Get()) {
                        pspecial_fx->GetEffectFromString("RISE_UP_EFFECT", fx_index);
                        if (fx_index)
                            CTCDParticleEmitter::Create(fx_index, create_pos, false);
                    }
                }
                ++pillars_summoned;
            }
        }
        ret = AIAction_PerformAction(CCreatureAction_PlayCombatAnimation(GetCreature(), "SUMMON_LOOP", true));
    } while (pillars_summoned < num_pillars_to_summon && ret != AI_ACTION_TERMINATE_PROCESS);
}
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
struct Storage {
    unsigned long words[192];
    void* at(unsigned n=0) { return reinterpret_cast<unsigned char*>(words)+n; }
    void pointer(unsigned n, void* p) { memcpy(at(n), &p, sizeof(p)); }
    void integer(unsigned n, long x) { memcpy(at(n), &x, sizeof(x)); }
    void scalar(unsigned n, float x) { memcpy(at(n), &x, sizeof(x)); }
    void byte(unsigned n, unsigned char x) { *static_cast<unsigned char*>(at(n))=x; }
};
struct Scenario {
    int count, marker, center, make, effects, pacing, owners, stop;
};
struct State {
    Scenario cfg;
    Storage group, brain, creature, rootDef, pillarDef, jack, objectDef, special;
    Storage manager, world, markers, marker[2], center, pillar, physics, anim;
    Storage pairs, defVtable, physicsVtable, mapNode, mapEnd;
    int frames, actions, finished, ctorCount, dtorCount, particles, rises, faces;
    int creates, names, crc, pool, strings, refsDeleted, subLookups;
    int sequence[128], seqn;
    int id;
    void event(int n) { if(seqn>=128)abort(); sequence[seqn++]=n; }
} g;
void check(bool ok, int line) {
    if(!ok){printf("scenario %d line %d frame %d actions %d\n",g.id,line,g.frames,g.actions); exit(1);}
}
#define CHECK(x) check((x),__LINE__)
template<class P> void* methodAddress(P p) { void* out=0; CHECK(sizeof(p)==sizeof(out)); memcpy(&out,&p,sizeof(out)); return out; }
struct FixtureDispatch {
    void release() { CHECK(reinterpret_cast<long*>(this)[1]==0); ++g.refsDeleted; }
    void facing(float angle) {
        CHECK(this==g.physics.at()); ++g.faces; g.event(2);
        const float want=(g.cfg.pacing ? .625f : .125f);
        CHECK(fabs(angle-want)<0.0001f);
    }
    const CDefClassBase::CSubDefInfo* sub(const CCharString& name) const {
        static CDefClassBase::CSubDefInfo info;
        ++g.subLookups;
        if (this==g.rootDef.at()) {CHECK(!strcmp(name.GetAsCharArray(),"CJackOfBladesBattleDef")); info.DefIndex=2;return (!g.cfg.count && g.cfg.owners==2) ? 0 : &info;}
        CHECK(this==g.pillarDef.at()); CHECK(!strcmp(name.GetAsCharArray(),"CSpecialEffectsDef"));
        info.DefIndex=3; return g.cfg.effects && !(g.cfg.effects==4 && g.creates==2) ? &info : 0;
    }
};
struct CallGroup : CAIStateGroup_JackOfBladesBase { using CAIStateGroup_JackOfBladesBase::SummonPillarsOld; };
struct StringBlock {const char* text;unsigned long length;int refs;};
StringBlock data[100];
C3DVector pos[4];
}
const char CCharString::NullChar=0;
CCharString::CCharString(const char* s,long len) {
    CHECK(len==-1 && g.pool<100);
    StringBlock& b=data[g.pool++];b.text=s;b.length=strlen(s);b.refs=1;
    PStringData=reinterpret_cast<CCharStringData*>(&b);++g.strings;
}
CCharString::CCharString(const CCharString& s):PStringData(s.PStringData) {
    ++reinterpret_cast<StringBlock*>(PStringData)->refs;++g.strings;
}
CCharString::~CCharString() {
    CHECK(PStringData!=0);StringBlock* b=reinterpret_cast<StringBlock*>(PStringData);
    CHECK(b->refs>0);--b->refs;--g.strings;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObject* ptr;memcpy(&ptr,reinterpret_cast<const char*>(this)+4,4);return ptr;
}
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() {return *static_cast<CGameDefinitionManager*>(g.manager.at());}
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& n) const {
    CHECK(this==g.manager.at() && !strcmp(n.GetAsCharArray(),"OBJECT_FRESCO_DOME_PILLAR_01"));++g.names;return 71;
}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n) const {
    CHECK(this==g.manager.at() && n==71);
    CDefClassBase* ptr=static_cast<CDefClassBase*>(g.objectDef.at());
    if(g.cfg.owners==2)ptr=0;
    if(ptr)++g.objectDef.words[1];
    return CDefPointer<CDefClassBase>(ptr);
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n) {
    CHECK(this==g.manager.at() && (n==2||n==3));
    Storage& def=n==2?g.jack:g.special;
    ++def.words[1];return CDefPointer<CDefClassBase>(static_cast<CDefClassBase*>(def.at()));
}
long CMainGameComponent::ConstantFPS=2;
unsigned long GFastOneOverSqrtTable[128]={0};
CWorld& CAIStateGroupBase::GetWorld() const {CHECK(this==g.group.at());return *static_cast<CWorld*>(g.world.at());}
long __fastcall CWorld::GetFrame() {CHECK(g.frames<12);
    if(g.cfg.marker==3 && g.frames==2)g.marker[0].byte(0x91,0);
    return ++g.frames;}
const C3DVector& CThing::GetPos() const {
    if(this==g.marker[0].at())return pos[0];
    if(this==g.marker[1].at())return pos[1];
    if(this==g.center.at())return pos[2];
    CHECK(this==g.pillar.at());return pos[3];
}
CThingObject* __fastcall CThingObject::Create(long d,const C3DVector& p,long player,const CRightHandedSet* r,unsigned long flags,const CCharString& s) {
    CHECK(d==71 && player==-7 && !r && !flags && !strcmp(s.GetAsCharArray(),""));
    CHECK(g.creates<2);const C3DVector& v=pos[g.creates];CHECK(!memcmp(&p,&v,12));
    ++g.creates;g.event(1);return g.cfg.make?static_cast<CThingObject*>(g.pillar.at()):0;
}
void CTCAnimatingObject::PlayAnimation(const CCharString& s,long n,bool b){
    CHECK(this==g.anim.at()&&!strcmp(s.GetAsCharArray(),"RISE")&&!n&&!b);++g.rises;g.event(3);
}
unsigned long __fastcall CCRC::Calc(unsigned long seed,const void* bytes,unsigned long n) {
    CHECK(!seed&&n==14&&!memcmp(bytes,"RISE_UP_EFFECT",n));++g.crc;return 76;
}
namespace std {
template<class K,class V,class Extract,class Cmp,class A>
typename _Rb_tree<K,V,Extract,Cmp,A>::const_iterator _Rb_tree<K,V,Extract,Cmp,A>::find(const K& key) const {
    CHECK(key==76 && this==g.special.at(0x28)); return const_iterator(static_cast<_Rb_tree_node<V>*>((g.cfg.effects==3 || (g.cfg.effects==5 && g.creates==2)) ? g.mapEnd.at() : g.mapNode.at()));
}
typedef pair<const unsigned long,long> EffectPair;
typedef _Rb_tree<unsigned long,EffectPair,_Select1st<EffectPair>,less<unsigned long>,allocator<EffectPair> > EffectTree;
template EffectTree::const_iterator EffectTree::find(const unsigned long&) const;
}
CThing* __fastcall CTCDParticleEmitter::Create(long index,const C3DVector& p,bool flag) {
    CHECK(index==29&&!flag&&!memcmp(&p,&pos[g.creates-1],12));++g.particles;g.event(4);return 0;
}
CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase& creature,const CCharString& s,bool loop) {
    CHECK(&creature==g.creature.at()&&!strcmp(s.GetAsCharArray(),"SUMMON_LOOP")&&loop);++g.ctorCount;
}
CCombatActionBase::~CCombatActionBase(){++g.dtorCount;}
EAIActionReturn CAIStateGroupBase::AIAction_PerformAction(const CCreatureActionBase&) {
    CHECK(this==g.group.at());++g.actions;g.event(5);return static_cast<EAIActionReturn>(g.actions==g.cfg.stop?1:0);
}

static void run(Scenario s,int id) {
    memset(&g,0,sizeof(g));g.cfg=s;g.id=id;
    g.group.pointer(4,g.brain.at());g.brain.pointer(0x18,g.creature.at());g.creature.pointer(0x70,g.rootDef.at());g.creature.byte(0x90,249);
    g.group.pointer(0x34,g.markers.at());g.group.pointer(0x38,g.markers.at(8*s.count));g.group.pointer(0x3c,g.markers.at(16));
    for(int i=0;i<2;++i){g.markers.pointer(8*i+4,s.marker==0?0:g.marker[i].at());g.marker[i].byte(0x91,s.marker==1||(s.marker==3&&i==0));}
    g.group.pointer(0x20,s.center==0?0:g.center.at());g.center.byte(0x91,s.center==1);
    g.jack.scalar(0x4c,s.pacing?2.0f:0.0f);
    g.pillar.pointer(0x60,g.physics.at());g.pillar.pointer(0x70,g.pillarDef.at());
    g.pillar.byte(0x30,8);g.pairs.integer(0,0x83);g.pairs.pointer(4,g.anim.at());
    g.pillar.pointer(0x44,g.pairs.at());g.pillar.pointer(0x48,g.pairs.at(8));g.pillar.pointer(0x4c,g.pairs.at(8));
    g.defVtable.pointer(4,methodAddress(&FixtureDispatch::release));g.defVtable.pointer(56,methodAddress(&FixtureDispatch::sub));
    Storage* defs[]={&g.rootDef,&g.pillarDef,&g.jack,&g.objectDef,&g.special};
    for(int j=0;j<5;++j){defs[j]->pointer(0,g.defVtable.at());defs[j]->integer(4,s.owners==1?3:0);defs[j]->pointer(0x1c,g.manager.at());}
    g.physics.pointer(0,g.physicsVtable.at());g.physicsVtable.pointer(264,methodAddress(&FixtureDispatch::facing));
    g.special.pointer(0x28,g.mapEnd.at());g.mapNode.integer(20,s.effects==2||s.effects>=4?29:0);
    float xyz[4][3]={{7,8,9},{3,2,1},{1,1,0},{0,0,0}};if(s.pacing)xyz[2][0]=xyz[2][1]=-1;
    memcpy(pos,xyz,sizeof(xyz));
    reinterpret_cast<CallGroup*>(g.group.at())->SummonPillarsOld();
    int want[128],n=0,total=0,last=0,steps=0,created=0,face=0,particles=0,rises=0;
    while(total<s.count && steps<s.stop){
        ++steps;
        if((steps-last)*2>(s.pacing?2:0)){
            last=steps;
            if(s.marker==2 || (s.marker==3 && steps>=3)){
                ++created;want[n++]=1;
                if(s.make){if(s.center==2){want[n++]=2;++face;}want[n++]=3;++rises;if(s.effects==2 || s.effects==4 || (s.effects==5 && created==1)){want[n++]=4;++particles;}}
                ++total;
            }
        }
        want[n++]=5;
    }
    CHECK(g.seqn==n&&!memcmp(g.sequence,want,n*sizeof(int)));
    CHECK(g.frames==steps&&g.actions==steps&&g.ctorCount==steps&&g.dtorCount==steps);
    CHECK(g.names==1&&g.creates==created&&g.rises==rises&&g.faces==face&&g.particles==particles);
    CHECK(g.crc==(s.effects?rises:0)&&g.subLookups==1+rises);
    CHECK(!g.strings);for(int a=0;a<g.pool;++a)CHECK(data[a].refs==0);
    for(int q=0;q<5;++q)CHECK(defs[q]->words[1]==(s.owners==1?3:0));
    int freed=s.owners==1?0:(!(!s.count && s.owners==2))+(s.owners!=2)+rises+(s.effects!=0&&rises!=0);
    CHECK(g.refsDeleted==freed);
}
int main() {
    int n=0;
    for(int count=0;count<3;++count) for(int marker=0;marker<4;++marker) for(int center=0;center<3;++center)
    for(int make=0;make<2;++make) for(int fx=0;fx<6;++fx) for(int pacing=0;pacing<2;++pacing) {
        Scenario s={count,marker,center,make,fx,pacing,n%3,(n%5)+1};run(s,n++);
    }
    CHECK(n==864);puts("00973900_TEST PASS");return 0;
}

// The original combat-action temporary has a vtable. These unused engine boundary calls fail the fixture if reached.
CCreatureActionBase::~CCreatureActionBase() {}
void CCombatActionBase::PerformAction() { abort(); }
CCreatureActionBase* CCombatActionBase::Clone() const { abort(); return 0; }
void CCreatureActionBase::EditUpdate(float) { abort(); }
void CCreatureActionBase::FinishAction() { abort(); }
bool CCreatureActionBase::IsPlayingAnimation() const { abort(); return 0; }
long CCreatureActionBase::GetAnimDelayTime() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationIndex() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationTransitionInTime() const { abort(); return 0; }
long CCreatureActionBase::GetAnimationTransitionOutTime() const { abort(); return 0; }
unsigned long CCreatureActionBase::GetAnimExtraFlags() const { abort(); return 0; }
void CCreatureActionBase::Initialise() { abort(); }
bool CCreatureActionBase::IsStrikeEvent(long) const { abort(); return 0; }
bool CCreatureActionBase::IsStrikeEventActive() const { abort(); return 0; }
bool CCreatureActionBase::IsStrikeAction() const { abort(); return 0; }
bool CCreatureActionBase::IsPartOfComboChain() const { abort(); return 0; }
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const { abort(); return 0; }
bool CCreatureActionBase::IsVitalStrike() const { abort(); return 0; }
bool CCreatureActionBase::IsKnockdownStrike() const { abort(); return 0; }
bool CCreatureActionBase::IsBlockCounter() const { abort(); return 0; }
bool CCreatureActionBase::IsMeleeFlourish() const { abort(); return 0; }
bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const { abort(); return 0; }
CCharString CCreatureActionBase::GetStrikeEventHelperName() const { abort(); return CCharString(""); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { abort(); return 0; }
void CCreatureActionBase::OnFrameUpdate(float) { abort(); }
bool CCreatureActionBase::IsQueuable() const { abort(); return 0; }
bool CCreatureActionBase::IsActionReadyForInterruption() const { abort(); return 0; }
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(const C3DVector &) const { abort(); return 0; }
bool CCreatureActionBase::IsBlockable() const { abort(); return 0; }
bool CCreatureActionBase::IsAffectedByHaste() const { abort(); return 0; }
bool CCreatureActionBase::IsAffectedByHeroStats() const { abort(); return 0; }
bool CCreatureActionBase::IsPhysicsPushableByHero() const { abort(); return 0; }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { abort(); return 0; }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsClearingMovementVector() const { abort(); return 0; }
bool CCreatureActionBase::IsToHaveEmptyHands() const { abort(); return 0; }
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { abort(); return 0; }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { abort(); return 0; }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { abort(); return 0; }
void CCreatureActionBase::SetHitter(const CThing &) { abort(); }
void CCreatureActionBase::SetHitDirection(C3DVector) { abort(); }
void CCreatureActionBase::SetHitPosition(C3DVector) { abort(); }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { abort(); return 0; }
float CCreatureActionBase::GetTotalTimeSeconds() const { abort(); return 0; }
bool CCreatureActionBase::IsToEvadeAllHits() const { abort(); return 0; }
bool CCreatureActionBase::IsToCauseRecoil() const { abort(); return 0; }
bool CCreatureActionBase::IsAbleToBeAttacked() const { abort(); return 0; }
bool CCreatureActionBase::IsPlayHitResponse() const { abort(); return 0; }
bool CCreatureActionBase::IsPreventingNormalMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsPreventingLookTurning() const { abort(); return 0; }
void CCreatureActionBase::OnBlowBlocked(bool) { abort(); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { abort(); }
void CCreatureActionBase::UpdateActionRunningTime() { abort(); }
bool CCreatureActionBase::IsDecapitatingAttack() const { abort(); return 0; }
bool CCreatureActionBase::PreventSneaking() const { abort(); return 0; }
void CCreatureActionBase::FrameUpdate() { abort(); }
bool CCreatureActionBase::IsUsingAnimationMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsUsingForcedMovement() const { abort(); return 0; }
bool CCreatureActionBase::IsMovementUsingPhysics() const { abort(); return 0; }
void CCreatureActionBase::UpdateActionMoveToPos() { abort(); }
void CCreatureActionBase::InitialiseActionMovement() { abort(); }
float CCreatureActionBase::GetFrameUpdateTime() const { abort(); return 0; }
float CCreatureActionBase::GetActionSpeedParameter() const { abort(); return 0; }
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { abort(); return 0; }
bool CCreatureActionBase::OverrideFaceWithDefault() const { abort(); return false; }
bool CCreatureActionBase::AllowsCombinationAnims() const { abort(); return false; }
bool CCreatureActionBase::CanAnimationTransitionOut() const { abort(); return false; }
void CCreatureActionBase::OnAnimationLoaded() { abort(); }
bool CCreatureActionBase::WaitForMeshToLoad() const { abort(); return false; }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const { abort(); }