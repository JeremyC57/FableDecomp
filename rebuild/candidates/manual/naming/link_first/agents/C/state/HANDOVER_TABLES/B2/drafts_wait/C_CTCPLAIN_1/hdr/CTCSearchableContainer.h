#ifndef FABLE_ENGINE_CTCSEARCHABLECONTAINER_H
#define FABLE_ENGINE_CTCSEARCHABLECONTAINER_H
// CTCSearchableContainer : CTCContainerRewardHero, 0x20 bytes (0x004E7470 allocates them), class table 0x012431F4 of 28 slots (RTTI .?AVCTCSearchableContainer@@).
// Member: Ego_r.pdb, there at +0x20, because its vector has 16 bytes; Fable.exe has it at +0x1c (constructor 0x004E48A7). Functions and access: the class records of Ego_r.pdb and FableWin.pdb.
// The PDBs have two more virtual functions, GetPropertiesStruct and SetFromPropertiesStruct: functions of the editor, not in Fable.exe's table.
// Fable.exe fills slots 13 and 21 with the functions of the bases, 0x0074F080 and 0x004E48C3. Both PDBs mark the destructor as the compiler's.
#ifndef FABLE_RETAIL_VT_CTCCONTAINER
#define FABLE_RETAIL_VT_CTCCONTAINER
#endif
#ifndef FABLE_RETAIL_VT_CTCCONTAINERREWARDHERO
#define FABLE_RETAIL_VT_CTCCONTAINERREWARDHERO
#endif
#include "engine/ETCInterfaceType.h"
#include "engine/CTCContainerRewardHero.h"
class CPersistContext;
class CThing;
class CTCSearchableContainer : public CTCContainerRewardHero {
public:
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);                       // 0x004E746D
    static CCharString FABLE_FASTCALL StatGetClassTypeName();
    virtual CCharString GetClassTypeName() const;                        // 22 0x004E48C7
    CTCSearchableContainer(CThing&);                                     // 0x004E48A7
    void Search(CThing&);                                                // 0x00812340
    virtual bool IsComponentSerialisable() const;                        // 23 0x004E48D7
protected:
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x00812370
private:
    long NumberOfSearchesRemaining;                                      // +0x1c
};
FABLE_STATIC_ASSERT(sizeof(CTCSearchableContainer) == 0x20);
#endif
