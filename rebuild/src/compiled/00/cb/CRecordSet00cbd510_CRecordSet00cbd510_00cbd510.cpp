// CScriptBase::~CScriptBase() -- destroy the named-record vector, the two vector maps and the list, then the CBase part
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBD510, length 148 bytes (padded to 160).
// Label correction: the catalog "CParticleEmitter::DeleteAllParticles" is propagated and wrong. The body is the destructor of a
// CBase-derived class with no RTTI row: its only direct caller is the scalar deleting destructor 0x00CBD4F0, and nine `jmp`
// thunks at 0x00CDD100.. forward to it. The class is named by address.
// Callees: ~CCharString @ 0x0099EAE0, _Destroy_range over 12-byte {CCharString, CCountedPointer<..>} pairs @ 0x00CBB200 and
// <pair<long, CCountedPointer<CRegionConnectionNode> > > @ 0x00CBB1B0 (`__fastcall(first, last, const allocator&)`), the list's clear() @ 0x00CBB090, free @ 0x00BFEA14, CBaseClassNonCopyable::~CBaseClassNonCopyable @ 0x0099A300.
// Layout: CBase vptr +0, STLport list (header pointer) +4, two 16-byte CVectorMaps +8 / +0x18, two words +0x28/+0x2c, a vector of
// 24-byte records (CCharString at +0x10) +0x30.
// Shape: no vtable store, so the class is `__declspec(novtable)` over CBase's out-of-line virtual destructor; an empty user dtor,
// members destroyed in reverse order: the record vector's inline _Destroy loop (bounds by value, end in ebx), the maps through the
// range helper with an empty allocator<T>() temporary (both homed at byte 3 of the `push ecx` frame word), the list cleared and its
// header freed.
// Fixed (rename1, 2026-10-24): the 0x00CBB200 element was declared as a 16-byte pair<long, CCompositeSurfaceInfo> (the
//   helper's propagated manifest name); 0x00CBB200 (landed std::_Destroy_range) steps 12 bytes and destroys a CCharString at
//   +0 and a counted pointer {object +4, count block +8}, so the map at +0x18 holds {CCharString, CCountedPointer} pairs.
//   Declaration only: the out-of-line helper takes the bounds, so the bytes are unchanged.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00cbd510 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CScriptBase@@UAE@XZ
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CScriptBase.h"

CScriptBase::~CScriptBase()
{
}
