// CCreatureAction_SpiritAttack::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_SpiritAttack inlined (destroying PParticleEmitter, PTarget, then ~CCreatureActionBase), and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCCreatureAction_SpiritAttack@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00855100, 48 bytes, thiscall, `ret 4`; reached only through vtable slot 0.
// Identity: CCreatureAction_SpiritAttack -- proven; evidence: vtable 0x01275D74 slot 0 (RTTI .?AVCCreatureAction_SpiritAttack@@ : CCreatureActionBase); the two intelligent pointers are Ego_r.pdb PParticleEmitter (+0xB0) and PTarget (+0xA8) (PDB +188/+180 less the base's 12 container bytes), and 0x00693EF0 stores the CCreatureActionBase vtable.
// Label: the manifest's "`vector_deleting_destructor'" is propagated across byte-identical bodies.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (twice), CCreatureActionBase::~CCreatureActionBase 0x00693EF0, operator delete 0x00BFE9BC.
// Shape: no vtable store -- VC7.1 resets the vptr only in user-written destructors, and every destructor between this class
//   and CCreatureActionBase is implicit (CCreatureActionBase's own one stores its vtable); member destructors run in reverse declaration order.
//   The deleting destructor is emitted with the vtable, i.e. in a TU that constructs the class: MakeOne is that
//   construction, nothing more.
// Model: local -- engine/CCreatureAction_SpiritAttack.h exists but is data-only (vptr flattened into a word), which cannot carry the virtual destructor chain.
class CThing;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CBaseClassNonCopyable : public CBaseClass { // vtable 0x0129A7C4
protected:
    CBaseClassNonCopyable();                      // 0x0099A2F0 (FableWin.pdb ??0CBaseClassNonCopyable@@IAE@XZ)
    virtual ~CBaseClassNonCopyable();             // 0x0099A300 (FableWin.pdb ??1CBaseClassNonCopyable@@MAE@XZ)
};
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)
class CBaseObject : public CBaseClass { };
class CCreatureActionBase : public CBaseObject {  // retail 0xA8 bytes (Ego_r.pdb 180: two vectors and a map 4 bytes larger each)
public:
    CCreatureActionBase();
    virtual ~CCreatureActionBase();               // 0x00693EF0
    unsigned char _base[0xA4];                    // PCreature .. DependentThings
};
class CCreatureAction_SpiritAttack : public CCreatureActionBase {
public:
    CIntelligentPointer<CThing> PTarget;          // +0xa8
    CIntelligentPointer<CThing> PParticleEmitter; // +0xb0
};
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CCreatureAction_SpiritAttack;
}
}