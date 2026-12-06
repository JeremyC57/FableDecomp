// GFSerialiseMapBinaryIn(CMemoryDataInputStream&, std::map<EOpinionReactionType,EOpinionTargetingConditionType>&) -- [instantiation <EOpinionTargetingConditionType,EOpinionReactionType,std::less<EOpinionReactionType> >] binary persist read of a map: clear it, read the entry count, then per entry read the key and the value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@W4EOpinionTargetingConditionType@@W4EOpinionReactionType@@U?$less@W4EOpinionReactionType@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EOpinionReactionType@@W4EOpinionTargetingConditionType@@U?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@4@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067C110, 226 bytes (+14 int3 padding), `__fastcall` (ecx = stream, edx = map), plain `ret`, /O2.
// Callees: 0x0067A800 (STLport _Rb_tree::_M_erase of the root), CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0,
//   CPersistTraits<EOpinionReactionType>::TransferBinaryIn @ 0x0045E011, CPersistTraits<EOpinionTargetingConditionType>::TransferBinaryIn @ 0x0067AA40,
//   _Rb_tree::insert_unique(const value_type&) @ 0x0067BAF0.
// Identity: Ego_r.pdb + FableWin.pdb ??$GFSerialiseMapBinaryIn@W4EOpinionTargetingConditionType@@W4EOpinionReactionType@@U?$less@W4EOpinionReactionType@@@std@@@@YIX...;
//   caller 0x006797AF (COpinionReactionManagerDef::Transfer, member TargetingCondition, binds this spelling since runs/orm).
// PRIORITY def17 (DEF16): off the row-local map / pair / traits / stream stand-ins (and their made-up same-TU traits bodies) onto the
//   shared body engine/CPersistTraits.h FABLE_RETAIL_GFSERIALISEMAPBINARYIN with the generic traits body visible
//   (FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY, the 0x00632B90 recipe): retail still calls both element traits out of line and homes
//   their empty objects on the pair's first word. clear() stays inline (retail inlines it here, so no STLP_TREE_CLEAR_OUTOFLINE).
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26        // engine/EOpinionReactionType.h + EOpinionTargetingConditionType.h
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
#include "engine/EOpinionTargetingConditionType.h"
#include "engine/CPersistTraits.h"
// Pick-any copy (GOTCHAS 2026-11-24, nf349 SIZE_BODY form): the key traits this instance calls is the generic body; its owner 0x0045E011 is a
// frame-pointer size-mode body, and VC7.1 builds a template instance in the mode at the end of the TU (this /O2 leaf's mode), so it is given
// here as a per-type specialisation of the same body between size pragmas.
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline void CPersistTraits<EOpinionReactionType>::TransferBinaryIn(CMemoryDataInputStream& is, EOpinionReactionType& val) { EOpinionReactionType tval; is.Read(&tval, sizeof(EOpinionReactionType)); val = tval; }
#pragma optimize("", on)
// The value traits' owner 0x0067AA40 is an /O2 body whose two early-return blocks (the Read range check failing) are laid out in the order
// the generic body's ReadSLONG form gives (`long tval = is.ReadSLONG(); val = (T)tval;`, the header's PASS22 generic body); the
// FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY form swaps them (pk NEQ, `jb` / `ja` targets exchanged). Kept out of line as retail calls it.
#pragma auto_inline(off)
template<> __declspec(noinline) inline void CPersistTraits<EOpinionTargetingConditionType>::TransferBinaryIn(CMemoryDataInputStream& is, EOpinionTargetingConditionType& val) { val = (EOpinionTargetingConditionType)is.ReadSLONG(); }
#pragma auto_inline(on)

template void FABLE_FASTCALL GFSerialiseMapBinaryIn<EOpinionTargetingConditionType, EOpinionReactionType, std::less<EOpinionReactionType> >(CMemoryDataInputStream& is, std::map<EOpinionReactionType, EOpinionTargetingConditionType, std::less<EOpinionReactionType>, std::allocator<std::pair<const EOpinionReactionType, EOpinionTargetingConditionType> > >& m);
