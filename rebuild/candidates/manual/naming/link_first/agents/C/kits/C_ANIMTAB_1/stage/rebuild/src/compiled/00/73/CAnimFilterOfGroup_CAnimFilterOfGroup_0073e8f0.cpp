// Leaf: ??0CAnimFilterOfGroup@@QAE@ABVCCharString@@@Z
// CAnimFilterOfGroup::CAnimFilterOfGroup(const CCharString&) -- own vtable, Group default-built then assigned, GroupCRC = CRC of the group name
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073E8F0, length 80 bytes.
// Callees: CCharString::CCharString() @ 0x0099E4B0, CCharString::operator=(const CCharString&)
// @ 0x0099EFB0, Calc @ 0x004014A0 (`__fastcall(seed, data, length)`, the engine's CRC-32 kernel; run
// over the shared empty literal 0x0129AAF4 when the name has no data block). Vtable 0x01267568 =
// CAnimFilterOfGroup (rtti-vtables.tsv); the manifest's "CConsole::SendMessageToUser" label is
// propagated. Layout = Ego_r.pdb CAnimFilterOfGroup (12 bytes): Group +4, GroupCRC +8.
// Unlike the copy inlined into the CMode* constructors (landed 0x007409C0, one shared null test),
// this body tests the data block TWICE: the CRC call takes `GetLength()` and `GetPString()` as two
// separate inline accessors, evaluated right to left (length into ecx first, then the data pointer),
// each with its own `p ? ... : ...` guard.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "fable_string.h"
#include "engine/CAnimFilterOfGroup.h"

namespace {
#pragma inline_depth(0)
void* ReferenceConstructor(const CCharString& group) { return new CAnimFilterOfGroup(group); }   // Fidelity: scaffolding, not retail; a call of the constructor, so that the compiler writes it out of line
#pragma inline_depth()
}
