#ifndef FABLE_ENGINE_CATTACKPATTERNDEF_H
#define FABLE_ENGINE_CATTACKPATTERNDEF_H
#ifdef FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
// The PDB field list contains one data member. The donor offset 0x40 becomes 0x3c with the retail base.
class CAttackPatternDef : public CParentDefClassBase {
public:
#ifdef FABLE_RETAIL_CATTACKPATTERNDEF_CTOR
    CAttackPatternDef();                                   // 0x004584C7
#endif
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    virtual void Transfer(CPersistContext&);
    static CDefClassBase* FABLE_FASTCALL Alloc();
    std::vector<long> AttackPattern;
};
FABLE_STATIC_ASSERT(sizeof(CAttackPatternDef)==0x48);
#endif
#endif
