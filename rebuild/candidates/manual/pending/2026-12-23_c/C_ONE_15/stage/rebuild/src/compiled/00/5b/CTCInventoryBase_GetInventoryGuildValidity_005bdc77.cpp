// NInventory::CTCInventoryBase::GetInventoryGuildValidity() -- finds the first building thing carrying thing-component 0x6A and, when one exists, remembers it in pBuildingThing and returns true
// Leaf: ?GetInventoryGuildValidity@CTCInventoryBase@NInventory@@UAE_NXZ
// Respell (agent DEF38, 2026-12-07, R37-1; T3 nf378): the self is the Ego_r.pdb + FableWin.pdb
//   ?GetInventoryGuildValidity@CTCInventoryBase@NInventory@@UAE_NXZ (slot 49 of NInventory::CTCInventoryBase's vtable 0x01253DBC, emitted
//   by the CTCInventoryAbilities ctor's table 0x01256AD4); was the row-local non-virtual CTCInventoryBase_Retail::GetInventoryGuildValidity.
//   Narrow port (R37-2: the row-local CTCBase / CThingSearchTools / CThingFilter_HasTC fail strict headers at HEAD and still do): the class
//   is NInventory::CTCInventoryBase and the method virtual; CTCBase declares its virtual destructor (Ego_r.pdb + FableWin.pdb
//   ??1CTCBase@@UAE@XZ), so the vfptr sits at +0x00 ahead of pBuildingThing (+0xB8 unchanged) and `this` stays the CTCBase address. The
//   GetPFirstLeafThing call keeps its landed binder spelling (0x005C0D9D: a separate respell).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BDC77, length 61 bytes. Frame-pointer size TU: optimize("s", on)
// (`and dword ptr [ebp-4],0` zero store).
// Callees: the thing-search-tools accessor @ 0x00686D80 (`mov ecx,[0x013B8A1C] ; jmp`, no arguments), and
// CThingSearchTools::GetPFirstLeafThing<CThingFilter_HasTC, CThingBuilding>(filter, CThing** out) @ 0x005C0D9D (its bool is ignored).
// Retail CTCInventoryBase (row-local model, narrow port): pBuildingThing at +0xB8 (PDB +0xCC minus five 4-byte-narrower vectors).
// Shape: the out pointer is zeroed first (named local), the HasTC filter is a temporary built in the call (its
// TC store lands after the pushes), and the bool result uses the `mov al,1 / xor al,al` two-exit form.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
class CThingFilter_HasTC;
class CThingBuilding;
class CThing;
class CThingFilter_HasTC { public:
    long m_tc;
    CThingFilter_HasTC(long tc) : m_tc(tc) {}
};
class CThingSearchTools { public:
       // 0x005C0D9D
 public: template <class T0, class T1> bool GetPFirstLeafThing(CThingFilter_HasTC const&, CThingBuilding**) const; public: };
class CTCBase { public:
    virtual ~CTCBase();                         // vfptr +0x00 (declaration only)
protected:                      // the PDB base the accessor belongs to (empty here: offset 0)
    CThingSearchTools& GetThingSearchTools();   // 0x00686D80 ?GetThingSearchTools@CTCBase@@IAEAAVCThingSearchTools@@XZ (Ego_r / FableWin)
};
namespace NInventory {
class CTCInventoryBase : public CTCBase { public:
    unsigned char _pad_0x04[0xB4];
    CThing*       pBuildingThing;               // +0xB8
    virtual bool GetInventoryGuildValidity();
};
}
bool NInventory::CTCInventoryBase::GetInventoryGuildValidity()
{
    CThing* building = 0;
    ((CThingSearchTools*)(&(GetThingSearchTools())))->GetPFirstLeafThing<CThingFilter_HasTC, CThingBuilding>(CThingFilter_HasTC(0x6A), (CThingBuilding**)(&building));
    if (building) {
        pBuildingThing = building;
        return true;
    }
    return false;
}