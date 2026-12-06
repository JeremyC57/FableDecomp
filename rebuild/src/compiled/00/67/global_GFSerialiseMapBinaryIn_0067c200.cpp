// GFSerialiseMapBinaryIn(CMemoryDataInputStream&, std::map<EOpinionReactionType,float>&) -- [instantiation <float,EOpinionReactionType,std::less<EOpinionReactionType> >] binary persist read of a map: clear it, read the entry count, then per entry read the key and the value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@MW4EOpinionReactionType@@U?$less@W4EOpinionReactionType@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EOpinionReactionType@@MU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@M@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067C200, 230 bytes (+10 int3 padding), `__fastcall` (ecx = stream, edx = map), plain `ret`, /O2.
// Callees: 0x0067A840 (STLport _Rb_tree::_M_erase of the root), CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0,
//   CPersistTraits<EOpinionReactionType>::TransferBinaryIn @ 0x0045E011, CPersistTraits<float>::TransferBinaryIn @ 0x0040EFB0,
//   _Rb_tree::insert_unique(const value_type&) @ 0x0067BBB0.
// Identity: Ego_r.pdb + FableWin.pdb ??$GFSerialiseMapBinaryIn@MW4EOpinionReactionType@@U?$less@W4EOpinionReactionType@@@std@@@@YIX...;
//   caller 0x006797DF (COpinionReactionManagerDef::Transfer, member PreReactionDelay, binds this spelling since runs/orm).
// PRIORITY def17 (DEF16): off the row-local map / pair / traits / stream stand-ins (and their made-up same-TU traits bodies) onto the
//   shared body engine/CPersistTraits.h FABLE_RETAIL_GFSERIALISEMAPBINARYIN with the generic traits body visible
//   (FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY, the 0x00632B90 recipe): retail still calls both element traits out of line and homes
//   their empty objects on the pair's first word. clear() stays inline (retail inlines it here, so no STLP_TREE_CLEAR_OUTOFLINE).
//   Float value: retail calls CPersistTraits<float>::TransferBinaryIn 0x0040EFB0 out of line too, but /O2 expands the visible generic
//   float instance, so it is the generic body as a same-TU noinline specialisation (the 0x0045DF5E / 0x00469381 family recipe).
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29   // engine/EOpinionReactionType.h (as the TransferMap owners 0x0045DEE9 / 0x004ECD36)
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/EOpinionReactionType.h"
#include "engine/CPersistTraits.h"
// Pick-any copy (GOTCHAS 2026-11-24, nf349 SIZE_BODY form): the key traits this instance calls is the generic body; its owner 0x0045E011 is a
// frame-pointer size-mode body, and VC7.1 builds a template instance in the mode at the end of the TU (this /O2 leaf's mode), so it is given
// here as a per-type specialisation of the same body between size pragmas.
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline void CPersistTraits<EOpinionReactionType>::TransferBinaryIn(CMemoryDataInputStream& is, EOpinionReactionType& val) { EOpinionReactionType tval; is.Read(&tval, sizeof(EOpinionReactionType)); val = tval; }
#pragma optimize("", on)
// The family recipe (0x0045DF5E / 0x00469381): retail calls CPersistTraits<float>::TransferBinaryIn 0x0040EFB0 out of line, so the
// float instance is the generic body (FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY, unchanged) kept out of line here; /O2 would expand it.
#pragma auto_inline(off)
template<> __declspec(noinline) inline void CPersistTraits<float>::TransferBinaryIn(CMemoryDataInputStream& is, float& val) { float tval; is.Read(&tval, sizeof(float)); val = tval; }
#pragma auto_inline(on)

template void FABLE_FASTCALL GFSerialiseMapBinaryIn<float, EOpinionReactionType, std::less<EOpinionReactionType> >(CMemoryDataInputStream& is, std::map<EOpinionReactionType, float, std::less<EOpinionReactionType>, std::allocator<std::pair<const EOpinionReactionType, float> > >& m);
