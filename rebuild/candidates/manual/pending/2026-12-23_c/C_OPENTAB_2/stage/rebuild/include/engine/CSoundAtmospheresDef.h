#ifndef FABLE_ENGINE_CSOUNDATMOSPHERESDEF_H
#define FABLE_ENGINE_CSOUNDATMOSPHERESDEF_H
// RTTI .?AVCSoundAtmospheresDef@@ : CSubDefClassBase, class table 0x012427A4. Members and offsets: Ego_r.pdb, with the 12-byte vector of Fable.exe. The constructors, the destructor and the
// assignment are the compiler's own (Ego_r.pdb and FableWin.pdb), so none is declared. Needs FABLE_RETAIL_DEF_CLASS_BASE.
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class CSoundAtmospheresDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();       // 0x004E32E3
    virtual void Transfer(CPersistContext&);            // slot 18 0x004EC153
    virtual void Copy(const CDefClassBase*);            // slot 19 0x004E3FD0
    virtual unsigned long GetSizeofClass();             // slot 20 0x004E1765
    std::vector<CCharString> SoundAtmospheres;          // +0x28
};
FABLE_STATIC_ASSERT(sizeof(CSoundAtmospheresDef) == 0x34);
#endif
