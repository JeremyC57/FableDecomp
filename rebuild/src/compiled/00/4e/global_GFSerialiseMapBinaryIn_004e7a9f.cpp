// GFSerialiseMapBinaryIn(CMemoryDataInputStream& stream, map<EQuestCardPrerequisite, long>& out) -- clear the map, read the count, then read each key and value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@JW4EQuestCardPrerequisite@@U?$less@W4EQuestCardPrerequisite@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4EQuestCardPrerequisite@@JU?$less@W4EQuestCardPrerequisite@@@std@@V?$allocator@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E7A9F, 179 bytes, `__fastcall` (stream in ecx, the map in edx, homed at [ebp-10h]), plain `ret`; ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): GFSerialiseMapBinaryIn<long, EQuestCardPrerequisite, less<EQuestCardPrerequisite> >(CMemoryDataInputStream&, map<EQuestCardPrerequisite, long>&) (FableWin.pdb name set); evidence: its caller is CPersistContext::Transfer(map<EQuestCardPrerequisite, long>&) 0x004E7A2D (site 0x004E7A59), called by CQuestCardDef::Transfer 0x004E795A (slot 18 of vtable 0x01241E44, RTTI .?AVCQuestCardDef@@) on this+0x5C (Ego_r.pdb CQuestCardDef::Prerequisites, map<EQuestCardPrerequisite, long>)
// Label: the manifest's "TransferBinaryIn" is a propagated label: this row is GFSerialiseMapBinaryIn<long, EQuestCardPrerequisite, less<EQuestCardPrerequisite> > (family J061, each row its own instantiation).
// Callees: _Rb_tree::clear() 0x004DB748, CPersistTraits<EQuestCardPrerequisite>::TransferBinaryIn 0x004E7B52, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   _Rb_tree::insert_unique(const value_type&) 0x004E7BB5, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (FableWin.pdb, private).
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
enum EQuestCardPrerequisite;
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<long, EQuestCardPrerequisite, std::less<EQuestCardPrerequisite> >(CMemoryDataInputStream& is, std::map<EQuestCardPrerequisite, long, std::less<EQuestCardPrerequisite>, std::allocator<std::pair<const EQuestCardPrerequisite, long> > >& m);
