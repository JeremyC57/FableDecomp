#ifdef FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#include "engine/EPlayerMode.h"
#include "engine/ETCInterfaceType.h"
#include "engine/ETargetingType.h"

namespace {
struct Raw { unsigned char bytes[0x120]; };
struct Pair { long key; void* value; };
enum Stop { Normal,View,NoPlayer,Current,NoHero,DeadHero,NoCarrying,Blocking,NoCarried,Busy,
            DeadCarried,NoWeapon,OtherWeapon,NoEnemy,DeadEnemy,NoTargeted,Stab };
Raw world, player, eventData, hero, item, opponent, targeting, targeted, carrying, weapon;
Pair heroComponents[2], itemComponents[1], enemyComponents[1];
void* targetingTable[0x78/4];
Stop stop;
int lookups,viewChecks,currentChecks,heroChecks,blockChecks,carriedChecks,constructed,freeChecks,destroyed,weaponChecks,enemyChecks,added,mode;
int expectedPlayer;
void* dummy;
template<class T> T& field(void* bytes,int off) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(bytes)+off); }
void map(Raw& obj,Pair* first,int n) { field<Pair*>(&obj,0x44)=first; field<Pair*>(&obj,0x48)=first+n; }
}
extern "C" bool PcAiming=false;
extern "C" void __fastcall RunPlayerMode(Raw*,void*,const Raw*);
extern "C" void* __fastcall GetPlayer(Raw* self,void*,unsigned long n) {
    assert(self==&world && n==static_cast<unsigned long>(expectedPlayer));
    ++lookups;
    return lookups==2 && stop==NoPlayer ? 0 : &player;
}
extern "C" bool __fastcall HasMode(Raw* self,void*,int m) {
    assert(self==&player && m==PLAYER_MODE_VIEW_HERO); ++viewChecks; return stop==View;
}
extern "C" int __fastcall CurrentMode(Raw* self,void*) {
    assert(self==&player); ++currentChecks; return stop==Current ? PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON : PLAYER_MODE_CONTROL_CREATURE;
}
extern "C" Raw* __fastcall Hero(Raw* self,void*) {
    assert(self==&player); ++heroChecks; return stop==NoHero ? 0 : &hero;
}
extern "C" bool __fastcall IsBlocking(Raw* self,void*) { assert(self==&hero); ++blockChecks; return stop==Blocking; }
extern "C" Raw* __fastcall Carried(Raw* self,void*) { assert(self==&carrying); ++carriedChecks; return stop==NoCarried ? 0 : &item; }
extern "C" void* __fastcall Construct(void* self,void*,Raw* creature) {
    assert(creature==&hero && !dummy); dummy=self; ++constructed; return self;
}
extern "C" bool __fastcall Free(Raw* self,void*,void* action) {
    assert(self==&hero && action==dummy); ++freeChecks; return stop!=Busy;
}
extern "C" void __fastcall Destroy(void* self,void*) { assert(self==dummy); ++destroyed; dummy=0; }
extern "C" bool __fastcall Projectile(Raw* self,void*) { assert(self==&weapon); ++weaponChecks; return stop!=OtherWeapon; }
extern "C" Raw* __fastcall Enemy(Raw* self,void*) { assert(self==&targeting); ++enemyChecks; return stop==NoEnemy ? 0 : &opponent; }
extern "C" void __fastcall AddMode(Raw* self,void*,int m,bool replace) {
    assert(self==&player && !replace); ++added; mode=m;
}
int main() {
    heroComponents[0].key=TCI_TARGETING; heroComponents[0].value=&targeting;
    heroComponents[1].key=TCI_CARRYING; heroComponents[1].value=&carrying;
    itemComponents[0].key=TCI_WEAPON; itemComponents[0].value=&weapon;
    enemyComponents[0].key=TCI_TARGETED; enemyComponents[0].value=&targeted;
    map(hero,heroComponents,2); map(item,itemComponents,1); map(opponent,enemyComponents,1);
    field<void*>(&targeting,0)=targetingTable;
    targetingTable[0x74/4]=reinterpret_cast<void*>(&Enemy);
    unsigned long cases=0;
    const int players[]={-128,-1,0,1,127};
    for(int i=0;i<5;++i)
    for(int s=Normal;s<=Stab;++s)
    for(int aiming=0;aiming<=1;++aiming)
    for(int flag=0;flag<8;++flag) {
        stop=static_cast<Stop>(s); PcAiming=aiming!=0; expectedPlayer=players[i];
        field<signed char>(&eventData,4)=static_cast<signed char>(expectedPlayer);
        field<unsigned char>(&hero,0x91)=stop==DeadHero;
        field<unsigned long>(&hero,0x20)=1UL<<TCI_TARGETING;
        field<unsigned long>(&hero,0x28)=stop==NoCarrying ? 0 : 1UL<<(TCI_CARRYING-64);
        field<unsigned char>(&item,0x91)=stop==DeadCarried;
        field<unsigned long>(&item,0x28)=stop==NoWeapon ? 0 : 1UL<<(TCI_WEAPON-64);
        field<unsigned char>(&opponent,0x91)=stop==DeadEnemy;
        field<unsigned long>(&opponent,0x20)=stop==NoTargeted ? 0 : 1UL<<TCI_TARGETED;
        field<unsigned char>(&targeted,0xc)=static_cast<unsigned char>((flag<<3)|(stop==Stab ? TARGETING_STAB : 0));
        lookups=viewChecks=currentChecks=heroChecks=blockChecks=carriedChecks=0;
        constructed=freeChecks=destroyed=weaponChecks=enemyChecks=added=mode=0;
        RunPlayerMode(&world,0,&eventData);
        assert(viewChecks==1 && lookups==(stop==View?1:2));
        assert(currentChecks==(stop==Normal || stop>NoPlayer));
        assert(heroChecks==(stop==Normal || stop>Current));
        assert(blockChecks==(stop==Normal || stop>NoCarrying));
        assert(carriedChecks==(stop==Normal || stop>Blocking));
        assert(constructed==carriedChecks && destroyed==constructed && freeChecks==constructed && !dummy);
        assert(weaponChecks==(stop==Normal || stop> NoWeapon));
        int targets=stop==NoEnemy || stop==DeadEnemy ? 1 : (stop==Normal || stop>=NoTargeted ? 2 : 0);
        assert(enemyChecks==targets);
        bool expect=stop==Normal || stop==NoEnemy || stop==DeadEnemy || stop==NoTargeted;
        assert(added==int(expect));
        if(expect) assert(mode==(aiming ? PLAYER_MODE_PC_PROJECTILE_WEAPON_THIRD_PERSON_AIMING : PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON));
        ++cases;
    }
    std::printf("%lu optimized object cases\n0062d190_TEST PASS\n",cases);
}

#pragma comment(linker,"/alternatename:??1CCombatActionBase@@UAE@XZ=@Destroy@8")
#pragma comment(linker,"/alternatename:?AddMode@CPlayer@@QAEXW4EPlayerMode@@_N@Z=@AddMode@16")
#pragma comment(linker,"/alternatename:?GUsePCProjectileWeaponThirdPersonAimingMode@NGlobalConsole@@3_NA=_PcAiming")
#pragma comment(linker,"/alternatename:?IsProjectileWeapon@CTCWeapon@@QBE_NXZ=@Projectile@8")
#pragma comment(linker,"/alternatename:?IsFreeToPerformAction@CThingCreatureBase@@QBE_NABVCCreatureActionBase@@@Z=@Free@12")
#pragma comment(linker,"/alternatename:??0CCreatureAction_HeroRangedWeaponUseDummy@?A0x76dd1441@@QAE@AAVCThingCreatureBase@@@Z=@Construct@12")
#pragma comment(linker,"/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@Carried@8")
#pragma comment(linker,"/alternatename:?IsBlocking@CThingCreatureBase@@QBE_NXZ=@IsBlocking@8")
#pragma comment(linker,"/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Hero@8")
#pragma comment(linker,"/alternatename:?GetCurrentMode@CPlayer@@QBE?AW4EPlayerMode@@XZ=@CurrentMode@8")
#pragma comment(linker,"/alternatename:?HasMode@CPlayer@@QBE_NW4EPlayerMode@@@Z=@HasMode@12")
#pragma comment(linker,"/alternatename:?GetPlayer@CWorld@@IAEPAVCPlayer@@K@Z=@GetPlayer@12")
#pragma comment(linker,"/alternatename:@RunPlayerMode@12=?EAUseProjectileWeaponThirdPerson@CWorld@@QAEXPBVCGameEvent@@@Z")
#else
#include <cstdio>
#include <cstdlib>
#include "engine/ETargetingType.h"
static void check(bool v) { if (!v) std::exit(1); }
#include "engine/EPlayerMode.h"
#include "engine/ETCInterfaceType.h"
enum Stop { NORMAL, VIEW, NO_PLAYER, IN_MODE, NO_HERO, DEAD_HERO, NO_CARRY, BLOCKING, NO_ITEM, BUSY, DEAD_ITEM, NO_WEAPON, NOT_PROJECTILE, NO_ENEMY, DEAD_ENEMY, NO_TARGETED, STAB_TARGET };
static Stop stop;
static int calls, lookups, added, mode;
namespace NGlobalConsole { bool GUsePCProjectileWeaponThirdPersonAimingMode; }
struct CGameEvent { unsigned long GetPlayerNumber() const { return 2; } };
struct CTCWeapon { bool IsProjectileWeapon() const { return stop!=NOT_PROJECTILE; } };
struct CTCTargeted { unsigned long GetTargetingFlags() const { return stop==STAB_TARGET?TARGETING_STAB:TARGETING_ZTARGETING; } };
struct CThing {
    bool IsDead() const { return stop==DEAD_ITEM; }
    bool PeekTC(ETCInterfaceType kind, const CTCWeapon** out) const {
        check(kind==TCI_WEAPON); static CTCWeapon weapon; *out=&weapon; return stop!=NO_WEAPON;
    }
};
struct CTCCarrying {
    CThing* GetThingInPrimarySlot() const { static CThing item; return stop==NO_ITEM ? 0 : &item; }
};
struct CThingCreatureBase {
    bool IsDead() const { return stop==DEAD_ENEMY; }
    bool PeekTC(ETCInterfaceType kind, const CTCTargeted** out) const {
        check(kind==TCI_TARGETED); static CTCTargeted flag; *out=&flag; return stop!=NO_TARGETED;
    }
};
struct CTCTargetingBase {
    CThingCreatureBase* GetPBestEnemyCreatureForAttack() const {
        ++lookups; static CThingCreatureBase enemy; return stop==NO_ENEMY ? 0 : &enemy;
    }
};
struct CCreatureAction_HeroRangedWeaponUseDummy {
    explicit CCreatureAction_HeroRangedWeaponUseDummy(CThingCreatureBase&) {}
};
struct CThingPlayerCreature : CThingCreatureBase {
    bool IsDead() const { return stop==DEAD_HERO; }
    bool IsBlocking() const { return stop==BLOCKING; }
    bool IsFreeToPerformAction(const CCreatureAction_HeroRangedWeaponUseDummy&) const { return stop!=BUSY; }
    bool PeekTC(ETCInterfaceType kind, const CTCCarrying** out) const {
        check(kind==TCI_CARRYING); static CTCCarrying carrying; *out=&carrying; return stop!=NO_CARRY;
    }
    bool PeekTC(ETCInterfaceType kind, const CTCTargetingBase** out) const {
        check(kind==TCI_TARGETING); static CTCTargetingBase targeting; *out=&targeting; return true;
    }
};
struct CPlayer {
    bool HasMode(EPlayerMode m) const { check(m==PLAYER_MODE_VIEW_HERO); return stop==VIEW; }
    EPlayerMode GetCurrentMode() const { return stop==IN_MODE?PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON:PLAYER_MODE_VIEW_HERO; }
    CThingPlayerCreature* GetPControlledCreature() const { static CThingPlayerCreature hero; return stop==NO_HERO?0:&hero; }
    void AddMode(EPlayerMode m, bool flag) { check(!flag); ++added; mode=m; }
};
template<class T> static bool IS_THING_ALIVE(T* t) { return t && !t->IsDead(); }
struct CWorld {
    CPlayer* GetPlayer(unsigned long player) {
        check(player==2); ++calls; static CPlayer p; return calls==2 && stop==NO_PLAYER ? 0 : &p;
    }
    void EAUseProjectileWeaponThirdPerson(const CGameEvent* event);
};
void CWorld::EAUseProjectileWeaponThirdPerson(const CGameEvent* event)
{
    {
        CPlayer& player = *GetPlayer(event->GetPlayerNumber());
        if (player.HasMode(PLAYER_MODE_VIEW_HERO))
            return;
    }
    CPlayer* pplayer = GetPlayer(event->GetPlayerNumber());
    if (pplayer && pplayer->GetCurrentMode() != PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON) {
        CThingPlayerCreature* phero = pplayer->GetPControlledCreature();
        const CTCCarrying* ptc_carrying;
        if (phero && !phero->IsDead() && phero->PeekTC(TCI_CARRYING, &ptc_carrying) && !phero->IsBlocking()) {
            CThing* pcarried = ptc_carrying->GetThingInPrimarySlot();
            if (phero->IsFreeToPerformAction(CCreatureAction_HeroRangedWeaponUseDummy(*phero))) {
                const CTCWeapon* ptc_weapon;
                if (IS_THING_ALIVE(pcarried) && pcarried->PeekTC(TCI_WEAPON, &ptc_weapon) && ptc_weapon->IsProjectileWeapon()) {
                    const CTCTargetingBase* ptc_targ;
                    phero->PeekTC(TCI_TARGETING, &ptc_targ);
                    bool block_mode = false;
                    if (IS_THING_ALIVE(ptc_targ->GetPBestEnemyCreatureForAttack())) {
                        const CTCTargeted* ptc_targeted;
                        if (ptc_targ->GetPBestEnemyCreatureForAttack()->PeekTC(TCI_TARGETED, &ptc_targeted) && (ptc_targeted->GetTargetingFlags() & TARGETING_STAB))
                            block_mode = true;
                    }
                    if (!block_mode) {
                        EPlayerMode pl_mode;
                        if (NGlobalConsole::GUsePCProjectileWeaponThirdPersonAimingMode)
                            pl_mode = PLAYER_MODE_PC_PROJECTILE_WEAPON_THIRD_PERSON_AIMING;
                        else
                            pl_mode = PLAYER_MODE_USE_PROJECTILE_WEAPON_THIRD_PERSON;
                        pplayer->AddMode(pl_mode, false);
                    }
                }
            }
        }
    }
}
int main() {
    for (int scenario=NORMAL;scenario<=STAB_TARGET;++scenario) {
        for (int console=0;console<=1;++console) {
            stop=static_cast<Stop>(scenario); added=0; mode=-1; calls=0; lookups=0;
            NGlobalConsole::GUsePCProjectileWeaponThirdPersonAimingMode=(console!=0);
            CWorld world; CGameEvent event; world.EAUseProjectileWeaponThirdPerson(&event);
            bool permit=stop==NORMAL || stop==NO_ENEMY || stop==DEAD_ENEMY || stop==NO_TARGETED;
            check(added==(permit?1:0));
            check(mode==(permit?(console?46:34):-1));
            check(calls==(stop==VIEW?1:2));
            int expected=stop==NO_ENEMY || stop==DEAD_ENEMY?1:(stop==NORMAL || stop==NO_TARGETED || stop==STAB_TARGET?2:0);
            check(lookups==expected);
        }
    }
    std::puts("0062d190_TEST PASS");
    return 0;
}
#endif
