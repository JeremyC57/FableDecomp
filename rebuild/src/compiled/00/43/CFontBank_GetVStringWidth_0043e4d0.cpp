// CFontBank::GetVStringWidth(const CWideString& text) -- width of a string in virtual-screen units
// Leaf: ?GetVStringWidth@CFontBank@@QBEMABVCWideString@@@Z
// Retail: Fable.exe @ 0x0043E4D0, 69 bytes, `ret 4`; Ego_r.pdb ?GetVStringWidth@CFontBank@@QBEMABVCWideString@@@Z.
// Body: GetVStringExtents (out of line at 0x00437210) inlined: the virtual GetStringExtents (slot 1, after ??_E) on the
// raw wide characters (CWideString::GetAsCharArray() 0x0099AF10) with no wrap, then GFAXToVX (0x009E1DA0) on the
// width and GFAYToVY (0x009E1DD0) on the height; only the width is returned, the height result is popped.
// Layout: CFontBank (Ego_r.pdb, 0x10) declared with its virtuals so the slot call compiles; the generated header models
// the vptr as a data member. C2DExtentsF {float Width, Height} has constructors (returned through memory).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?GetVStringWidth@CFontBank@@QBEMABVCWideString@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00437D10, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (35 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?GetVStringWidth@CFontBank@@QBEMABVCWideString@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00437D10, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (22 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?GetVStringWidth@CFontBank@@QBEMABVCWideString@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00437D10, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (26 lines).
#ifndef FABLE_TEST_FORMAT_MODEL
#define FABLE_RETAIL_PLAYERGUI_FORMAT_STRING_PASS32
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C2DRECT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_VSTRINGWIDTH_INLINE
#define FABLE_RETAIL_CWSTRINGPARSER_READUNTIL
#define FABLE_RETAIL_CWSTRINGPARSER_INLINE_CTOR
#define FABLE_RETAIL_CWSTRINGPARSER_INIT
#include "engine/CPlayerGui.h"
#include "engine/C2DBoxF.h"
#include "engine/CFontBank.h"
#include "engine/CWParsedItem.h"
#include "engine/CWStringParser.h"
#endif

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x0043E4D0 is that out-of-line copy). Internal to this TU; never called.
typedef float (CFontBank::*OwnerFn)(const CWideString&) const;
OwnerFn ReferenceOwner() { return &CFontBank::GetVStringWidth; }
}
