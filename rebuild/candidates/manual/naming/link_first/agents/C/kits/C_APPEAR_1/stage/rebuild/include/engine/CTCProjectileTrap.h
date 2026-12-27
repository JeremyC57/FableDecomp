#ifndef FABLE_ENGINE_CTCPROJECTILETRAP_H
#define FABLE_ENGINE_CTCPROJECTILETRAP_H
// CTCProjectileTrap : CTCTrapBase. Class table 0x0126B90C with 32 slots. Class records of Ego_r.pdb and FableWin.pdb, which are the same; members from
// Ego_r.pdb. Size 0x74: the base has three 12-byte vectors in Fable.exe. Both PDBs mark the destructor as the compiler's.
// Define FABLE_RETAIL_CTCTRAPBASE and FABLE_RETAIL_DEF_CLASS_BASE first.
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CTCTrapBase.h"
#include "engine/CIntelligentPointer.h"
class CTCProjectileTrap : public CTCTrapBase {
public:
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName();
    virtual CCharString GetClassTypeName() const;                            // 22 0x00789397
    CTCProjectileTrap(CThing&);                                              // 0x00787DDC
protected:
    virtual void UpdateTrap();                                               // 29 0x00787E12
    virtual void TriggerTrap();                                              // 30 0x00787CA5
    virtual void ResetTrap();                                                // 31 0x00787C34
private:
    long ShotTimer;                                                          // +0x60
    long IdleTimer;                                                          // +0x64
    long NumShotsThisRound;                                                  // +0x68
    CIntelligentPointer<CThing> PTarget;                                     // +0x6C
};
FABLE_STATIC_ASSERT(sizeof(CTCProjectileTrap) == 0x74);
#endif // FABLE_ENGINE_CTCPROJECTILETRAP_H
