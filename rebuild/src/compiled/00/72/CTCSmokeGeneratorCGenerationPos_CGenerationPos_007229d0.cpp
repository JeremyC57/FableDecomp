// CTCSmokeGenerator::CGenerationPos::CGenerationPos(const CGenerationPos& other) -- copy constructor of a smoke generator's emission position: the 3D Pos (three dwords), then the intelligent PEmitter thing pointer
// Leaf: ??0CGenerationPos@CTCSmokeGenerator@@QAE@ABV01@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007229D0, 65 bytes, __fastcall `ret 4`, returns `this`.
// Identity (label correction): the catalog's "pair<long,CIntelligentPointer<CThing> >" is propagated across byte-identical
//   bodies (a pair<long, ...> would hold the pointer at +4). The body copies three dwords and then a
//   CIntelligentPointer<CThing> (vtable 0x01238C6C) at +0xC: Ego_r.pdb CTCSmokeGenerator::CGenerationPos (20 bytes) = C3DVector Pos +0,
//   CIntelligentPointer<CThing> PEmitter +0xC; the PDB name sets have CTCSmokeGenerator::CGenerationPos::CGenerationPos(const CGenerationPos&).
// Evidence: it sits in CTCSmokeGenerator's TU (0x007224C0..0x00723240), next to the landed CGenerationPos __copy 0x00722C90.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90.
// Shape: the memberwise copy: C3DVector's memberwise copy constructor (three dword moves), then the pointer's copy
//   constructor inline (base constructor on `lea ebx,[esi+0xc]`, its vtable store, SetPItem(other.GetPItem())).
class CBaseObject;
class CThing;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"

#include "engine/C3DVector.h"

class CTCSmokeGenerator {
public:
    class CGenerationPos {
    public:
        C3DVector                     Pos;        // +0x00
        CIntelligentPointer<CThing>   PEmitter;   // +0x0C
    };
};

namespace {
// Scaffolding, not retail: makes this object emit the compiler-written copy constructor as the pick-any copy its callers have
// (both PDBs flag it compiler-generated in the type record of the class). Internal to this file; never called.
inline void DefineConstructor(const CTCSmokeGenerator::CGenerationPos& a0) { CTCSmokeGenerator::CGenerationPos a1(a0); }   // Fidelity: scaffolding, not retail; unused: first use: normal inlining
#pragma inline_depth(0)
void* ReferenceConstructor(const CTCSmokeGenerator::CGenerationPos& a0) { return new CTCSmokeGenerator::CGenerationPos(a0); }   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes its copy
#pragma inline_depth()
}
