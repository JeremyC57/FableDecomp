// NCameraModes::CScriptModuleBase::CScriptModuleBase() -- constructor: two empty intelligent pointers (PCamPoint, PThingOrigin), zero origin, the default axis set (Up = Z, Forward = X), no owner/manager, flags clear, no cut-out or FOV override (-1)
// Leaf: ??0CScriptModuleBase@NCameraModes@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005ED070, length 112 bytes (107 + int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10 (twice).
// Vtables: 0x01255F74 (NCameraModes::CScriptModuleBase), 0x01238C6C (CIntelligentPointer<CThing>),
// 0x01237F1C (CIntelligentPointer<const CThing>).
// Shape: initialiser list in declaration order; each intelligent pointer is its out-of-line base ctor
// plus the inline derived vtable store; the C3DVector members use an inline (x,y,z) constructor and
// share one zero register and the 1.0f constant in ecx.
// Layout: PDB NCameraModes::CScriptModuleBase (0x4c bytes): PCamPoint +4, PThingOrigin +0xc,
// CoordOrigin +0x14, CoordAxis +0x20 (Up, Forward), POwner +0x38, PCameraManager +0x3c,
// SelfTerminate +0x40, ShortenOnCollision +0x41, CutOutOverride +0x44, FOVOverride +0x48.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#include "engine/NCameraModes_CScriptModuleBase.h"

NCameraModes::CScriptModuleBase::CScriptModuleBase()
    : CoordOrigin(0.0f, 0.0f, 0.0f), CoordAxis(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(1.0f, 0.0f, 0.0f)),
      POwner(0), PCameraManager(0), SelfTerminate(false), ShortenOnCollision(false), CutOutOverride(-1), FOVOverride(-1.0f)
{
}

namespace {
// Scaffolding, not retail: with this explicit call the compiler emits ~CScriptModuleBase and expands it in the deleting destructor, as Fable.exe has both.
// Internal to this file; never called.
void ReferenceDestructor(NCameraModes::CScriptModuleBase& a) { a.NCameraModes::CScriptModuleBase::~CScriptModuleBase(); }   // Fidelity: scaffolding, not retail; unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
