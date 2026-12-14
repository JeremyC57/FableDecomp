// CBaseClass::~CBaseClass() -- the root of every polymorphic engine class: re-install the CBaseClass vtable (0x01231710)
// Leaf: ??1CBaseClass@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099A2E0: `mov dword ptr [ecx],0x01231710 ; ret`.
// Identity: the vtable stored is 0x01231710 (RTTI .?AVCBaseClass@@); Ego_r.pdb (0x00B01F30) and FableWin.pdb name the
//   public virtual ??1CBaseClass@@UAE@XZ right after ??0CBaseClass@@QAE@XZ (0x0099A2D0 here). Derived destructors
//   (CBaseObject 0x0099A430, CBaseClassNonCopyable 0x0099A300) inline the same store. The row was the address-named
//   free helper FableRestoreCBaseVTable_0099A2E0(CBase*).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CBaseClass::~CBaseClass strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x0099A410, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now includes that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
//   Was: an out-of-line `CBaseClass::~CBaseClass() {}` (strong). The body is now the header's inline one
//   (FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32, engine/CBaseClass.h).
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CINITBASECLASS_UNINITIALISE
#define FABLE_RETAIL_CBASECLASS_INLINE_DESTRUCTOR_PASS32
#define FABLE_RETAIL_CINITBASECLASS_INLINE_UNINITIALISE_PASS32
#include "engine/CInitBaseClass.h"
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CBaseClass::~CBaseClass out of line as a pick-any COMDAT (retail 0x0099A2E0 is
// that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitCBaseClassDestructor(CBaseClass* object)
{
    object->CBaseClass::~CBaseClass();
}
#pragma inline_depth()
}
