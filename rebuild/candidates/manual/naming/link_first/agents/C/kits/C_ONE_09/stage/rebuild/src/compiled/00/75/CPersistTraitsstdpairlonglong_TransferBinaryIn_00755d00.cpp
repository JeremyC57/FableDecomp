// CPersistTraits<std::pair<long,long> >::TransferBinaryIn(CMemoryDataInputStream* stream, std::pair<long,long>* value) -- binary read of one (long, long) pair: first then second through the inlined 4-byte stream read
// Leaf: ?TransferBinaryIn@?$CPersistTraits@U?$pair@JJ@std@@@@QAEXAAVCMemoryDataInputStream@@AAU?$pair@JJ@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00755D00, 225 bytes, `ret 8`.
// Called only from GFSerialiseMapBinaryIn<std::pair<long,long>, CCharString> (landed 0x007565E0, call at 0x007566BA) for
// the mapped values of a map<CCharString, pair<long,long> >, so the manifest's `CPersistTraits<CCrimeWaitingForBribe>`
// is propagated from the byte twin 0x007B42D0.
// Callee: 0x00993CA0 CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) when the chunk runs out.
// Shape: the landed one-value reader 0x007AD7F0 twice: CMemoryDataInputStream::Read inlined with the position guard in
// an inline bool predicate (64-bit [0, 0x7FFFFFFF] test on position + 4; its exits in the second read jump straight to
// duplicated `store ; pop ; ret 8` tails), `m_position += size` (the `lea ecx,[eax+4]` form). Both members go through
// an inline CPersistTraits<long>::TransferBinaryIn(stream, &member) whose scalar local (a dword move from the chunk)
// shares the dead stream-argument slot; two block locals in the body cost a `push ecx` frame word. `value` is loaded
// into edi once, after the first read. No frame pointer.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_LONG_BINARYIN_ONE
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"

// As in the row of 0x007565E0.

// Fidelity: scaffolding, not retail: makes the compiler write the pick-any reader of this specialisation; internal to this TU, never called.
namespace {
void EmitPairReader(CPersistTraits<std::pair<long, long> >& traits, CMemoryDataInputStream& is, std::pair<long, long>& value) { traits.TransferBinaryIn(is, value); }
}
