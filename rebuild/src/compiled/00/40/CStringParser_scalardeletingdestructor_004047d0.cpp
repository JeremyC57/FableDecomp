// CStringParser::`vector deleting destructor'(unsigned int flags) -- destroy a background landscape patch and free it when bit 0 is set
// Retail: Fable.exe (TLC, VC7.1) @ 0x004047D0, 56 bytes. Callees: member destructors at +0x14, +0x10, +0x0C, the class destructor, operator delete.
// Name (2026-10-31, hand621 NAME_FIXES): the +0x14 destructor 0x004046B0 is the STLport comment list's
//   ??1?$list@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ (CStringParser::Comments;
//   the landed 0x004046B0 body), called as a member destructor on this+0x14 (was a free __fastcall Inner14_dtor). Bytes unchanged.
//
// Vtable slot 0 of the patch class. A background patch is one tile of the distant landscape (the
// low-detail terrain you see beyond the playable area); it owns a few sub-objects plus its texture and
// buffers. `delete patch` arrives here with flags = 1, destroying the three owned sub-objects in reverse
// order, running the class destructor for the rest (the texture and index/vertex buffers), and then
// freeing the storage; array destruction arrives with flags = 0 and skips the free. Returns `this` so
// the array form can step on. The three sub-object offsets sit inside what the PDB calls EdgeStrips, so
// the attached class name appears to be a propagated label for a shared destructor shape.
//
// Matching: `flags` is the stack argument after the unused edx register; `flags & 1` is a `test ...,1`;
// `operator delete` is the plain global one.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF245 (2026-11-22, the 0x004046B0 family; nf243 ruling 2 (a)): the row-local std::allocator / std::list stand-ins replaced by the
//   shared STLport list (declaration-only _List_base ctor / dtor): the comment list's destructor call
//   binds ??1?$_List_base@VCStringParserCommentBoundaries@@..@std@@QAE@XZ (0x004046B0; list's own ~list is the 5-byte jmp 0x00404710).
//   Owned sub-objects in reverse order, then the rest of the patch.
//   Bit 0: the caller used `delete`, so give the storage back too.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/004047d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??_GCStringParser@@UAEPAXI@Z
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_CSTRINGPARSER_INLINE_DEFAULTCTOR
#include <new>
#include "engine/CStringParser.h"
namespace {
template<class T> void construct(void* storage) { new(storage) T(); }
template void construct<CStringParser>(void*);
template<class T> void destroy(T* p){p->T::~T();}template void destroy<CStringParser>(CStringParser*);
}
