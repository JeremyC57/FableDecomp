#ifndef FABLE_ENGINE_CTCGATHERPOINTBUILDING_H
#define FABLE_ENGINE_CTCGATHERPOINTBUILDING_H
// RTTI .?AVCTCGatherPointBuilding@@ : CTCGatherPointBase, class table 0x01242264. Members and access: Ego_r.pdb and FableWin.pdb. The copy constructor, the destructor and the assignment are
// the compiler's own (both PDBs), so none is declared.
#include "fable_string.h"
#ifndef FABLE_RETAIL_CTCGATHERPOINTBASE_VSLOTS3
#define FABLE_RETAIL_CTCGATHERPOINTBASE_VSLOTS3   // OnSerialise is public in both PDBs
#endif
#include "engine/CTCGatherPointBase.h"
class CThingBuilding;
class CTCGatherPointBuilding : public CTCGatherPointBase {
public:
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                        // 0x004E28F1
#ifdef FABLE_RETAIL_CCHARSTRING
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCGatherPointBuilding", -1); }   // 0x004D4901
#endif
    virtual CCharString GetClassTypeName() const;                               // slot 22 0x004E0B13
    CTCGatherPointBuilding(CThing& thing);                                      // 0x004E0AFB
protected:
    virtual void Init();                                                        // slot 29 0x007FFD50
    virtual bool IsPointInside(const C3DVector& point) const;                   // slot 28 0x007FFD40
private:
    const CThingBuilding* POwner;                                               // +0x1c
};
FABLE_STATIC_ASSERT(sizeof(CTCGatherPointBuilding) == 0x20);
#endif
