// GFSerialiseMapBinaryIn(CMemoryDataInputStream&, std::map<EOpinionReactionType,EOpinionAttitudeType>&) -- [instantiation <EOpinionAttitudeType,EOpinionReactionType,std::less<EOpinionReactionType> >] binary persist read of a map: clear it, read the entry count, then per entry read the key and the value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@W4EOpinionAttitudeType@@W4EOpinionReactionType@@U?$less@W4EOpinionReactionType@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EOpinionReactionType@@W4EOpinionAttitudeType@@U?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionAttitudeType@@@std@@@4@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067C020, 226 bytes (+14 int3 padding), `__fastcall` (ecx = stream, edx = map), plain `ret`, /O2.
// Callees: 0x0067A7C0 (STLport _Rb_tree::_M_erase of the root), CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0,
//   CPersistTraits<EOpinionReactionType>::TransferBinaryIn @ 0x0045E011, CPersistTraits<EOpinionAttitudeType>::TransferBinaryIn @ 0x0045ED25,
//   _Rb_tree::insert_unique(const value_type&) @ 0x0067BA30.
// Identity: Ego_r.pdb + FableWin.pdb ??$GFSerialiseMapBinaryIn@W4EOpinionAttitudeType@@W4EOpinionReactionType@@U?$less@W4EOpinionReactionType@@@std@@@@YIX...;
//   caller 0x0067977F (COpinionReactionManagerDef::Transfer, member AttitudeCondition, binds this spelling since runs/orm).
// PRIORITY def17 (DEF16): off the row-local map / pair / traits / stream stand-ins (and their made-up same-TU traits bodies) onto the
//   shared body engine/CPersistTraits.h FABLE_RETAIL_GFSERIALISEMAPBINARYIN with the generic traits body visible
//   (FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY, the 0x00632B90 recipe): retail still calls both element traits out of line and homes
//   their empty objects on the pair's first word. clear() stays inline (retail inlines it here, so no STLP_TREE_CLEAR_OUTOFLINE).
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
#include "engine/EOpinionAttitudeType.h"
#include "engine/CPersistTraits.h"
// Pick-any copies (GOTCHAS 2026-11-24, nf349 SIZE_BODY form): the element traits this instance calls are the generic body; their owners
// 0x0045E011 / 0x0045ED25 are frame-pointer size-mode bodies, and VC7.1 builds a template instance in the mode at the end of the TU (this /O2
// leaf's mode), so each is given here as a per-type specialisation of the same body between size pragmas.
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline void CPersistTraits<EOpinionReactionType>::TransferBinaryIn(CMemoryDataInputStream& is, EOpinionReactionType& val) { EOpinionReactionType tval; is.Read(&tval, sizeof(EOpinionReactionType)); val = tval; }
template<> __declspec(noinline) inline void CPersistTraits<EOpinionAttitudeType>::TransferBinaryIn(CMemoryDataInputStream& is, EOpinionAttitudeType& val) { EOpinionAttitudeType tval; is.Read(&tval, sizeof(EOpinionAttitudeType)); val = tval; }
#pragma optimize("", on)

template void FABLE_FASTCALL GFSerialiseMapBinaryIn<EOpinionAttitudeType, EOpinionReactionType, std::less<EOpinionReactionType> >(CMemoryDataInputStream& is, std::map<EOpinionReactionType, EOpinionAttitudeType, std::less<EOpinionReactionType>, std::allocator<std::pair<const EOpinionReactionType, EOpinionAttitudeType> > >& m);
