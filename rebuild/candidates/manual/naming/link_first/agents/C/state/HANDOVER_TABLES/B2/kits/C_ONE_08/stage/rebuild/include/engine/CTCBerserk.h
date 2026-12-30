#ifndef FABLE_ENGINE_CTCBERSERK_H
#define FABLE_ENGINE_CTCBERSERK_H
#ifdef FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CSpecialAbilitiesBerserkDef;
#ifdef FABLE_RETAIL_VT_CTCBERSERK
class CCharString; enum ETCInterfaceType;
#endif
class CTCBerserk:public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCBERSERK
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCBerserk(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCBerserk();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
#endif
#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
public:
static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_BERSERK;}
void IncreaseBerserkDamageToMeMultiplier();
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_WEAPONTRAIL
 // Row 0x00839100: Ego_r.pdb ?GetWeaponTrailAttack@CTCBerserk@@QBEJXZ / ?GetWeaponTrailKnockDown@CTCBerserk@@QBEJXZ
 // (retail 0x0078BED0 / 0x0078BEE0, landed under a descriptive name). Declarations only (and StatGetInterfaceType when ONHIT is off).
public:
#ifndef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_BERSERK;}
#endif
long GetWeaponTrailAttack() const;                                       // 0x0078BED0
long GetWeaponTrailKnockDown() const;                                    // 0x0078BEE0
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_CANBERSERKBLOCK
 // LF1 opt-in (link-first, row 0x0078BEF0): Ego_r.pdb 0x00792F50 / FableWin.pdb 0x0267ACC0 ?CanBerserkBlock@CTCBerserk@@QBE_NXZ, right after
 // the two weapon-trail getters (`mov eax,[ecx+68h] ; mov al,[eax+180h] ; ret`: PDef->CanBlockWhileBerserked). Declaration only.
public:
bool CanBerserkBlock() const;                                            // 0x0078BEF0
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_GETSUPERRUMBLE_ONE
public: void GetSuperRumble(float& level, float& smoothness, float& attack, float& decay) const;   // opt-in (row 0x0078BE70): both PDBs, 0x0078BE70. Declaration only.
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_INITABILITY_PASS29
public: void InitAbility();
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_DAMAGETOME_ONE
public: float GetBerserkDamageToMeMultiplier() const;                    // 0x0078BE40 ?GetBerserkDamageToMeMultiplier@CTCBerserk@@QBEMXZ (both PDBs)
#endif
public:void PlayHitEffectAtPos(const C3DVector& pos)const;
#ifdef FABLE_RETAIL_CTCBERSERK_DAMAGE_DECAPITATE_ONE
    // Opt-in (rows 0x0078BE50, 0x0078BFC0): both PDBs. Declarations only.
    float GetBerserkDamageToEnemyMultiplier() const;                     // 0x0078BE50
    bool ShouldAttackDecapitate() const;                                 // 0x0078BFC0
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_SETANIMATIONTIME_DECL
    // Ego_r.pdb / FableWin.pdb ?SetAnimationTime@CTCBerserk@@QAEXM@Z, out of line in retail. Declaration only.
    void SetAnimationTime(float seconds);                                // 0x0078BE60
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_CTOR
 // Nested opt-in (agent1022, row 0x0078C210): Ego_r.pdb / FableWin.pdb ??0CTCBerserk@@QAE@AAVCThing@@@Z (retail 0x0078C210, `ret 4`,
 // vtable 0x0126BB94) and the private ?SetLevel@CTCBerserk@@AAEXXZ (retail 0x0078BF00, landed). Declarations only, no layout change.
#ifndef FABLE_RETAIL_VT_CTCBERSERK
 CTCBerserk(CThing& thing);                                              // 0x0078C210
#endif
private:
 void SetLevel();                                                        // 0x0078BF00
public:
#endif
private:
 long Timer,DarkenEnvTimer;float StrengthPercentage,MaxIncreaseInStrength,ReleasedAnimationTimer;
 long AnimTimer;float BerserkDamageToMe,BerserkDamageToEnemy,BerserkScale,RumbleLevel,RumbleSmoothness,RumbleAttack,RumbleDecay;
 unsigned long BerserkingLoopingSound;long SpellLevel;bool JustReleased,AbilityInitialised;
 std::vector<CIntelligentPointer<CThing> > DependentThings;CIntelligentPointer<CThing> StartUpEffect,BerserkBodyEffect;
 CDefPointer<const CSpecialAbilitiesBerserkDef> PDef;void* RadialBlurFadeKey;bool Paused,Pausable,IsInCutscene;
#ifdef FABLE_RETAIL_CTCBERSERK_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCBERSERK
    virtual bool HasFrameUpdate() const;  // slot 8, 0x0078DAF0
#endif
public:
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_FRAMEUPDATE
    // Nested opt-in (hand3c3, row 0x0078D250 CTCBerserk::FrameUpdate): Ego_r.pdb / FableWin.pdb / Ego_d.pdb ?FrameUpdate@CTCBerserk@@UAEXXZ
    // (CTCBase slot 9, retail 0x0078D250) and the public ?CleanupAbility@CTCBerserk@@QAEX_N@Z (out of line at 0x0078CD80: FrameUpdate
    // pushes 0 and calls it at 0x0078D7CE, CancelForCutscene 0x0078D210 pushes 1). Declarations only, no layout change.
public:
#ifndef FABLE_RETAIL_VT_CTCBERSERK
    virtual void FrameUpdate();                                         // slot 9, 0x0078D250
#endif
    void CleanupAbility(bool in_cutscene);                              // 0x0078CD80
#endif
#ifdef FABLE_RETAIL_CTCBERSERK_CANCELFORCUTSCENE
    // Nested opt-in (b12 landing, row 0x0078D210): Ego_r.pdb / FableWin.pdb ?CancelForCutscene@CTCBerserk@@QAEXXZ (public, retail 0x0078D210).
    // Needs FABLE_RETAIL_CTCBERSERK_FRAMEUPDATE for CleanupAbility. Declaration only, no layout change.
public:
    void CancelForCutscene();                                           // 0x0078D210
#endif
};
FABLE_STATIC_ASSERT_AT(48, sizeof(CTCBerserk)==0x74);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CTCBerserk = 0x78.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CTCBerserk = 0x74.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CDefPointeeBase;

#pragma pack(push, 1)
#ifdef FABLE_RETAIL_VT_CTCBERSERK
class CCharString; enum ETCInterfaceType;
#endif
class CTCBerserk {
#ifdef FABLE_RETAIL_VT_CTCBERSERK
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCBerserk(CThing &);
public:
    virtual ~CTCBerserk();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
#endif
public:
#ifdef FABLE_RETAIL_CTCBERSERK_FLAT_SHOULDATTACKDECAPITATE_ONE
    // Opt-in (row 0x00857CB0) for the flattened view: both PDBs. Declaration only.
    bool ShouldAttackDecapitate() const;                                 // 0x0078BFC0
#endif
#ifndef FABLE_RETAIL_CTCBERSERK_VSLOTS
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
#endif
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    long             Timer;                                  // +0x0c
    long             DarkenEnvTimer;                         // +0x10
    float            StrengthPercentage;                     // +0x14
    float            MaxIncreaseInStrength;                  // +0x18
    float            ReleasedAnimationTimer;                 // +0x1c
    long             AnimTimer;                              // +0x20
    float            BerserkDamageToMe;                      // +0x24
    float            BerserkDamageToEnemy;                   // +0x28
    float            BerserkScale;                           // +0x2c
    float            RumbleLevel;                            // +0x30
    float            RumbleSmoothness;                       // +0x34
    float            RumbleAttack;                           // +0x38
    float            RumbleDecay;                            // +0x3c
    unsigned long    BerserkingLoopingSound;                 // +0x40
    long             SpellLevel;                             // +0x44
    bool             JustReleased;                           // +0x48
    bool             AbilityInitialised;                     // +0x49
    unsigned char    _pad_0x4a[0x2];                         // +0x4a
    unsigned char    DependentThings[0xc];                   // +0x4c vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned char    StartUpEffect[0x8];                     // +0x58 CIntelligentPointer<CThing>
    unsigned char    BerserkBodyEffect[0x8];                 // +0x60 CIntelligentPointer<CThing>
    CDefPointeeBase* PDef_Object;                            // +0x68 CDefPointer<CSpecialAbilitiesBerserkDef_const_>::Object
    void*            RadialBlurFadeKey;                      // +0x6c
    bool             Paused;                                 // +0x70
    bool             Pausable;                               // +0x71
    bool             IsInCutscene;                           // +0x72
    unsigned char    _pad_0x73[0x1];                         // +0x73
#ifdef FABLE_RETAIL_CTCBERSERK_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCBERSERK
    virtual bool HasFrameUpdate() const;  // slot 8, 0x0078DAF0
#endif
public:
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(106, sizeof(CTCBerserk) == 0x74);
#ifndef FABLE_RETAIL_CTCBERSERK_VSLOTS
FABLE_STATIC_ASSERT_AT(108, offsetof(CTCBerserk, __vftable) == 0x0);
#endif
FABLE_STATIC_ASSERT_AT(110, offsetof(CTCBerserk, Timer) == 0xc);
FABLE_STATIC_ASSERT_AT(111, offsetof(CTCBerserk, DarkenEnvTimer) == 0x10);
FABLE_STATIC_ASSERT_AT(112, offsetof(CTCBerserk, StrengthPercentage) == 0x14);
FABLE_STATIC_ASSERT_AT(113, offsetof(CTCBerserk, MaxIncreaseInStrength) == 0x18);
FABLE_STATIC_ASSERT_AT(114, offsetof(CTCBerserk, ReleasedAnimationTimer) == 0x1c);
FABLE_STATIC_ASSERT_AT(115, offsetof(CTCBerserk, AnimTimer) == 0x20);
FABLE_STATIC_ASSERT_AT(116, offsetof(CTCBerserk, BerserkDamageToMe) == 0x24);
FABLE_STATIC_ASSERT_AT(117, offsetof(CTCBerserk, BerserkDamageToEnemy) == 0x28);
FABLE_STATIC_ASSERT_AT(118, offsetof(CTCBerserk, BerserkScale) == 0x2c);
FABLE_STATIC_ASSERT_AT(119, offsetof(CTCBerserk, RumbleLevel) == 0x30);
FABLE_STATIC_ASSERT_AT(120, offsetof(CTCBerserk, RumbleSmoothness) == 0x34);
FABLE_STATIC_ASSERT_AT(121, offsetof(CTCBerserk, RumbleAttack) == 0x38);
FABLE_STATIC_ASSERT_AT(122, offsetof(CTCBerserk, RumbleDecay) == 0x3c);
FABLE_STATIC_ASSERT_AT(123, offsetof(CTCBerserk, BerserkingLoopingSound) == 0x40);
FABLE_STATIC_ASSERT_AT(124, offsetof(CTCBerserk, SpellLevel) == 0x44);
FABLE_STATIC_ASSERT_AT(125, offsetof(CTCBerserk, JustReleased) == 0x48);
FABLE_STATIC_ASSERT_AT(126, offsetof(CTCBerserk, AbilityInitialised) == 0x49);
FABLE_STATIC_ASSERT_AT(127, offsetof(CTCBerserk, DependentThings) == 0x4c);
FABLE_STATIC_ASSERT_AT(128, offsetof(CTCBerserk, StartUpEffect) == 0x58);
FABLE_STATIC_ASSERT_AT(129, offsetof(CTCBerserk, BerserkBodyEffect) == 0x60);
FABLE_STATIC_ASSERT_AT(130, offsetof(CTCBerserk, PDef_Object) == 0x68);
FABLE_STATIC_ASSERT_AT(131, offsetof(CTCBerserk, RadialBlurFadeKey) == 0x6c);
FABLE_STATIC_ASSERT_AT(132, offsetof(CTCBerserk, Paused) == 0x70);
FABLE_STATIC_ASSERT_AT(133, offsetof(CTCBerserk, Pausable) == 0x71);
FABLE_STATIC_ASSERT_AT(134, offsetof(CTCBerserk, IsInCutscene) == 0x72);

#endif
#endif // FABLE_ENGINE_CTCBERSERK_H
