// CControlsDef::CControlsDef() -- the definition's default constructor: the def bases, then the empty member vector
// Leaf: ??0CControlsDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00430430, 60 bytes, thiscall, plain `ret`.
// Identity (proven): stores vtable 0x01230E84 (RTTI .?AVCControlsDef@@); Ego_r.pdb CControlsDef is CParentDefClassBase plus Controls (vector<CActionInputControl>) and the six Toggle* bools.
// Callees: CResource::CResource() 0x009FBEC0.
// Model (DEF12 port, 2026-12-06; pdcbG unit, PRIORITY def13 ??1 debt): the shared engine/CParentDefClassBase.h (FABLE_RETAIL_CPARENTDEFCLASSBASE: R1,
//   ~CParentDefClassBase compiler-generated in Ego_r + FableWin; the inline base ctors; typed CDefString / CVectorMap members). engine/ has no CControlsDef.h,
//   so the class is declared here over the shared base (Ego_r.pdb members at retail offsets, its three def overrides with the PDB spellings for the
//   complete vftable 0x01230E84). Both PDBs mark this default ctor compiler-generated; 0x00430430 is that implicit ctor's COMDAT, defined here through the declaration the HEAD row already had (R1:
//   the implicit form, an Option S thin row of the landed Alloc whose object emits the identical COMDAT, is RULINGS_NEEDED 4). Replaces the row-local novtable chain whose CVectorMap had no destructor, so its
//   ??1CParentDefClassBase@@UAE@XZ copy was 1 instruction (jmp ??1CResource); this object's copy is now 0x00430300's (12).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CParentDefClassBase.h"
#include "engine/CActionInputControl.h"
#include "stlport/fable_containers.h"

class CPersistContext;
class CControlsDef : public CParentDefClassBase {                // vftable 0x01230E84 (RTTI .?AVCControlsDef@@ : CParentDefClassBase)
public:
    CControlsDef();                                              // 0x00430430 (??0CControlsDef@@QAE@XZ)
    virtual void Transfer(CPersistContext&);                     // slot 18 0x004330F0
    virtual void Copy(const CDefClassBase*);                     // slot 19 0x00431E70
    virtual unsigned long GetSizeofClass();                      // slot 20 0x00430470
    std::vector<CActionInputControl> Controls;                   // +0x3C
    bool ToggleZTarget;                                          // +0x48
    bool ToggleSpells;                                           // +0x49
    bool ToggleSneak;                                            // +0x4A
    bool ToggleExpressionMenu;                                   // +0x4B
    bool ToggleExpressionShift;                                  // +0x4C
    bool FlourishNeedsAttackButtonHeld;                          // +0x4D
};
FABLE_STATIC_ASSERT(offsetof(CControlsDef, Controls) == 0x3C);
FABLE_STATIC_ASSERT(sizeof(CControlsDef) == 0x50);

CControlsDef::CControlsDef()
{
}
