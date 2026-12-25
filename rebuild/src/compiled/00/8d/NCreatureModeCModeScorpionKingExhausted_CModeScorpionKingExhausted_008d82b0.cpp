// NCreatureMode::CModeScorpionKingExhausted::CModeScorpionKingExhausted(CThing&) -- creature-mode ctor: filter at +0x6c, owner at +0x78
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D82B0.
// Leaf: ??0CModeScorpionKingExhausted@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (PLAN7 Q2, 2026-12-18): the self is now the PDB reference form ??0CModeScorpionKingExhausted@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin;
//   was the pointer form ...@@QAE@PAVCThing@@@Z, which the Alloc 0x0073A290 now also leaves). Signature only: the bytes are the same.
// Label correction: the catalog row says CModeCreatureIsProjectile, but the vtable store 0x012858A0 is NCreatureMode::CModeScorpionKingExhausted (rtti-vtables.tsv).
// Shared shape (same family as the landed CModeBerserk ctor @ 0x007409C0): the base constructor
// @ 0x00861E00 runs with the owner, the class vtable (0x012858A0) is installed, then the
// CAnimFilterOfGroup member at +0x6c (vtable 0x01267568) is built from an implicit CCharString
// conversion temporary of the literal @ 0x012858D0: its inline ctor default-constructs the string
// (0x0099E4B0), assigns the name (0x0099EFB0) and stores the CRC (0x004014A0, __fastcall
// seed/data/length; the empty literal 0x0129AAF4 when the string has no block). The temporary dies
// (0x0099EAE0) before the remaining initialisers run.
// Class (account C, 2026-12-24): the shared engine/CModeStandBase.h and engine/CAnimFilterOfGroup.h in place of the local copies; the class table 0x012858a0 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
class CThingCreatureBase;
namespace NCreatureMode {
class CModeScorpionKingExhausted : public CModeStandBase {
public:
    CModeScorpionKingExhausted(CThing& thing);                           // 0x008D82B0
    virtual unsigned long GetType() const;                               // slot 1, 0x008E3800
    virtual void FrameUpdate();                                          // slot 3, 0x008E10E0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x008E3810
    virtual void OnActivate();                                           // slot 5, 0x008DA2E0
    virtual void OnDeactivate();                                         // slot 6, 0x008DA3B0
private:
    long RecoveryCount;                                                  // +0x68 (not touched by the constructor)
    CAnimFilterOfGroup Filter;                                           // +0x6c
    CThingCreatureBase* PCreature;                                       // +0x78
    bool bRecovering;                                                    // +0x7c
};
CModeScorpionKingExhausted::CModeScorpionKingExhausted(CThing& thing)
    : CModeStandBase(thing), Filter("EXHAUSTED"), PCreature((CThingCreatureBase*)&thing)
{
}
}
