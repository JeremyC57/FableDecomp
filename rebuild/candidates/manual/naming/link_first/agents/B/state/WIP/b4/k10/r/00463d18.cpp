// GFSerialiseMapBinaryIn(CMemoryDataInputStream& stream, map<EHeroTrainableStatType, long>& out) -- clear the map, read the count, then read each key and value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@JW4EHeroTrainableStatType@@U?$less@W4EHeroTrainableStatType@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EHeroTrainableStatType@@JU?$less@W4EHeroTrainableStatType@@@std@@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00463D18, 179 bytes, `__fastcall` (stream in ecx, the map in edx, homed at [ebp-10h]), plain `ret`; ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): GFSerialiseMapBinaryIn<long, EHeroTrainableStatType, less<EHeroTrainableStatType> >(CMemoryDataInputStream&, map<EHeroTrainableStatType, long>&) (FableWin.pdb name set); evidence: its caller is CPersistContext::Transfer(CHeroAbilityStatPackage&) 0x00463CA6 (site 0x00463CD2), the transfer of Ego_r.pdb CHeroAbilityStatPackage::StatThresholds (map<EHeroTrainableStatType, long>), called by CMeleeCombatAbilityDef::Transfer 0x00463BFF and CHeroCombatDef::Transfer 0x004665B6 (slot 18 of vtables 0x01234D5C / 0x01234CF4)
// Label: the manifest's "TransferBinaryIn" is a propagated label: this row is GFSerialiseMapBinaryIn<long, EHeroTrainableStatType, less<EHeroTrainableStatType> > (family J061, each row its own instantiation).
// Callees: _Rb_tree::clear() 0x00450E92, CPersistTraits<EHeroTrainableStatType>::TransferBinaryIn 0x00463DCB, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   _Rb_tree::insert_unique(const value_type&) 0x00463E2E, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (FableWin.pdb, private).
// Shape: FableWin.pdb ??$GFSerialiseMapBinaryIn@<V><K><C>: one key-traits and one value-traits object for the whole call (FableWin.pdb: CPersistTraits<T>
//   has a constructor and a destructor; the constructor value-initialises DefaultVal), clear, the count through the inline ReadSLONG (CDataInputStream::Read:
//   64-bit range check, memcpy from the source chunk, else ReadWithSrcChunkOverflow), then per element a zeroed pair<K, V>, the two traits reads and
//   map::insert of the converted value_type; the counted loop runs down a register.
// Form: explicit instantiation of the shared engine/CPersistTraits.h template, as the landed 0x0045C95A. The optimize pragmas stand after the last include, so that this object's
//   copy of CPersistTraits<long>::TransferBinaryIn is speed code like its home 0x0040FE60.
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<long, EHeroTrainableStatType, std::less<EHeroTrainableStatType> >(CMemoryDataInputStream& is, std::map<EHeroTrainableStatType, long, std::less<EHeroTrainableStatType>, std::allocator<std::pair<const EHeroTrainableStatType, long> > >& m);
