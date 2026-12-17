// CThingBuilding::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info) -- prepare the physical thing's primitives, then let the graphic appearance prepare too
// Leaf: ?DrawPreparePrimitivesForRendering@CThingBuilding@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082D080, 41 bytes (+ int3 padding).
// Callees: CThingPhysical::DrawPreparePrimitivesForRendering @ 0x006A64D0 (the base implementation, called
//          non-virtually), CTCGraphicAppearance::PrepareForDraw @ 0x004BE4E0 (manifest "CTCGraphicAppearance_PrepareForDraw").
// Identity: CThingBuilding vtable 0x0124509C slot 36 (rtti-vtables.tsv); the slot is named
//   DrawPreparePrimitivesForRendering in two other CThing vtables. The graphic appearance component pointer sits at
//   retail +0x64 of the thing.
// Shape: `if (base()) { m_pGraphic->Draw(info); return true; } return false;` -- the argument is kept in edi.
// P4A_R11B2: the self is the virtual override at vftable 0x0124509C slot 36 (Ego_r + FableWin
//   ?DrawPreparePrimitivesForRendering@CThingBuilding@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z; anchor the base body 0x006A64D0
//   ?DrawPreparePrimitivesForRendering@CThingPhysical@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z): the info is a const reference (was a pointer).
//   The appearance call binds 0x004BE4E0's PDB self ?Draw@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCEnginePrimitivePrepareInfo@@@Z; the
//   stand-in ?PrepareForDraw@CTCGraphicAppearance@@QAEXPAVCEnginePrimitivePrepareInfo@@@Z leaves reloc_bindings.
class CEnginePrimitivePrepareInfo;

namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    void Draw(const CEnginePrimitivePrepareInfo& info);         // 0x004BE4E0 (Ego_r / FableWin PDB self)
};
}

class CThingPhysical { public:
    // NF374 (NF299 Q3): the PDB member is virtual (Ego_r + FableWin ?DrawPreparePrimitivesForRendering@CThingPhysical@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z);
    // the call below is qualified (direct), the TU emits no CThingPhysical vftable, and the leading pad shrinks by the vptr so +0x64 holds.
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);   // 0x006A64D0
    unsigned char _pad04[0x64 - 0x04];
    NGraphicAppearance::CTCGraphicAppearance* m_pGraphicAppearance;   // +0x64
};

class CThingBuilding : public CThingPhysical { public:
    virtual bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);
};

bool CThingBuilding::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (CThingPhysical::DrawPreparePrimitivesForRendering(info)) {
        m_pGraphicAppearance->Draw(info);
        return true;
    }
    return false;
}