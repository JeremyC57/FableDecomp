// CPersistTraits<float>::TransferIn(CPersistContext&, CStringParser&, float&) -- text persist read of a float: a symbol name is resolved through the context's symbol map, anything else is parsed as a float
// Leaf: ?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040F7E0, 135 bytes (+9 int3 padding), thiscall `ret 0Ch` (the empty traits `this` is never read).
// Identity: Ego_r.pdb / FableWin.pdb ?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z (both sets;
//   engine/CPersistTraits.h declares it; 0x0040F7B0 binds it). HP18 (2026-11-29, RHP17-2): respelled from the stand-in
//   ?TransferIn@?$CPersistTraits@M@@QBEXAAVCPersistContext@@AAVCStringParser@@PAM@Z (const, float*) to that name.
// Callees: CStringParser::PeekNextItemType @ 0x009BA900, CStringParser::ReadAsString @ 0x009BA6F0 (hidden CCharString
//   result), CSymbolMap::FindSymbol @ 0x009E5170, operator+(const char*, const CCharString&) @ 0x0099F690
//   (`__fastcall`, hidden result in ecx), CPersistContext::PersistError(const CStringParser&, const CCharString&) @ 0x009BAA90,
//   ~CCharString @ 0x0099EAE0, CStringParser::ReadAsFloat @ 0x009BA650; message literal @ 0x0122DFE8.
// Shape: the body is the shared engine/CPersistTraits.h FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY (template<> inline,
//   noinline): every landed includer emits it as a pick-any COMDAT (0x009E81E0 / 0x009E84D0 / 0x00678760, each pk EQ here), so
//   this row emits the same pick-any copy through the address-taking helper below (nf86 / nf88 form) instead of a strong
//   definition. When the next item is a string (item type 2) the name is read into the dead parser-argument slot, looked up in
//   CPersistContext::PSymbolMap (+4, PeekPSymbolMap); a miss reports `"<msg>" + name` through CPersistContext::PersistError. The
//   symbol's long value is converted to float (`fild`) before the name's destructor. Otherwise ReadAsFloat's x87 result is stored
//   straight to the output.
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared CPersistTraits<float>::TransferIn so this object emits it out of
// line as a pick-any COMDAT (retail 0x0040F7E0 is that out-of-line copy). Internal to this TU; never called.
void (CPersistTraits<float>::* ReferenceTransferInFloat())(CPersistContext&, CStringParser&, float&)
{
    return &CPersistTraits<float>::TransferIn;
}
}
