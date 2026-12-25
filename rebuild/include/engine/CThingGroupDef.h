#ifndef FABLE_ENGINE_CTHINGGROUPDEF_H
#define FABLE_ENGINE_CTHINGGROUPDEF_H
// CThingGroupDef (new shared header, row 0x00459537): Ego_r.pdb and FableWin.pdb: CParentDefClassBase and one member, `bool Dummy` (Ego_r +0x3D, here +0x39, the byte behind the packed base).
// 0x3A bytes in Fable.exe (Alloc 0x00462864). Class table 0x01234F8C, 25 slots; its own functions: slot 0 0x00459550, slot 18 Transfer 0x0045954D,
// slot 19 Copy 0x0046284B, slot 20 GetSizeofClass 0x00459549 (`return 58`); the rest is the base's. The destructor is implicit: slot 0 calls ~CParentDefClassBase
// 0x00430300 directly. Needs FABLE_RETAIL_DEF_CLASS_BASE before the first include.
#include "engine/CParentDefClassBase.h"
class CPersistContext;
class CThingGroupDef : public CParentDefClassBase {
public:
    // implicit constructor 0x00459537 ??0CThingGroupDef@@QAE@XZ (FableWin.pdb 0x0191D9D7, one PDB)
    static CDefClassBase* FABLE_FASTCALL Alloc();                        // 0x00462864 ?Alloc@CThingGroupDef@@SIPAVCDefClassBase@@XZ (both PDBs)
    virtual void Transfer(CPersistContext& context);                     // slot 18 0x0045954D
    virtual void Copy(const CDefClassBase* other);                       // slot 19 0x0046284B
    virtual unsigned long GetSizeofClass();                              // slot 20 0x00459549
    bool Dummy;                                                          // +0x39
};
FABLE_STATIC_ASSERT_AT(12, sizeof(CThingGroupDef) == 0x3a);
#endif // FABLE_ENGINE_CTHINGGROUPDEF_H
