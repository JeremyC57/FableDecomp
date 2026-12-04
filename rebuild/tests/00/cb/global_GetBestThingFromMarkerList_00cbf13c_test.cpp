#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_C3DVECTOR_SCRIPT_MARKER_CTOR_SIZE
// Leaf: ?GetBestThingFromMarkerList@@YI?AVCScriptThing@@ABV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@ABV1@1_N@Z
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

CScriptThing FABLE_FASTCALL GetBestThingFromMarkerList(const std::vector<CScriptThing>&,
    const CScriptThing&,const CScriptThing&,bool);
CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CScriptThing::CScriptThing(){}
CScriptThing::~CScriptThing(){}
CScriptThing::CScriptThing(const CScriptThing& other):PImp(other.PImp){}
CScriptThing& CScriptThing::operator=(const CScriptThing& other){PImp=other.PImp;return *this;}
static void FABLE_FASTCALL keepFixtureObject(void*) {}
static CScriptThing identities[12];
static C3DVector positions[12];
static bool alive[12];
static unsigned reads,lifeChecks;
static unsigned id(const CScriptThing& x) {
    for(unsigned j=0;j<12;++j)if(x.PImp.Data==&identities[j])return j;
    abort();
}
const CCharString& CScriptThing::GetName() const { abort(); }
CCharString CScriptThing::GetDefName() const { abort(); }
CCharString CScriptThing::GetDataString() const { abort(); }
void CScriptThing::SetDataString(const CCharString&) { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
const C3DVector& CScriptThing::GetPos() const { ++reads;return positions[id(*this)]; }
C3DVector CScriptThing::GetHomePos() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CThing* CScriptThing::GetPThing() const { abort(); }
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
bool CScriptThing::IsSneaking() const { abort(); }
bool CScriptThing::IsAwareOfHero() const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgIsKicked() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
bool CScriptThing::IsSummonedCreature() const { abort(); }
void CScriptThing::SetAsUsable(bool) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
void CScriptThing::UpdateThingAttachment() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
void CScriptThing::DecrementScriptCounter() { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
bool CScriptThing::IsAlive() const { ++lifeChecks;return alive[id(*this)]; }
bool CScriptThing::IsDead() const { abort(); }
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }

extern const float DELTA_NOTIONAL_ZERO = 9.9999997473788e-05f;
#ifndef FABLE_TEST_SEPARATE_NORMALISER
C3DVector& C3DVector::AccurateNormalise()
{
    float x = X;
    float y = Y;
    float z = Z;
    float length = (float)sqrt(x * x + y * y + z * z);
    float inverse = 1.0f / length;
    X *= inverse;
    Y *= inverse;
    Z *= inverse;
    return *this;
}
#endif

static double score(const C3DVector& a,const C3DVector& b,const C3DVector& origin)
{
    double ax=a.X-origin.X, ay=a.Y-origin.Y, bx=b.X-origin.X, by=b.Y-origin.Y;
    double aa=ax*ax+ay*ay, bb=bx*bx+by*by;
    double tolerance=double(DELTA_NOTIONAL_ZERO)*DELTA_NOTIONAL_ZERO;
    if(aa>tolerance){double len=sqrt(aa);ax/=len;ay/=len;}
    if(bb>tolerance){double len=sqrt(bb);bx/=len;by/=len;}
    return ax*bx+ay*by;
}
int main()
{
    const float x[]={0,3,-3,0,0,3,-4,2,4,3};
    const float y[]={0,0,0,4,-4,4,3,-2,-3,0};
    for(unsigned j=0;j<12;++j){identities[j].PImp.Data=&identities[j];identities[j].PImp.Info=new CCPPointerInfo(1,keepFixtureObject,&identities[j]);alive[j]=true;}
    unsigned cases=0;
    for(unsigned mode=0;mode<4;++mode)for(unsigned h=0;h<10;++h)
    for(unsigned count=0;count<9;++count)for(unsigned best=0;best<2;++best){
        alive[10]=(mode&1)==0;alive[11]=(mode&2)==0;
        C3DVector& origin=positions[11];origin.X=7;origin.Y=-4;origin.Z=80;
        for(unsigned j=0;j<10;++j){
            positions[j].X=x[j]+origin.X;positions[j].Y=y[j]+origin.Y;positions[j].Z=200*j-47.0f;
        }
        positions[10]=positions[h];positions[10].Z=-1000;
        std::vector<CScriptThing> markers;
        int winner=-1;double record=-2;
        for(unsigned j=0;j<count;++j){
            unsigned index=(h+3*j+1)%10;markers.push_back(identities[index]);
            double val=score(positions[10],positions[index],origin);
            if((best && val>record+1e-6)||(!best && val<record-1e-6)){winner=index;record=val;}
        }
        unsigned n=reads,c=lifeChecks;
        CScriptThing result=GetBestThingFromMarkerList(markers,identities[10],identities[11],best!=0);
        if(mode)winner=-1;
        CScriptThing* expected=winner<0?0:&identities[winner];
        if(result.PImp.Data!=expected || reads-n!=(mode?0:2+count*2) || lifeChecks-c!=(alive[10]?2:1)){
            fprintf(stderr,"case %u,%u,%u,%u failed, expected %d actual %d, reads %u life %u\n",mode,h,count,best,winner,result.PImp.Data?int(id(result)):-1,reads-n,lifeChecks-c);return 1;}
        ++cases;
    }
    printf("00cbf13c_TEST PASS %u marker selections\n",cases);return 0;
}