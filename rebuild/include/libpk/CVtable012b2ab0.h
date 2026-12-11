#ifndef FABLE_LIBPK_CVTABLE012B2AB0_H
#define FABLE_LIBPK_CVTABLE012B2AB0_H
#include "rebuild_abi.h"
#include "engine/LHA_CCustomDrivers.h"
class CScriptHost;

// The private implementation name follows the existing native constructor.
// The implemented interface and its two override declarations are PDB-backed.
struct CVtable012b2ab0 : public LHA::CCustomDrivers {
    virtual LHA::CDriver* Add16BitDriver(void*, const LHA::C16BitDescriptor&, const LHA::CResourceOptions&);
    virtual int RemoveDriver(LHA::CDriver*);
    CVtable012b2ab0(void* source);
    ~CVtable012b2ab0();
    void* m_pSource;
    CScriptHost* m_pHelper;
};
FABLE_STATIC_ASSERT(sizeof(CVtable012b2ab0)==12);
#endif
