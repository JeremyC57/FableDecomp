// CTCMultiStrike::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCMultiStrike@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CCE10, thiscall, tail jump to FinalCleanup 0x007CCD70 (no ret).
// Identity (P4A_R11B4; rulings R11b, R11d item e): CTCMultiStrike vftable 0x0126EE0C slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCMultiStrike; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCMultiStrike_FinalCleanup -> ForwardTarget_007ccd70 (the file keeps its name, ruling NAME-R1).
// Header: engine/CTCMultiStrike.h, its original-declarations branch (both PDBs' full declaration list, which carries OnRemove), with the
//   opt-ins of the landed row CTCMultiStrike_ApplyEffectOnWeapon_007ccf50.cpp that this body needs.
#define FABLE_RETAIL_CTCMULTISTRIKE_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCMULTISTRIKE_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CTCMultiStrike.h"
void CTCMultiStrike::OnRemove()
{
    FinalCleanup();
}
