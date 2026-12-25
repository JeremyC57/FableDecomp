// Leaf: ??0CModeCreatureIsProjectile@NCreatureMode@@QAE@AAVCThing@@@Z
// NCreatureMode::CModeCreatureIsProjectile::CModeCreatureIsProjectile(CThing*) -- creature-mode ctor: filter at +0x74, owner kept at +0x84
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D7D60.
// The owner argument stays in ebx across the base ctor and lands at +0x84 after the temporary dies (a plain initialiser).
// Shared shape (same family as the landed CModeBerserk ctor @ 0x007409C0): the base constructor
// @ 0x00861E00 runs with the owner, the class vtable (0x01285728) is installed, then the
// CAnimFilterOfGroup member at +0x74 (vtable 0x01267568) is built from an implicit CCharString
// conversion temporary of the literal @ 0x01285758: its inline ctor default-constructs the string
// (0x0099E4B0), assigns the name (0x0099EFB0) and stores the CRC (0x004014A0, __fastcall
// seed/data/length; the empty literal 0x0129AAF4 when the string has no block). The temporary dies
// (0x0099EAE0) before the remaining initialisers run.
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CModeCreatureIsProjectile@NCreatureMode@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CModeCreatureIsProjectile@NCreatureMode@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Class (account C, 2026-12-24): the shared engine/CModeStandBase.h and engine/CAnimFilterOfGroup.h in place of the local copies; the class table 0x01285728 has retail's 12 slots.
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
#include "engine/C3DVector.h"
namespace NCreatureMode {
class CModeCreatureIsProjectile : public CModeStandBase {
public:
    CModeCreatureIsProjectile(CThing& thing);                            // 0x008D7D60
    virtual unsigned long GetType() const;                               // slot 1, 0x008E3640
    virtual void FrameUpdate();                                          // slot 3, 0x008E1670
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x008E3650
    virtual void OnActivate();                                           // slot 5, 0x008D6690
    virtual void OnDeactivate();                                         // slot 6, 0x008D90B0
private:
    C3DVector StartThrow;                                                // +0x68 (not touched by the constructor)
    CAnimFilterOfGroup Filter;                                           // +0x74
    unsigned long OldTargetFlags;                                        // +0x80 (not touched by the constructor)
    CThing* PThrower;                                                    // +0x84
};
CModeCreatureIsProjectile::CModeCreatureIsProjectile(CThing& thing)
    : CModeStandBase(thing), Filter("HELP_I_AM_A_PROJECTILE"), PThrower(&thing)
{
}
}
