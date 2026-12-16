// CAIStateGroup_MinionGuardReactToBribe::IsRunnable() -- with the guard's bribe component: react at once to a pending bribe (latch the live hero, no bribe received), else react while a bribe offered within the last 4 seconds is newer than 7 seconds after the last reaction (bribe received)
// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardReactToBribe@@UAE_NXZ
// Identity (P4A_E3C): self ?IsRunnable@CAIStateGroup_MinionGuardReactToBribe@@UAE_NXZ, slot 11 of CAIStateGroup_MinionGuardReactToBribe's
//   vftable 0x0128B26C, in the Ego_r.pdb and FableWin.pdb name sets; declared by engine/CAIStateGroup_MinionGuardReactToBribe.h
//   FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27 (as the CTCGuard rows use it). Was the row-local
//   ?IsRunnable@CAIStateGroupMinionGuardReactToBribeMethods@@QAE_NXZ. Callee 0x008FCF90 is the base's protected
//   ?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ (Ego_r.pdb; engine/CAIStateGroupBase.h, _AIACTIONS + _SPEECH; the table
//   already binds it at 0x008FCF90 from 0x009162F0), was the Methods stand-in ?GetPPlayerManager@CAIStateGroupMinionGuardReactToBribeMethods@@.
//   PHero is read through the row's CIntelligentPointerHero view as before; the brain at +0x04 by offset.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90). Spellings unified: 0048c740: ?IS_THING_ALIVE_Pointer@@YI_NABUCBaseIntelligentPointer@@@Z -> ?IS_THING_ALIVE_Pointer@@YI_NABVCBaseIntelligentPointer@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Naming wave 18: the global stand-in FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00933310, length 352 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0xb4, bit 20 of +0x34), CAIStateGroupBase::
//          GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0,
//          CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (temporary vtable 0x01231C4C), CWorld::GetFrame
//          @ 0x0049D870, IS_THING_ALIVE<CIntelligentPointer<...>> @ 0x0048C740 (__fastcall, out of line at the second test).
// Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Shape: `HasTC` (dword test against memory) then the out-param pick; a same-TU LowerBound stand-in lets the PHero
//          temporaries overlay the dead key slot (8-byte frame); PHero is assigned through a frame temporary with
//          the named-item operator= (the member address is formed after the temporary's GetPItem); the first
//          IS_THING_ALIVE is inline, the second the out-of-line template.
// Layout: engine/CAIStateGroup_MinionGuardReactToBribe.h (PHero +0x14, FrameLastReactedToReceiveing +0x1c,
//          HasRecievedBribe +0x20); PBrain is the first dword at +0x04; the 0xb4 component's +0x10 / +0x40 are descriptive.
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27
#include "engine/CAIStateGroup_MinionGuardReactToBribe.h"

class CTCBase;
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingPlayerCreature : public CThing { };
struct CTCGuardBribe {                          // interface 0xb4 (descriptive)
    unsigned char _pad[0x10];
    long PendingBribe;                          // +0x10 (descriptive: negative while a bribe awaits a reaction)
    unsigned char _pad14[0x40 - 0x14];
    long FrameBribeOffered;                     // +0x40 (descriptive)
};
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;                    // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CWorld { public: static long __fastcall GetFrame(); };            // 0x0049D870
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CBaseObject;
#include "engine/CIntelligentPointer.h"
struct CIntelligentPointerHero : CBaseIntelligentPointer {   // CIntelligentPointer<CThingPlayerCreature>, vtable 0x01231C4C
    virtual void v00();
    FABLE_FORCEINLINE CIntelligentPointerHero(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
    FABLE_FORCEINLINE CIntelligentPointerHero& operator=(const CIntelligentPointerHero& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem((CBaseObject*)item); return *this; }
};
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}
bool __fastcall IS_THING_ALIVE_Pointer(const CBaseIntelligentPointer& p);   // 0x0048C740 (IS_THING_ALIVE<CIntelligentPointer<T>>)
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

static FABLE_FORCEINLINE CThing* GetCreature(const CAIStateGroup_MinionGuardReactToBribe* group) { return (*(CAIBrain* const*)((const char*)group + 0x04))->PCreature; }
bool CAIStateGroup_MinionGuardReactToBribe::IsRunnable()
{
    CThing* creature = GetCreature(this);
    if (creature->HasTC(TCI_GUARD)) {
        CTCGuardBribe* bribe;
        creature->GetTC(TCI_GUARD, &bribe);
        if (bribe->PendingBribe < 0) {
            (*(CIntelligentPointerHero*)&PHero) = CIntelligentPointerHero(GetPlayerManager().GetMainPlayer().GetPControlledCreature());
            if (IS_THING_ALIVE((*(CIntelligentPointerHero*)&PHero))) {
                HasRecievedBribe = false;
                return true;
            }
        }
        long deadline = bribe->FrameBribeOffered + CMainGameComponent::GetConstantFPS() * 4;
        long earliest = CMainGameComponent::GetConstantFPS() * 7 + FrameLastReactedToReceiveing;
        if (CWorld::GetFrame() < deadline && deadline > earliest) {
            (*(CIntelligentPointerHero*)&PHero) = CIntelligentPointerHero(GetPlayerManager().GetMainPlayer().GetPControlledCreature());
            if (IS_THING_ALIVE_Pointer((*(CIntelligentPointerHero*)&PHero))) {
                HasRecievedBribe = true;
                return true;
            }
        }
    }
    return false;
}