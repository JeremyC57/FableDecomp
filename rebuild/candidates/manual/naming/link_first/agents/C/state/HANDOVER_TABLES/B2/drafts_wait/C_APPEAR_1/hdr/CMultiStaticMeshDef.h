#ifndef FABLE_ENGINE_CMULTISTATICMESHDEF_H
#define FABLE_ENGINE_CMULTISTATICMESHDEF_H
// CMultiStaticMeshDef : CSubDefClassBase. Class records of Ego_r.pdb and FableWin.pdb, which are the same; member from Ego_r.pdb, with the 12-byte
// vector of Fable.exe. Define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF and FABLE_RETAIL_DEF_CLASS_BASE first.
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CMultiStaticMeshEntryDef.h"
class CMultiStaticMeshDef : public CSubDefClassBase {
public:
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    static CDefClassBase* FABLE_FASTCALL Alloc();
    static CCharString FABLE_FASTCALL StatGetTypeName();
    virtual void Transfer(CPersistContext&);
    std::vector<CMultiStaticMeshEntryDef> Meshes;                            // +0x28
};
FABLE_STATIC_ASSERT(sizeof(CMultiStaticMeshDef) == 0x34);
#endif // FABLE_ENGINE_CMULTISTATICMESHDEF_H
