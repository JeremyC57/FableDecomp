// CQuadHolder::Set3DPosition(const CQuadHolder&) -- copies the 16-byte record unless it already equals the source; returns 1 when it changed, 0 when it was equal
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C345B0, 58 bytes (+6 int3 padding). Callee: the record equality test
// @ 0x00C20370 (landed as "CTCScriptedControl::IsActive": a __fastcall (record, other) that compares the byte at +0xC
// and then the rest through 0x00C20330; the caller tests only `al`, so it returns bool). Caller 0x00C20E62: a UI control assigns its record at +0x38 and ORs 6 into its
// dirty flags (+0xA8) when the result is non-zero.
// Label: the manifest "CStringParser::PeekNextItem" is propagated; the body is a change-detecting record assignment
// (named by address here).
// Shape: the equality helper is __fastcall (`this` in ecx, the source's address in edx); the long result is
// `xor eax,eax` / `mov eax,1`; the copy is member by member through eax/ecx/edx, i.e. a memberwise operator= (a POD
// assignment copies with `movsd`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c345b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Set3DPosition@CQuadHolder@@QAEHABUCSoundPosition@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk holder names use the event field and operation.
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"
int FABLE_FASTCALL operator==(const CSoundPosition&,const CSoundPosition&);
int CQuadHolder::Set3DPosition(const CSoundPosition& value) {
    if (static_cast<unsigned char>(Value == value)) return 0;
    Value = value;
    return 1;
}
