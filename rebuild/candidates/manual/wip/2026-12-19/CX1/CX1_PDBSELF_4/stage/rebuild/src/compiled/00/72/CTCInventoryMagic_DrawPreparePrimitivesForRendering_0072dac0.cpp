// CTCInventoryMagic::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- while open, hand the base the prepare info and the info screen's flag
// Leaf: ?DrawPreparePrimitivesForRendering@CTCInventoryMagic@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail 0x0072DAC0, 42 bytes, ret 4 (CTCInventoryMagic vtable 0x012668EC slot 11; the catalog name is
// trusted -- it is the class's own slot).
// Shape: only when InventoryOpen (CTCInventoryBase, retail +0x58: `mov al ; test al,al`) is set: the
// NHeroInformationScreens::CBase second base (+0x130) is asked for a value through its vtable slot 3
// (`lea ecx,[esi+130h] ; call [eax+0Ch]`), then the CTCInventoryBase helper 0x005BC4D8 (thiscall,
// two arguments) gets (viewport, value) -- VC evaluates the right argument (the call) first.
// Retail offsets: CTCInventoryBase is 0x130 bytes in retail (Ego_r.pdb 0x148, 12-byte containers);
// InventoryOpen sits at +0x58 (PDB +0x60). Local model as the landed CTCInventoryStats constructor.
// P4A_R11B2: the self is the virtual override of CTCBase slot 11 at vftable 0x012668EC (Ego_r + FableWin
//   ?DrawPreparePrimitivesForRendering@CTCInventoryMagic@@UAEXABVCEnginePrimitivePrepareInfo@@@Z; anchor 0x006868C0
//   ?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z). The helper 0x005BC4D8 is the empty
//   NInventory::CTCInventoryBase::Draw (CX1: Ego_r.pdb 0x0061F360 + FableWin.pdb 0x02369195
//   ?Draw@CTCInventoryBase@NInventory@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z, in the address run after SetBuildingThing 0x005BC4CB), whose
//   parameter types are this override's.

class CThing;
class CEnginePrimitivePrepareInfo;

struct CTCInventoryBase {
    virtual void v00();
    unsigned char _base_04[0x54];
    bool InventoryOpen;                            // +0x58
    unsigned char _base_59[0xD7];                  // .. +0x130
};
// Bodiless declaration in the class's own namespace (the row-local layout model above stays where it was).
namespace NInventory { struct CTCInventoryBase { void Draw(const CEnginePrimitivePrepareInfo& info, bool is_information_screen); }; }   // 0x005BC4D8

namespace NHeroInformationScreens {
class CBase { public:                                     // vtable 0x0123A3E0
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual bool GetValue();                       // slot 3 (+0x0C)
};
}

class CTCInventoryMagic : public CTCInventoryBase, public NHeroInformationScreens::CBase { public:
    void* InventoryMagicPrimitiveHandles[3];       // +0x134
    virtual void v00();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);
};

void CTCInventoryMagic::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (InventoryOpen)
        reinterpret_cast<NInventory::CTCInventoryBase*>(static_cast<CTCInventoryBase*>(this))->Draw(info, GetValue());
}