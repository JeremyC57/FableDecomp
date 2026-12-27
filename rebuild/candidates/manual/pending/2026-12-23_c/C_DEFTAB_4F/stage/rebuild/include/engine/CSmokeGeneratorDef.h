#ifndef FABLE_ENGINE_CSMOKEGENERATORDEF_H
#define FABLE_ENGINE_CSMOKEGENERATORDEF_H
// CSmokeGeneratorDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x0123E924, 25 slots). Members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv, the same offsets);
// functions from the class records of Ego_r.pdb and FableWin.pdb, which mark the default constructor compiler-generated (not declared here).
// Needs FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CSmokeGeneratorDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x004DA82B
    virtual void Transfer(CPersistContext&);                  // slot 18 0x004DD9DD
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004DFFF6
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004D7A5C
    float GenerationDistance;                                 // +0x28
    long ParticleEmitter;                                     // +0x2C
};
FABLE_STATIC_ASSERT(sizeof(CSmokeGeneratorDef) == 0x30);
FABLE_STATIC_ASSERT(offsetof(CSmokeGeneratorDef, ParticleEmitter) == 0x2c);
#endif
