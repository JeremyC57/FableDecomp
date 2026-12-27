#ifndef FABLE_ENGINE_CTCCREATUREITEMLEVITATIONHERO_H
#define FABLE_ENGINE_CTCCREATUREITEMLEVITATIONHERO_H
// RTTI .?AVCTCCreatureItemLevitationHero@@ : CTCCreatureItemLevitationBase, class table 0x0124167C. Members and access: Ego_r.pdb and FableWin.pdb. The copy constructor,
// the destructor and the assignment are the compiler's own (both PDBs), so none is declared.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#ifndef FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS
#define FABLE_RETAIL_CTCCREATUREITEMLEVITATIONBASE_MEMBERS
#endif
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureItemLevitationBase.h"
class CTCCreatureItemLevitationHero : public CTCCreatureItemLevitationBase {
public:
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                 // 0x004E09C7
#ifdef FABLE_RETAIL_CCHARSTRING
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCCreatureItemLevitationHero", -1); }   // 0x004D45A1
#endif
    virtual CCharString GetClassTypeName() const;                        // slot 22 0x004DE75A
    virtual ELevitationLeaves GetLeafType() const;                       // slot 28 0x004DE76A
protected:
    virtual long GetMaxNumItems() const;                                 // slot 30 0x004DE76D
public:
    CTCCreatureItemLevitationHero(CThing& thing);                        // 0x004DE742
protected:
    virtual void LeafUpdate();                                           // slot 31 0x007F8540
    virtual void DropItems();                                            // slot 29 0x004DE771
};
FABLE_STATIC_ASSERT(sizeof(CTCCreatureItemLevitationHero) == 0x18);
#endif
