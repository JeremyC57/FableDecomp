// NCreatureMode::IsAvailableForHeroSprint(const CThing& thing) -- sprinting is available to the idle main-player hero in movement state 3 whose special-movement component allows it, in a stand (1), weapon-stand (4) or berserk (0x24) mode, not casting lightning and not carrying a too-heavy weapon
// Leaf: ?IsAvailableForHeroSprint@NCreatureMode@@YI_NABVCThing@@@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085F470, length 236 bytes. `__fastcall` free function (ecx = the thing), bool in al.
// Mangled (Ego_r.pdb): ?IsAvailableForHeroSprint@NCreatureMode@@YI_NABVCThing@@@Z.
// Callees: CPlayerManager::IsThingMainPlayer 0x004497C0 (CMainGameComponent::Get() 0x013B86A0 +0x1C), CThingCreatureBase::
//   IsPerformingAnyAction 0x006622A0, CVectorMap LowerBound 0x004365B0 (const, twice), CTCHeroSpecialMovement::
//   IsAvailableForSprint 0x007E0700 (interface 0xDF, bit 31 of word 6 = the `jns` test), GetCurrentMode 0x0073A6E0, the
//   mode's slot 1, NCreatureMode::IsCarryingTooHeavyWeapon 0x0085EF70 (same TU). Interface 0x94 = CTCWillLightning.
// Data: the sprint-enable byte @ 0x013B86C5.
// Shape: one `&&` chain; the second interface lookup reuses the first lookup's map pointer (esi).
// Layout (retail, local model; no retail-accurate CThing header exists): CThing type tag +0x10 (2 = creature), interface
//   present-bit words +0x20 (word = type >> 5), interface map {first,last,end} +0x44, ThingTypeFlags +0x6C (bit 1 physical,
//   bit 3 creature), PBaseDef +0x70, scan bits +0x91 (Dead = bit 0), CThingPhysical flag byte +0xBC, CThingCreatureBase
//   PCurrentAction +0x100 (CCountedPointer<CCreatureActionBase>::Object) and movement state +0x200 (landed models 0x0085EE90,
//   0x006E0DF0, 0x004497C0). The interface map is CVectorMap<ETCInterfaceType,CTCBase*>: const LowerBound 0x004365B0,
//   non-const 0x0040F020. Interface 0x31 = CTCCreatureModeManager (GetCurrentMode 0x0073A6E0, IsModeActive 0x0073A8A0,
//   RemoveMode 0x0073ABA0; the manifest labels "CPixelShader::CountReferences" / "CPlayer::HasMode" are propagated twins).
//   A mode's vtable slot 1 (+4) returns its NCreatureMode::EMode number (read from each CMode*::vfunc_1 body).
// Name fix (agentNF6 2026-11-10): CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 is ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ (Ego_r.pdb / FableWin.pdb; engine/CTCCreatureModeManager.h): const, returns a reference to the nested CTCCreatureModeManager::CModeBase.
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> CTCInterfaceEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:                                 // CVectorMap<ETCInterfaceType, CTCBase*> (retail vector: first/last/end)
public:
    CTCInterfaceEntry* first;
    CTCInterfaceEntry* last;
    CTCInterfaceEntry* end;
    const CTCInterfaceEntry* LowerBound(const ETCInterfaceType& type) const;   // 0x004365B0
    CTCInterfaceEntry* LowerBound(const ETCInterfaceType& type);         // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCInterfaceMap;

class CTCCreatureModeManager { public:
    class CModeBase {                                       // CTCCreatureModeManager::CModeBase
public:
    virtual void v00();
    virtual long GetType() const;                       // slot 1 (+4): NCreatureMode::EMode
};                 // CTCCreatureModeManager::CModeBase (Ego_r.pdb / FableWin.pdb nested class)                          // interface 0x31
public:
    CTCCreatureModeManager::CModeBase& GetCurrentMode() const;                  // 0x0073A6E0
    bool IsModeActive(unsigned long mode) const;        // 0x0073A8A0
    void RemoveMode(unsigned long mode);                // 0x0073ABA0
};
#define VF(n) virtual void v##n();
class CCreatureActionBase {
public:
    VF(00) VF(01) VF(02) VF(03) VF(04) VF(05) VF(06) VF(07) VF(08) VF(09)
    VF(10) VF(11) VF(12) VF(13) VF(14) VF(15) VF(16) VF(17) VF(18) VF(19)
    VF(20) VF(21) VF(22) VF(23) VF(24) VF(25) VF(26) VF(27) VF(28) VF(29)
    VF(30) VF(31)
    virtual bool IsPhysicsPushableByHero() const;                 // slot 32 (+0x80)
    virtual bool IsAlwaysPhysicsPushableBySelfAvoidance() const;  // slot 33 (+0x84)
    VF(34) VF(35) VF(36) VF(37) VF(38) VF(39) VF(40) VF(41) VF(42) VF(43) VF(44)
    virtual bool IsToEvadeAllHits() const;              // slot 45 (+0xB4)
    virtual bool IsToCauseRecoil() const;               // slot 46 (+0xB8)
    virtual bool IsAbleToBeAttacked() const;            // slot 47 (+0xBC)
    virtual bool IsPlayHitResponse() const;             // slot 48 (+0xC0)
    VF(49)
    virtual bool IsPreventingLookTurning() const;       // slot 50 (+0xC8)
};
class CPlayer;
class CDefClassBase;
enum ETargetingType { TARGETING_TYPE_NONE };
class CThing {
public:
    VF(t00) VF(t01) VF(t02) VF(t03) VF(t04) VF(t05) VF(t06) VF(t07) VF(t08) VF(t09)
    VF(t10) VF(t11) VF(t12) VF(t13) VF(t14) VF(t15) VF(t16) VF(t17) VF(t18) VF(t19)
    VF(t20) VF(t21) VF(t22) VF(t23) VF(t24) VF(t25) VF(t26) VF(t27) VF(t28) VF(t29)
    VF(t30) VF(t31) VF(t32) VF(t33) VF(t34) VF(t35) VF(t36) VF(t37) VF(t38) VF(t39)
    VF(t40) VF(t41) VF(t42) VF(t43) VF(t44) VF(t45) VF(t46) VF(t47) VF(t48) VF(t49)
    VF(t50) VF(t51) VF(t52) VF(t53) VF(t54) VF(t55) VF(t56) VF(t57) VF(t58) VF(t59)
    VF(t60) VF(t61) VF(t62) VF(t63) VF(t64) VF(t65) VF(t66) VF(t67) VF(t68) VF(t69)
    VF(t70) VF(t71) VF(t72) VF(t73) VF(t74) VF(t75) VF(t76)
    virtual bool IsPlayer() const;                      // slot 77 (+0x134): CThingPlayerCreature true, CThingAICreature false
    unsigned char   _pad04[0x10 - 0x04];
    unsigned char   ThingTypeTag;                       // +0x10 (2 = creature)
    unsigned char   _pad11[0x20 - 0x11];
    unsigned long   m_tcPresent[9];                     // +0x20 interface present bits
    CTCInterfaceMap m_tcs;                              // +0x44
    unsigned char   _pad50[0x6c - 0x50];
    unsigned long   ThingTypeFlags;                     // +0x6C THING_TYPE_* bits (1 physical, 3 creature)
    CDefClassBase*  PBaseDef;                           // +0x70 CDefPointer<const CThingDef>::Object
    unsigned char   _pad74[0x91 - 0x74];
    unsigned char   Dead : 1;                           // +0x91 bit 0
    unsigned char   _bits91 : 7;
    unsigned char   _pad92[0xbc - 0x92];
    unsigned char   PhysicalFlags;                      // +0xBC (CThingPhysical)
    unsigned char   _padbd[0xc0 - 0xbd];
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return m_tcPresent[type >> 5] & (1UL << (type & 31)); }
    FABLE_FORCEINLINE CTCBase* GetTC(long type) const
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        const CTCInterfaceMap* map = &m_tcs;
        const CTCInterfaceEntry* it = map->LowerBound(key);
        return (it == map->last || type < it->first ? map->last : it)->second;
    }
    FABLE_FORCEINLINE CTCBase* GetTC(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CTCInterfaceMap* map = &m_tcs;
        const CTCInterfaceEntry* it = map->LowerBound(key);
        return (it == map->last || type < it->first ? map->last : it)->second;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long type) const
    {
        if (HasTC(type)) {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            const CTCInterfaceMap* map = &m_tcs;
            const CTCInterfaceEntry* it = map->LowerBound(key);
            *ppOut = (T*)((it == map->last || type < it->first) ? map->last : it)->second;
            return true;
        }
        return false;
    }
    CPlayer& GetPlayer();                               // 0x004C7A10
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long type)
    {
        if (HasTC(type)) {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            CTCInterfaceMap* map = &m_tcs;
            const CTCInterfaceEntry* it = map->LowerBound(key);
            *ppOut = (T*)((it == map->last || type < it->first) ? map->last : it)->second;
            return true;
        }
        return false;
    }
    FABLE_FORCEINLINE const CTCCreatureModeManager* GetModeManager() const { return (const CTCCreatureModeManager*)GetTC(0x31); }
    FABLE_FORCEINLINE CTCCreatureModeManager* GetModeManager() { return (CTCCreatureModeManager*)GetTC(0x31); }
};
class CThingCreatureBase : public CThing {
public:
    unsigned char        _padc0[0x100 - 0xc0];
    CCreatureActionBase* PCurrentAction;                // +0x100
    unsigned char        _pad104[0x200 - 0x104];
    long                 MovementState;                 // +0x200 (3 tested by the sprint check)
    bool IsPerformingAnyAction() const;                 // 0x006622A0
};
class CPlayerManager {
public:
    bool IsThingMainPlayer(const CThing& thing) const;  // 0x004497C0
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private:
public:
    unsigned char   _pad00[0x1c];
    CPlayerManager* PlayerManager;                      // +0x1C
};
class CTCHeroSpecialMovement {                          // interface 0xDF
public:
    bool IsAvailableForSprint() const;                  // 0x007E0700
};
namespace NGlobalConsole { extern bool EnableHeroSprint; }   // 0x013B86C5 (Ego_d)
namespace NCreatureMode {
bool __fastcall IsAvailableForHeroSprint(const CThing& thing);
bool __fastcall IsCarryingTooHeavyWeapon(const CThing& thing);
}

bool __fastcall NCreatureMode::IsAvailableForHeroSprint(const CThing& thing)
{
    const CThingCreatureBase& creature = (const CThingCreatureBase&)thing;
    if (NGlobalConsole::EnableHeroSprint && CMainGameComponent::Get()->PlayerManager->IsThingMainPlayer(thing) && !creature.IsPerformingAnyAction()
        && creature.MovementState == 3 && thing.HasTC(0xdf)
        && ((const CTCHeroSpecialMovement*)thing.GetTC(0xdf))->IsAvailableForSprint() && thing.HasTC(0x31)) {
        long mode = thing.GetModeManager()->GetCurrentMode().GetType();
        if ((mode == 1 || mode == 4 || mode == 0x24) && !thing.HasTC(0x94) && !IsCarryingTooHeavyWeapon(thing))
            return true;
    }
    return false;
}