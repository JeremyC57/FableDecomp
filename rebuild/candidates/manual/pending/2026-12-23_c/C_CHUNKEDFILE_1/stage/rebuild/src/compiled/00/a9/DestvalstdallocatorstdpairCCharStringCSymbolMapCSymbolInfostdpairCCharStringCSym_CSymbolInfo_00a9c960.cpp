// Retail 0x00a9c960:
// Leaf: ?_Dest_val_CSymbolInfo___@@YIXPAUPairVal@@@Z
// Plan phase 3 (2026-11-04): the Leaf was `CSymbolInfo>_>`, the tail of this row's old display name std::_Dest_val<..CSymbolMap::CSymbolInfo>_> (renamed 2026-10-24); it named no symbol, so recheck graded the largest function (a 30/48-byte ??_G) and reported DIFFER. It now names the 27-byte stand-in helper the bytes were landed on.
//   _Dest_val<allocator<pair<CCharString,CSymbolMap::CSymbolInfo>>,
//             pair<CCharString,CSymbolMap::CSymbolInfo> >
// This is the std allocator destroy-in-place helper; the pair destructor is
// inlined into it.  The pair value has two trailing CCharString members at
// +0x30 / +0x34 and a leading "first" subobject at offset 0.
//   0x99eae0 = CCharString::~CCharString
//   0xaa8490 = FirstPart::~FirstPart   (tail call, ecx = the pair)
//
// Retail body:
//   push esi ; mov esi,ecx
//   lea ecx,[esi+0x34] ; call 0x99eae0     // ~s1
//   lea ecx,[esi+0x30] ; call 0x99eae0     // ~s0
//   mov ecx,esi ; pop esi ; jmp 0xaa8490   // ~first (tail)

// The leading 0x2C bytes are a CChunkedFileSuperChunk; its destructor is tail-called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#include "engine/CChunkedFileSuperChunk.h"

// The value: the super chunk @0, then two CCharString members @0x30 / @0x34.
struct PairVal : CChunkedFileSuperChunk {
    unsigned long _data2c;
    CCharString s0;   // +0x30
    CCharString s1;   // +0x34
};

// _Dest_val: destroy the pair in place (self in ecx). Member/base destruction
// in reverse declaration order: s1 (@0x34), s0 (@0x30), then first (@0)
// tail-destroyed.  __fastcall so the object pointer arrives in ecx like retail.
void __fastcall _Dest_val_CSymbolInfo___(PairVal* self)
{
    self->PairVal::~PairVal();
}