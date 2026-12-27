#ifndef FABLE_ENGINE_CTCGATHERPOINTRADIALAREA_H
#define FABLE_ENGINE_CTCGATHERPOINTRADIALAREA_H
// RTTI .?AVCTCGatherPointRadialArea@@ : CTCGatherPointBase, class table 0x012422E4. Members and access: Ego_r.pdb and FableWin.pdb. The copy constructor, the destructor and the assignment are
// the compiler's own (both PDBs), so none is declared. Fable.exe has no table slots for the two editor functions SetLeafDataInWindow and GetLeafDataFromWindow.
#include "fable_string.h"
#ifndef FABLE_RETAIL_CTCGATHERPOINTBASE_VSLOTS3
#define FABLE_RETAIL_CTCGATHERPOINTBASE_VSLOTS3   // OnSerialise is public in both PDBs
#endif
#include "engine/CTCGatherPointBase.h"
class CTCGatherPointRadialArea : public CTCGatherPointBase {
public:
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                        // 0x004E292A
#ifdef FABLE_RETAIL_CCHARSTRING
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCGatherPointRadialArea", -1); }   // 0x004D4914
#endif
    virtual CCharString GetClassTypeName() const;                               // slot 22 0x004E0B3B
    CTCGatherPointRadialArea(CThing& thing);                                    // 0x004E0B23
protected:
    virtual void OnSerialiseLeaf(CPersistContext& context);                     // slot 30 0x007FFE80
    virtual bool IsPointInside(const C3DVector& point) const;                   // slot 28 0x007FFD60
private:
    float GatherRadius;                                                         // +0x1c
};
FABLE_STATIC_ASSERT(sizeof(CTCGatherPointRadialArea) == 0x20);
#endif
