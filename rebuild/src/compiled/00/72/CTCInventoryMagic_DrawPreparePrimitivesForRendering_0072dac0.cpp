// CTCInventoryMagic::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- while open, hand the base the prepare info and the info screen's flag
// Leaf: ?DrawPreparePrimitivesForRendering@CTCInventoryMagic@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail 0x0072DAC0, 42 bytes, ret 4 (CTCInventoryMagic vtable 0x012668EC slot 11; the catalog name is
// trusted -- it is the class's own slot).
// Shape: only when InventoryOpen (CTCInventoryBase, retail +0x58: `mov al ; test al,al`) is set: the
// NHeroInformationScreens::CBase second base (+0x130) is asked IsInventoryScreen() through its vtable slot 3
// (`lea ecx,[esi+130h] ; call [eax+0Ch]`), then the CTCInventoryBase helper 0x005BC4D8 (thiscall,
// two arguments) gets (viewport, value) -- VC evaluates the right argument (the call) first.
// Retail offsets: CTCInventoryBase is 0x130 bytes in retail (Ego_r.pdb 0x148, 12-byte containers);
// InventoryOpen sits at +0x58 (PDB +0x60). The class, both bases and the callee come from the shared headers (CX1 port).
// P4A_R11B2: the self is the virtual override of CTCBase slot 11 at vftable 0x012668EC (Ego_r + FableWin
//   ?DrawPreparePrimitivesForRendering@CTCInventoryMagic@@UAEXABVCEnginePrimitivePrepareInfo@@@Z; anchor 0x006868C0
//   ?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z). The helper 0x005BC4D8 is the empty
//   NInventory::CTCInventoryBase::Draw (CX1: Ego_r.pdb 0x0061F360 + FableWin.pdb 0x02369195
//   ?Draw@CTCInventoryBase@NInventory@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z, in the address run after SetBuildingThing 0x005BC4CB), whose
//   parameter types are this override's.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_ISOPEN
#define FABLE_RETAIL_CTCINVENTORYBASE_DRAW
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22_DTOR
#include "engine/CTCInventoryMagic.h"

void CTCInventoryMagic::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (IsInventoryOpen())
        Draw(info, IsInventoryScreen());
}
