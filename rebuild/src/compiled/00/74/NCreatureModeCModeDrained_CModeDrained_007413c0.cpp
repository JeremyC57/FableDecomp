// NCreatureMode::CModeDrained::CModeDrained(CThing& thing) -- the CModeStandBase base constructor with the owner, this mode's vtable, the CAnimFilterOfGroup
//   member Filter (+0x68) built from "DRAINED" through an implicit CCharString temporary (string assigned, CRC of the source string stored), then PDrainer (+0x74,
//   CIntelligentPointer<CThing>) set to null and DrainerMode (+0x7C) = 0
// Leaf: ??0CModeDrained@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007413C0, thiscall, `ret 4`: CModeStandBase::CModeStandBase 0x00861E00, the vtable 0x01268234, the filter
//   (CCharString 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 / ~ 0x0099EAE0, CCRC::Calc 0x004014A0), CBaseIntelligentPointer::CBaseIntelligentPointer
//   0x00A01B10, the CIntelligentPointer<CThing> vtable 0x01238C6C, SetPItem(0) 0x00A01B90, `mov [esi+7Ch],0`.
// Identity: Ego_r.pdb + FableWin.pdb ??0CModeDrained@NCreatureMode@@QAE@AAVCThing@@@Z (both PDBs' type records: a user-declared public ctor taking CThing&; the
//   other overload (CThing&, CThing&) is 0x00868220); the vtable it stores is RTTI .?AVCModeDrained@NCreatureMode@@ (direct base CModeStandBase@0); its caller is
//   NCreatureMode::CModeDrained::Alloc 0x00742C10.
// Respell (agent BEH2, modeunits2 run; BEH round three's held list): was ??0CModeDrained@NCreatureMode@@QAE@PAVCThing@@@Z on a row-local CModeStandBase /
//   CCharString / CAnimFilterOfGroup / CCRC / CBaseIntelligentPointer model; now on the shared engine/CModeStandBase.h (??0CModeStandBase@@QAE@AAVCThing@@@Z
//   0x00861E00), engine/CAnimFilterOfGroup.h with its inline constructor (FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR) and engine/CIntelligentPointer.h,
//   in the form of the landed siblings 0x00741730 (ChargeForcePush) and BEH u2 0x00740340 (JackOfBladesFloat).
// Members: Ego_r.pdb CModeDrained (struct_layouts_egor.tsv, sizeof 0x80): Filter +0x68, PDrainer +0x74, DrainerMode +0x7C (ulong).
//   Virtuals declared as the landed sibling rows spell them: GetType 0x00741460, GetAnimFilter 0x00741470.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"                                     // PDrainer(0): CIntelligentPointer<CThing>(CThing*) converts through CBaseObject
namespace NCreatureMode {
class CModeDrained : public CModeStandBase {
public:
    CModeDrained(CThing& thing);
    virtual unsigned long GetType() const;                               // 0x00741460
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x00741470
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    CIntelligentPointer<CThing> PDrainer;                                // +0x74
    unsigned long DrainerMode;                                           // +0x7c
};
CModeDrained::CModeDrained(CThing& thing)
    : CModeStandBase(thing), Filter("DRAINED"), PDrainer(0), DrainerMode(0)
{
}
}
