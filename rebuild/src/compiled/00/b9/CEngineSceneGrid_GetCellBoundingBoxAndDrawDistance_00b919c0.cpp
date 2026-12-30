// Leaf: ?GetCellBoundingBoxAndDrawDistance@CEngineSceneGrid@@QAE_NAAVC3DBoundingBox@@AAMKK@Z
// public: bool __thiscall CEngineSceneGrid::GetCellBoundingBoxAndDrawDistance(C3DBoundingBox &, float &, unsigned long, unsigned long)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B919C0, length 736 bytes (body 0x2dc + int3 padding), `ret 0x10`, recursive.
// Name: as in the PDB name sets; the class is the one of the shared header.
// Inline-budget: retail expands both C3DBoundingBox::ExpandToUnion calls. With the plain inline member VC7.1 calls it twice (own function 497 bytes, 0x1F1;
//   /Ob2, auto_inline(on) and inline_depth(255) change nothing); with the forced one of engine/C3DBoundingBox.h it has the retail 732 (0x2DC).
#define FABLE_RETAIL_C3DBOUNDINGBOX_EXPANDTOUNION_FORCED_ONE
#include "engine/C3DBoundingBox.h"
struct SDrawRange { float Near, Far; };
class CEngineInternalPrimitiveBase { public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30();
    virtual SDrawRange GetDrawRange() const;                  // +0x34
    virtual void v38(); virtual void v3c(); virtual void v40();
    virtual bool GetBoundingBox(C3DBoundingBox* box) const;          // +0x44
    unsigned char                 _pad04[0x38 - 4];
    CEngineInternalPrimitiveBase* Next;                       // +0x38
};
struct CSceneCell {
    long                          _unk00;                     // +0x00
    CEngineInternalPrimitiveBase* Primitives;                 // +0x04
    C3DBoundingBox                        Box;                        // +0x08
    float                         DrawDistance;               // +0x20
    unsigned char                 _pad24[0x44 - 0x24];
    unsigned char                 Flags;                      // +0x44
};
class CEngineSceneGrid { public:
    void*             _vptr;                                  // +0x00
    long              Level;                                  // +0x04
    CEngineSceneGrid* Parent;                                 // +0x08
    CEngineSceneGrid* Child;                                  // +0x0c
    long              Side;                                   // +0x10
    CSceneCell**      Cells;                                  // +0x14
    bool GetCellBoundingBoxAndDrawDistance(C3DBoundingBox&, float&, unsigned long, unsigned long);
};

bool CEngineSceneGrid::GetCellBoundingBoxAndDrawDistance(C3DBoundingBox& box, float& drawDistance, unsigned long x, unsigned long y)
{
    CSceneCell* cell = Cells[x + Side * y];
    if (!cell)
        return false;
    if (!(cell->Flags & 1)) {
        bool found = false;
        if (Child) {
            for (unsigned long j = 0; j < 2; ++j) {
                for (unsigned long i = 0; i < 2; ++i) {
                    C3DBoundingBox childBox;
                    float childDistance;
                    if (Child->GetCellBoundingBoxAndDrawDistance(childBox, childDistance, i + x * 2, j + y * 2)) {
                        if (found) {
                            cell->Box.ExpandToUnion(childBox);
                            if (cell->DrawDistance < childDistance) cell->DrawDistance = childDistance;
                        } else {
                            cell->Box = childBox;
                            cell->DrawDistance = childDistance;
                            found = true;
                        }
                    }
                }
            }
        }
        for (CEngineInternalPrimitiveBase* p = cell->Primitives; p; p = p->Next) {
            C3DBoundingBox primitiveBox;
            if (p->GetBoundingBox(&primitiveBox)) {
                if (found) {
                    cell->Box.ExpandToUnion(primitiveBox);
                    if (cell->DrawDistance < p->GetDrawRange().Far) cell->DrawDistance = p->GetDrawRange().Far;
                } else {
                    cell->Box = primitiveBox;
                    cell->DrawDistance = p->GetDrawRange().Far;
                    found = true;
                }
            }
        }
        if (found)
            cell->Flags |= 1;
        else
            return false;
    }
    box = cell->Box;
    drawDistance = cell->DrawDistance;
    return true;
}
