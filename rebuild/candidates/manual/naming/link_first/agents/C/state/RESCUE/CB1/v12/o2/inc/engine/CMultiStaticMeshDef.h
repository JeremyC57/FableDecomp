#ifndef FABLE_ENGINE_CMULTISTATICMESHDEF_H
#define FABLE_ENGINE_CMULTISTATICMESHDEF_H
// RTTI .?AVCMultiStaticMeshDef@@ : CSubDefClassBase, class table 0x0124265C. Members and offsets: Ego_r.pdb, with the 12-byte vector of Fable.exe. The constructors, the destructor and the
// assignment are the compiler's own (Ego_r.pdb and FableWin.pdb), so none is declared. Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
class CMultiStaticMeshEntryDef;
class CPersistContext;
class CMultiStaticMeshDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();       // 0x004E31FA
    virtual void Transfer(CPersistContext&);            // slot 18 0x004EDE1B
    virtual void Copy(const CDefClassBase*);            // slot 19 0x004EB6C8
    virtual unsigned long GetSizeofClass();             // slot 20 0x004E1533
    std::vector<CMultiStaticMeshEntryDef> Meshes;       // +0x28
};
FABLE_STATIC_ASSERT(sizeof(CMultiStaticMeshDef) == 0x34);
#endif
