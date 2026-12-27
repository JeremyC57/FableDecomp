#ifndef FABLE_ENGINE_CTCFAMILYMEMBER_H
#define FABLE_ENGINE_CTCFAMILYMEMBER_H
#if defined(FABLE_RETAIL_AI_RELATIONSHIPS_PASS29) || defined(FABLE_RETAIL_VT_CTCFAMILYMEMBER)
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
class CThing;
class CTCFamilyMember:public CTCBase {
public:
#ifdef FABLE_RETAIL_VT_CTCFAMILYMEMBER
    // Opt-in (rows 0x00778AE0 and 0x00778D20): the constructor and every virtual function of the class records of Ego_r.pdb and FableWin.pdb; class table 0x0126AADC. Declarations only.
    CTCFamilyMember(CThing&);                                            // 0x00778AE0
    virtual void Copy(const CTCBase&);                                   // 12 0x00778B10
    virtual ETCInterfaceType GetInterfaceType() const;                   // 21 0x00778BD0
    virtual CCharString GetClassTypeName() const;                        // 22 0x00778BE0
    // Both PDBs mark the destructor (0x00778D20) as the compiler's.
#endif
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_FAMILY_MEMBER;}
    void AddRelative(const CThing&);
private:
    std::vector<const CThing*> FamilyMembers;
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CTCFamilyMember)==24);
#endif
#endif
