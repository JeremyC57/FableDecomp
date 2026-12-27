#ifndef FABLE_ENGINE_CPLAYERINVENTORYDEF_H
#define FABLE_ENGINE_CPLAYERINVENTORYDEF_H
// CPlayerInventoryDef (new shared header, kit C_HEROCOMBAT_1): the six slots of the player's quick inventory. Order, access and signatures: the class records of Ego_r.pdb
// and FableWin.pdb. RTTI .?AVCPlayerInventoryDef@@ : CParentDefClassBase; vtable 0x01235274, 25 slots, of which this class overrides 0 (deleting destructor 0x00459B57),
// 18, 19 and 20. The constructor is written by hand in both PDBs; copy constructor, destructor (0x00459B73) and assignment (0x00462E2D) are the compiler's, so they are not
// declared. Members: Ego_r.pdb names and types; the STLport containers have 12 bytes in retail.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error engine/CPlayerInventoryDef.h is the retail def model: define FABLE_RETAIL_DEF_CLASS_BASE before including it
#else
#include "fable_compiler.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
class CPlayerInventoryDef : public CParentDefClassBase {
public:
    virtual void Copy(const CDefClassBase* other);                       // slot 19 0x00462E28
    virtual unsigned long GetSizeofClass();                              // slot 20 0x00459B53
    static CDefClassBase* FABLE_FASTCALL Alloc();                        // 0x00462F7D
    std::vector<long> Slot;                                              // +0x3C
    std::vector<long> MaxInSlot;                                         // +0x48
    std::vector<long> InitialAmount;                                     // +0x54
    std::vector<bool> IsUsable;                                          // +0x60
    long InitialSelectedSlot;                                            // +0x6C
    CPlayerInventoryDef();                                               // 0x00459AF3
    virtual void Transfer(CPersistContext& context);                     // slot 18 0x00467553
};
FABLE_STATIC_ASSERT(sizeof(CPlayerInventoryDef) == 0x70);
#endif // FABLE_RETAIL_DEF_CLASS_BASE
#endif // FABLE_ENGINE_CPLAYERINVENTORYDEF_H
