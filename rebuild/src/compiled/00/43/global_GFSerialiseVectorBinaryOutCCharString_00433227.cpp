// GFSerialiseVectorBinaryOut<CCharString>(CDataOutputStream& stream, std::vector<CCharString>& v) -- write a string vector to a binary save stream: count, then each string null-terminated
// Leaf: ??$GFSerialiseVectorBinaryOut@VCCharString@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe @ 0x00433227, 76 bytes, __fastcall (stream ecx, vector edx), plain `ret`; callers 0x00433214
// (CPersistContext::TransferVectorBinary<CCharString> 0x004331F9) and 0x0049B90A; Ego_r.pdb
// ??$GFSerialiseVectorBinaryOut@VCCharString@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z.
// Body: a CPersistTraits<CCharString> local (its CCharString value default-built 0x0099E4B0, destroyed 0x0099EAE0 at the
// end); stream.WriteLong(size()) (0x00993EB0); then per element the traits' TransferBinaryOut, i.e.
// stream.WriteNullTerminatedString(v[i]) (0x00995AE0), with a `long` index against the saved count.
// Layout: STLport vector (12 bytes), CCharString one pointer.
// Shape: size TU with frame pointers (`push ebp / mov ebp,esp`, `leave`, unaligned entry; the stream spilled to [ebp-4]).
// Model: the shared headers; shared template body FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT; the CCharString writer specialised here with the PDB const reference.
// Pick-any: ??A?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEAAVCCharString@@I@Z (home 0x00429A79) is emitted here but not referenced; the copy is the one the landed 0x00433273 emits (PK_DEBT).
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_EMPTY_DTOR
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"

template<> inline void CPersistTraits<CCharString>::TransferBinaryOut(CDataOutputStream& stream, const CCharString& value) { stream.WriteNullTerminatedString(value); }

template void FABLE_FASTCALL GFSerialiseVectorBinaryOut<CCharString>(CDataOutputStream&, std::vector<CCharString, std::allocator<CCharString> >&);
