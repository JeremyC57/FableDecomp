// CPersistContext_TransferableVector::Size() -- (<CHeroSoulsCreatureDef>) the number of elements in the wrapped vector
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F27680, 26 bytes, thiscall, plain `ret`.
// Identity (proven): slot 0 of the RTTI-less vtable 0x012FB570, which the landed Transfer 0x00F274D0 stores into its transferable vector for the member vector at +0x2C that 0x00F27490 transfers as "Creatures" (0x012FB3FC) right after "NumWaveCreatures" +0x28 (0x012FB408): Ego_r.pdb CHeroSoulsWaveDef::NumWaveCreatures +0x28 / Creatures +0x2C is vector<CHeroSoulsCreatureDef> (0x34 bytes, the 52-byte stride here; its two CCharStrings sit at +0x28/+0x2C as the landed element dtor shows); CArenaWaveDef::Creatures is the 56-byte CArenaCreatureDef (M012 0x00F26400).
// Shape (family M166, representative 0x00614210; the M012 model): `return (long)TransferableVector->size();` -- STLport size() is the
//   pointer difference `_M_finish - _M_start` (signed divide by 52 through the reciprocal multiply), returned as long.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00f27680 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Grade the Size slot emitted by 00F274D0. Link the transfer unit once.
// Leaf: ?Size@?$CPersistContext_TransferableVectorOfSubComponents@VCHeroSoulsCreatureDef@@@@EAEJXZ
// Flags: /O2 /Oy /W3
// The Creatures field in CHeroSoulsWaveDef is a vector of 52-byte CHeroSoulsCreatureDef objects.
// Its named transfer is the two-argument CPersistContext member template.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERABLEVECTOROFSUBCOMPONENTSGENERICTYPE_NOVTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroSoulsCreatureDef.h"
#include "engine/CPersistContext.h"

template void CPersistContext::TransferVectorOfSubComponents<CHeroSoulsCreatureDef>(
    const char*, std::vector<CHeroSoulsCreatureDef>&);
