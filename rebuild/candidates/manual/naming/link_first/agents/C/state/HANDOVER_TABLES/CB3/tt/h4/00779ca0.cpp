// CTCDExperienceOrb::CTCDExperienceOrb(CThing&) -- driver component of an experience orb: CTCDriverBase(parent), target cleared, two indices at -1, first-update flag set, collected flag cleared
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the two -1 indices as records with an inline (-1) constructor: the zero register is set before `or eax,-1` as in retail
// Leaf: ??0CTCDExperienceOrb@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDriverBase(CThing&) (0x00771200, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00779CA0, length 46 bytes (+2 int3 padding).
// Callee: CTCDriverBase::CTCDriverBase(CThing&) @ 0x00771200 (CTCBase(parent), vtable 0x0126A79C, then the parent's
// virtual slot 28 with 1). Vtable 0x0126ABFC = CTCDExperienceOrb (rtti-vtables.tsv).
// Label correction: the manifest "CTCShotDefinitionMultiArrow::CTCShotDefinitionMultiArrow" is propagated; the vtable stored
// is CTCDExperienceOrb's.
// Shape: speed TU; the zero and -1 registers (`xor ecx,ecx ; or eax,-1`) are set up before the vtable store and every
// initialiser follows it in declaration order (+0x18 is left alone).
// TU: the destructor 0x00779CD0 is in the same file. Only then the deleting destructor 0x0077ACE0 beside the class table 0x0126ABFC takes it in line (93 bytes), as Fable.exe has it.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RESET
#define FABLE_RETAIL_VT_CTCDEXPERIENCEORB       // every virtual function of the class, in the order of the FableWin.pdb class record
#include "engine/ETCInterfaceType.h"
#include "engine/CSubDefClassBase.h"
class CExperienceDef : public CSubDefClassBase { };             // RTTI CExperienceDef : CSubDefClassBase : CDefClassBase
#include "engine/CTCDExperienceOrb.h"

CTCDExperienceOrb::CTCDExperienceOrb(CThing& parent)
    : CTCDriverBase(parent)
    , ExperiencePoints(-1)
    , CombinationImmunityTimer(-1)
    , DecayOverTime(true)
    , PickedUp(false)
{
}

CTCDExperienceOrb::~CTCDExperienceOrb()
{
    PDef.Reset(0);
}
