// CTCFineDialogue::~CTCFineDialogue() -- the fine-dialogue thing component leaves the global TC list, then the CTCBase
// destructor runs (retail stores vtable 0x01270274 = ??_7CTCFineDialogue@@6B@, calls 0x00686DF0, tail-jumps 0x00686830)
// Leaf: ??1CTCFineDialogue@@UAE@XZ
// Retail: Fable.exe @ 0x007E2760, 22 bytes. Family pass 3 had modelled it as a CInputProcessManager destructor
// (g_vtbl_CInputProcessManager bound to 0x01270274); the vtable it stores is CTCFineDialogue's (reloc_bindings
// ??_7CTCFineDialogue@@6B@ -> 0x01270274, catalog name CTCFineDialogue::~CTCFineDialogue).


#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CTCFineDialogue : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCFineDialogue();
    virtual bool HasFrameUpdate() const;
    virtual void GlobalUpdate(bool);

public:
};

CTCFineDialogue::~CTCFineDialogue()
{
    RemoveFromGlobalTCs();
}
