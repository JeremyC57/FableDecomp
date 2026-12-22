// GFSerialiseMapBinaryIn(CMemoryDataInputStream& stream, map<ECombatCreatureType, long>& out) -- clear the map, read the count, then read each key and value through their persist traits and insert the pair
// Leaf: ??$GFSerialiseMapBinaryIn@JW4ECombatCreatureType@@U?$less@W4ECombatCreatureType@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@W4ECombatCreatureType@@JU?$less@W4ECombatCreatureType@@@std@@V?$allocator@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0046FA94, 175 bytes, `__fastcall` (stream in ecx, the map in edx, homed at [ebp-0Ch]), plain `ret`; ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): GFSerialiseMapBinaryIn<long, ECombatCreatureType, less<ECombatCreatureType> >(CMemoryDataInputStream&, map<ECombatCreatureType, long>&) (FableWin.pdb name set); evidence: its caller is CPersistContext::TransferBinary 0x0046FA22 of CCombatTypeDef::Transfer 0x0046F7C8 (RTTI .?AVCCombatTypeDef@@; Ego_r.pdb CCombatTypeDef::AttackPatterns, map<ECombatCreatureType, long>); key read 0x0046F91B, value read 0x0040FE60 (long)
// Label: the manifest's "GFSerialiseMapBinaryIn<long,long,std::less<long>_>" is a propagated label: this row is GFSerialiseMapBinaryIn<long, ECombatCreatureType, less<ECombatCreatureType> > (family J047, each row its own instantiation).
// Callees: _Rb_tree::clear() 0x00450FF9, CPersistTraits<ECombatCreatureType>::TransferBinaryIn 0x0046F91B, CPersistTraits<long>::TransferBinaryIn 0x0040FE60,
//   _Rb_tree::insert_unique(const value_type&) 0x0046FB43, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (FableWin.pdb, private).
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
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_GFSERIALISEMAPBINARYIN
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/ECombatCreatureType.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseMapBinaryIn<long, ECombatCreatureType, std::less<ECombatCreatureType> >(CMemoryDataInputStream& is, std::map<ECombatCreatureType, long, std::less<ECombatCreatureType>, std::allocator<std::pair<const ECombatCreatureType, long> > >& m);
