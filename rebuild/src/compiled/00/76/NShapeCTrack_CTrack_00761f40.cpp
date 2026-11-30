// NShape::CTrack::CTrack(CTCShapeManager& owner, const vector<C3DVector>& points) -- shape base (owner, copied point list, empty selection), zero traverser and length, then sum the segment lengths into TrackLength
// Leaf: ??0CTrack@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
// Naming (NF536 / NF538, 2026-11-30; F534-2, NF532-4, NF536-1): Ego_r.pdb and FableWin.pdb name this constructor
//   ??0CTrack@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z, the spelling reloc_bindings
//   already binds here through the binder 0x007624E0 (`new NShape::CTrack(*this, points)`), which until now had no definer. The row moves onto
//   the shared engine/NShape_CClosedShapeBase.h: NShape::CShape is the header class (owner reference +0x04, STLport vector<C3DVector> Points
//   +0x08, SelectedPoints +0x14; virtual ~CShape 0x00764F70; its inline constructor under FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26), and
//   NShape::CTrack is modelled exactly as the landed 0x007650D0 models it (no engine header), plus this constructor. The vector copy
//   constructor is declared only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): retail calls 0x006F0810 out of line. Slot 0 of both emitted
//   vftables is now the deleting destructor (??_ECShape@NShape@@UAEPAXI@Z, ??_ECTrack@NShape@@UAEPAXI@Z) where the old row-local model had a
//   `virtual void v00()` placeholder (F534-2). Was self ??0CTrack@NShape@@QAE@PAVCTCShapeManager@@ABUCPointVector@@@Z over the local
//   CPointVector / CSelectionVector stand-ins.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00761F40, length 208 bytes (`ret 8`).
// Callees: vector<C3DVector>::vector(const vector&) @ 0x006F0810.
// Identity: vtables 0x0126A208 (NShape::CShape) then 0x0126A288 (NShape::CTrack) per rtti-vtables.tsv.
// Shape: the CShape constructor is inline (its vtable store first, the owner, the out-of-line point-list copy, the empty
// selection vector); the derived zero initialisers share the selection's zero register before the CTrack vtable store;
// the body walks the points with post-incremented iterator reads (`*it++`, so the step sits at the loop top) and the
// previous point copied into a local, and accumulates `TrackLength += |p - prev|`
// (`fsqrt` intrinsic; the squares are written x, y, z so VC7.1's right-first FPU order loads z first).
#include <math.h>
#pragma intrinsic(sqrt)
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26
#include "engine/NShape_CClosedShapeBase.h"

// Inline (NF538, NF536-1 / NF532-1): ~CShape is inline in retail (three copies 0x00761BD0 / 0x00764F70 / 0x00765050, no out-of-line ??1 in
// Ego_r.pdb; F532-9). The header declares it without a body, so the row carries the inline body as the landed 0x00764F70 does: the
// deleting destructor this TU emits beside CShape's vftable then inlines it (retail 0x00764FC0) instead of calling it.
inline NShape::CShape::~CShape()
{
}

namespace NShape {
class CTrack : public CShape {                                       // vtable 0x0126A288, 0x28 bytes
public:
    CTrack(CTCShapeManager& owner, const std::vector<C3DVector>& points);
    virtual ~CTrack() { }
    virtual EShape GetType() const;                                                     // 0x007650C0
    virtual void EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&, const CWorldMap&, const C3DVector&, const CRGBColour&);   // 0x00761620
    virtual bool IsPosInShape(const C3DVector&) const;                                  // 0x00761740
    long  TrackTraverser;                                                               // +0x20
    float TrackLength;                                                                  // +0x24
};
}

NShape::CTrack::CTrack(CTCShapeManager& owner, const std::vector<C3DVector>& points)
    : CShape(owner, points), TrackTraverser(0), TrackLength(0)
{
    if (Points.size() > 1) {
        const C3DVector* it = Points.begin();
        C3DVector previous = *it;
        ++it;
        while (it != Points.end()) {
            const C3DVector& point = *it++;
            float dx = point.X - previous.X;
            float dy = point.Y - previous.Y;
            float dz = point.Z - previous.Z;
            TrackLength += (float)sqrt(dx * dx + dy * dy + dz * dz);
            previous = point;
        }
    }
}
