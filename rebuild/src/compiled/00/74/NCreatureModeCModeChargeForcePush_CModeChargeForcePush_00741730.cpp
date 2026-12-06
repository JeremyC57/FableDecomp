// NCreatureMode::CModeChargeForcePush::CModeChargeForcePush(CThing& thing) -- the CModeStandBase base constructor with the owner, this mode's
//   vtable, the CAnimFilterOfGroup member Filter (+0x68) built from "FORCE_PUSH" through an implicit CCharString temporary, then
//   OnlyHitEnemies (+0x74) = false
// Leaf: ??0CModeChargeForcePush@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00741730, thiscall, `ret 4`.
// Identity: Ego_r.pdb + FableWin.pdb ??0CModeChargeForcePush@NCreatureMode@@QAE@AAVCThing@@@Z (both PDBs' type records: a user-declared public
//   ctor taking CThing&); RTTI .?AVCModeChargeForcePush@NCreatureMode@@ (direct base CModeStandBase@0); its caller is
//   NCreatureMode::CModeChargeForcePush::Alloc 0x00742CA0.
// Respell (agent BEH round three): was ??0CModeChargeForcePush@@QAE@PAVCThing@@@Z on the stand-in base CModeBase_00861e00 with local
//   CCharString / CAnimFilterOfGroup / CCRC models; now the class in namespace NCreatureMode over the shared engine/CModeStandBase.h
//   (??0CModeStandBase@@QAE@AAVCThing@@@Z 0x00861E00) and engine/CAnimFilterOfGroup.h with its inline constructor
//   (FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR: Group 0x0099E4B0 / operator= 0x0099EFB0, GroupCRC = the source string's CRC through the
//   inline CCharString::GetCRC, CCRC::Calc 0x004014A0).
// Members: Ego_r.pdb CAnimFilterOfGroup Filter +0x68, bool OnlyHitEnemies +0x74 (struct_layouts_egor.tsv; the old row called it m_pushed).
//   Virtuals declared as the landed sibling rows spell them: GetType 0x007417B0, GetAnimFilter 0x007417C0, OnActivate 0x008D6960,
//   OnDeactivate 0x008D6980.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeChargeForcePush : public CModeStandBase {
public:
    CModeChargeForcePush(CThing& thing);
    virtual unsigned long GetType() const;                               // 0x007417B0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x007417C0
    virtual void OnActivate();                                           // 0x008D6960
    virtual void OnDeactivate();                                         // 0x008D6980
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    bool OnlyHitEnemies;                                                 // +0x74
};
CModeChargeForcePush::CModeChargeForcePush(CThing& thing)
    : CModeStandBase(thing), Filter("FORCE_PUSH"), OnlyHitEnemies(false)
{
}
}
