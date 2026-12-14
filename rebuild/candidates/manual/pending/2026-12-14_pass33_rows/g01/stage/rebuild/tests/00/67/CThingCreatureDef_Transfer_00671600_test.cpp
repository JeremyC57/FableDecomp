#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

enum ESex { Sex0 };
enum ECreatureType { Creature0 };
enum ENavigatorType { Ground=1,Flyer=2 };
enum ECreatureInteractionType { Interaction0 };
enum EThingCreatureProperty { Property0 };
enum EControlledMovementType { Movement0 };
class CEngineGraphic {};
namespace std {
template<class T> class allocator {};
template<class T,class A=allocator<T> > class vector { public: T *First,*Last,*Limit; T* erase(T*,T*); };
struct forward_iterator_tag {};
template<class T> struct equal_to { bool operator()(const T& a,const T& b) const {return a==b;} };
template<class Iter> void __fastcall sort(Iter first, Iter last) {
    for(Iter p=first;p!=last;++p){Iter k=p;ENavigatorType v=*k;while(k!=first&&k[-1]>v){*k=k[-1];--k;}*k=v;}
}
template<class Iter,class Pred> Iter __fastcall adjacent_find(Iter first,Iter last,Pred pred) {
    if(first!=last) for(Iter i=first+1;i!=last;++i)if(pred(i[-1],*i))return i-1;
    return last;
}
template<class Input,class Output,class Pred> Output __fastcall __unique_copy(Input first,Input last,Output out,Pred pred,const forward_iterator_tag&) {
    *out=*first;while(++first!=last)if(!pred(*out,*first))*++out=*first;return ++out;
}
template<class T,class A>T* vector<T,A>::erase(T* first,T* last) {
    T* result=first;while(last!=Last)*first++=*last++;Last=first;return result;
}
template void __fastcall sort(ENavigatorType*,ENavigatorType*);
template ENavigatorType* __fastcall adjacent_find(ENavigatorType*,ENavigatorType*,equal_to<ENavigatorType>);
template ENavigatorType* __fastcall __unique_copy(ENavigatorType*,ENavigatorType*,ENavigatorType*,equal_to<ENavigatorType>,const forward_iterator_tag&);
template ENavigatorType* vector<ENavigatorType>::erase(ENavigatorType*,ENavigatorType*);
}
class CPersistContext { public:
    unsigned char Prefix[0x18];int Mode;
    template<class T>void Transfer(T&);
    template<class T>void Transfer(const char*,T&,const T&);
    template<class T>void TransferVector(std::vector<T>&);
};
class CThingBaseDef { public: virtual void Transfer(CPersistContext&); };
class CThingCreatureDef:public CThingBaseDef { public: virtual void Transfer(CPersistContext&); };
static const char* Names[]={"DeferHitsIfBehindHitter","LeaveDeadCreature","AbleToStrafe","CreateDummyOnDeath","ImmuneToAttack","UseMeleeWeaponAsDefault","UnsheatheWeaponsAutomatically","IsWillable","IsIndestructible","IsInvulnerableDuringGenericResponse","IsPushedByExplosions"};
static const int Offsets[]={0x70,0x74,0x78,0x7c,0x80,0x84,0x88,0x8c,0x90,0x94,0x98,0x9c,0xa0,0xa4,0xa8,0xac,0xb0,0xb4,0xb8,0xbc,0xc0,0xc4,0xd4,0xd8,0xdc,0xe0,0xe4,0xe8,0xec,0xf0,0xf4,0xf8,0xfc,0x100,0x10e,0x11c,0x120,0x124,0x128,0x12c,0x130,0x134,0x13c,0x140,0x144};
static int Scalar,Flag,Vector,Base,Initial,Written,Defaults,Received,Failed;
static unsigned char* Object;
static void check(bool ok) { if(!ok)++Failed; }
inline void CThingBaseDef::Transfer(CPersistContext& p){++Base;check((unsigned char*)this==Object);}
template<class T>void CPersistContext::Transfer(T& value) {
    check(Scalar<45 && (unsigned char*)&value-Object==Offsets[Scalar]);++Scalar;
}
template<class T>void CPersistContext::Transfer(const char* key,T& value,const T& d) {
    check(Flag<11 && !strcmp(key,Names[Flag]));Received|=int(value)<<Flag;Defaults|=int(d)<<Flag;value=((Written>>Flag)&1)!=0;++Flag;
}
template<class T>void CPersistContext::TransferVector(std::vector<T>& value) {
    ++Vector;check((unsigned char*)&value-Object==0xc8&&Scalar==22);
}
#define INSTANCE(T) template void CPersistContext::Transfer(T&);
INSTANCE(float) INSTANCE(long) INSTANCE(ESex) INSTANCE(ECreatureType) INSTANCE(ECreatureInteractionType)
INSTANCE(EThingCreatureProperty) INSTANCE(EControlledMovementType) INSTANCE(CEngineGraphic) INSTANCE(bool)
template void CPersistContext::Transfer(const char*,bool&,const bool&);
template void CPersistContext::TransferVector(std::vector<ENavigatorType>&);
int main() {
    union {long align;unsigned char bytes[0x14c];} data;
    Object=data.bytes;
    CPersistContext fixture_context;
    static_cast<CThingBaseDef*>(static_cast<void*>(Object))->CThingBaseDef::Transfer(fixture_context);
    if (Base != 1 || Failed) return 1;

    for(int width=0;width<2;++width)for(int mask=0;mask<2048;++mask)for(int mode=0;mode<5;++mode) {
        unsigned seed=(mask+7)*(mode+3);int n=width ? 17+(mask+mode)%48 : (mask+mode)%17;
        ENavigatorType items[64],original[64];bool seen[7]={false};int unique=0;
        memset(Object,0x5a,sizeof(data));CPersistContext context;context.Mode=mode;
        for(int i=0;i<n;++i){seed=1664525*seed+1013904223;int x=(seed>>16)%7;items[i]=original[i]=(ENavigatorType)x;if(!seen[x])++unique;seen[x]=true;}
        std::vector<ENavigatorType>* nav=(std::vector<ENavigatorType>*)(Object+0xc8);nav->First=items;nav->Last=items+n;nav->Limit=items+64;
        Object[0x138]=(unsigned char)(0xa8|(mask&1));Object[0x148]=(unsigned char)(mask>>1);
        Object[0x149]=(unsigned char)(0xd8|((mask>>9)&3));
        Scalar=Flag=Vector=Base=Defaults=Received=Failed=0;Initial=mask;Written=((mask*93+mode*37)^0x365)&2047;
        ((CThingCreatureDef*)Object)->CThingCreatureDef::Transfer(context);
        check(Received==Initial && Defaults==((1<<0)|(1<<5)|(1<<6)|(1<<10)) && Base==1 && Vector==1 && Flag==11 && Scalar==45);
        check(Object[0x138]==(0xa8|(Written&1)) && Object[0x148]==((Written>>1)&255) && Object[0x149]==(0xd8|((Written>>9)&3)));
        if(mode==2||mode==3)check(nav->Last==items+n && !memcmp(items,original,n*sizeof(items[0])));
        else {check(nav->Last==items+unique);int at=0;for(int i=0;i<7;++i)if(seen[i])check(items[at++]==i);}
        if(Failed)return 1;
    }
    puts("00671600_TEST PASS 20480 linked");return 0;
}

#else
#include <vector>
#include <algorithm>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
static void check(bool b){if(!b)abort();}
struct Field {unsigned int ordinal;};
class CPersistContext {public:
    unsigned int mode,scalars,flags,defaults,read_values,write_values;int base_calls,vectors;bool loading;
    bool IsBinary() const{return mode==2||mode==3;}
    void Transfer(Field& x){check(x.ordinal==scalars++);}
    void TransferVector(std::vector<int>&){++vectors;}
    void Transfer(const char* name,bool& value,bool fallback);
};
class CThingBaseDef {public: void Transfer(CPersistContext& p){++p.base_calls;}};
class CThingCreatureDef : public CThingBaseDef { public:
    std::vector<int> NavigatorTypes;
    Field StunTimeMin;
    Field StunTimeMax;
    Field StunHealthThreshold;
    Field DazedTimeMin;
    Field DazedTimeMax;
    Field DazedHealthThreshold;
    Field NumSecondsToPersistOnDeath;
    Field MaxSlowWalkingSpeed;
    Field MaxWalkingSpeed;
    Field MaxJoggingSpeed;
    Field MaxRunningSpeed;
    Field MaxPushingSpeed;
    Field MaxFlyingSpeed;
    Field MaxHoverSpeedSlow;
    Field MaxHoverSpeedMedium;
    Field MaxHoverSpeedFast;
    Field SpeedRandomisationFactor;
    Field MaxAcceleration;
    Field HearingRadius;
    Field FOV;
    Field Sex;
    Field CreatureType;
    Field InitialWeaponDef;
    Field PrimaryMeleeWeaponDef;
    Field SecondaryMeleeWeaponDef;
    Field RangedWeaponDef;
    Field InitialSheathedWeapon;
    Field BrainDef;
    Field CreatureInteractionType;
    Field Property;
    Field Damage;
    Field DamageEffectDef;
    Field StunnedParticle;
    Field Graphic;
    Field EyeGraphic;
    Field DefaultOwner;
    Field ControlledMovementType;
    Field CombatTypeDef;
    Field ResetCombatTypeOnUnsheatheDefaultWeapons;
    Field HeroCombatDef;
    Field HeroCombatPCDef;
    Field CombatDiameter;
    Field LeaderTypeDef;
    Field RecoverEvadeHitsPercent;
    Field DeadBodyDecayEffect;
    bool DeferHitsIfBehindHitter:1;
    bool LeaveDeadCreature:1;
    bool AbleToStrafe:1;
    bool CreateDummyOnDeath:1;
    bool ImmuneToAttack:1;
    bool UseMeleeWeaponAsDefault:1;
    bool UnsheatheWeaponsAutomatically:1;
    bool IsWillable:1;
    bool IsIndestructible:1;
    bool IsInvulnerableDuringGenericResponse:1;
    bool IsPushedByExplosions:1;
    void Transfer(CPersistContext&);
};
static const char* expected_names[]={"DeferHitsIfBehindHitter","LeaveDeadCreature","AbleToStrafe","CreateDummyOnDeath","ImmuneToAttack","UseMeleeWeaponAsDefault","UnsheatheWeaponsAutomatically","IsWillable","IsIndestructible","IsInvulnerableDuringGenericResponse","IsPushedByExplosions"};
void CPersistContext::Transfer(const char* name,bool& value,bool fallback){
    check(flags<sizeof(expected_names)/sizeof(*expected_names) && !strcmp(name,expected_names[flags]));
    unsigned int bit=1u<<flags++;if(fallback)defaults|=bit;if(value)read_values|=bit;if(loading)value=(write_values&bit)!=0;
}
#define FABLE_CREATUREDEF_FIXTURE
#include "00671600.cpp"
int main(){for(unsigned int mode=0;mode<5;++mode)for(unsigned int seed=0;seed<2048;++seed)for(int load=0;load<2;++load){
    CThingCreatureDef d;CPersistContext p;unsigned int initial=(seed*12345u)&2047;
    p.mode=mode;p.loading=load!=0;p.scalars=p.flags=p.read_values=p.defaults=0;p.write_values=initial^2047;p.base_calls=p.vectors=0;
    const int input[]={3,1,3,2,1}; d.NavigatorTypes.assign(input,input+5);
    d.StunTimeMin.ordinal=0;
    d.StunTimeMax.ordinal=1;
    d.StunHealthThreshold.ordinal=2;
    d.DazedTimeMin.ordinal=3;
    d.DazedTimeMax.ordinal=4;
    d.DazedHealthThreshold.ordinal=5;
    d.NumSecondsToPersistOnDeath.ordinal=6;
    d.MaxSlowWalkingSpeed.ordinal=7;
    d.MaxWalkingSpeed.ordinal=8;
    d.MaxJoggingSpeed.ordinal=9;
    d.MaxRunningSpeed.ordinal=10;
    d.MaxPushingSpeed.ordinal=11;
    d.MaxFlyingSpeed.ordinal=12;
    d.MaxHoverSpeedSlow.ordinal=13;
    d.MaxHoverSpeedMedium.ordinal=14;
    d.MaxHoverSpeedFast.ordinal=15;
    d.SpeedRandomisationFactor.ordinal=16;
    d.MaxAcceleration.ordinal=17;
    d.HearingRadius.ordinal=18;
    d.FOV.ordinal=19;
    d.Sex.ordinal=20;
    d.CreatureType.ordinal=21;
    d.InitialWeaponDef.ordinal=22;
    d.PrimaryMeleeWeaponDef.ordinal=23;
    d.SecondaryMeleeWeaponDef.ordinal=24;
    d.RangedWeaponDef.ordinal=25;
    d.InitialSheathedWeapon.ordinal=26;
    d.BrainDef.ordinal=27;
    d.CreatureInteractionType.ordinal=28;
    d.Property.ordinal=29;
    d.Damage.ordinal=30;
    d.DamageEffectDef.ordinal=31;
    d.StunnedParticle.ordinal=32;
    d.Graphic.ordinal=33;
    d.EyeGraphic.ordinal=34;
    d.DefaultOwner.ordinal=35;
    d.ControlledMovementType.ordinal=36;
    d.CombatTypeDef.ordinal=37;
    d.ResetCombatTypeOnUnsheatheDefaultWeapons.ordinal=38;
    d.HeroCombatDef.ordinal=39;
    d.HeroCombatPCDef.ordinal=40;
    d.CombatDiameter.ordinal=41;
    d.LeaderTypeDef.ordinal=42;
    d.RecoverEvadeHitsPercent.ordinal=43;
    d.DeadBodyDecayEffect.ordinal=44;
    d.DeferHitsIfBehindHitter=(initial&(1u<<0))!=0;
    d.LeaveDeadCreature=(initial&(1u<<1))!=0;
    d.AbleToStrafe=(initial&(1u<<2))!=0;
    d.CreateDummyOnDeath=(initial&(1u<<3))!=0;
    d.ImmuneToAttack=(initial&(1u<<4))!=0;
    d.UseMeleeWeaponAsDefault=(initial&(1u<<5))!=0;
    d.UnsheatheWeaponsAutomatically=(initial&(1u<<6))!=0;
    d.IsWillable=(initial&(1u<<7))!=0;
    d.IsIndestructible=(initial&(1u<<8))!=0;
    d.IsInvulnerableDuringGenericResponse=(initial&(1u<<9))!=0;
    d.IsPushedByExplosions=(initial&(1u<<10))!=0;
    d.Transfer(p);
    check(p.base_calls==1 && p.vectors==1 && p.scalars==45 && p.flags==11 && p.defaults==1121 && p.read_values==initial);
    if(p.IsBinary())check(d.NavigatorTypes.size()==5 && std::equal(d.NavigatorTypes.begin(),d.NavigatorTypes.end(),input));
    else check(d.NavigatorTypes.size()==3 && d.NavigatorTypes[0]==1 && d.NavigatorTypes[1]==2 && d.NavigatorTypes[2]==3);
    unsigned int result=0;
    if(d.DeferHitsIfBehindHitter)result|=1u<<0;
    if(d.LeaveDeadCreature)result|=1u<<1;
    if(d.AbleToStrafe)result|=1u<<2;
    if(d.CreateDummyOnDeath)result|=1u<<3;
    if(d.ImmuneToAttack)result|=1u<<4;
    if(d.UseMeleeWeaponAsDefault)result|=1u<<5;
    if(d.UnsheatheWeaponsAutomatically)result|=1u<<6;
    if(d.IsWillable)result|=1u<<7;
    if(d.IsIndestructible)result|=1u<<8;
    if(d.IsInvulnerableDuringGenericResponse)result|=1u<<9;
    if(d.IsPushedByExplosions)result|=1u<<10;
    check(result==(load?p.write_values:initial));
}puts("00671600_TEST PASS 20480 standalone");return 0;}

#endif
