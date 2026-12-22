// GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, vector<unsigned long>& out) -- read the count, resize the vector to it (new elements default-constructed), then read each element through its persist traits
// Leaf: ??$GFSerialiseVectorBinaryIn@K@@YIXAAVCMemoryDataInputStream@@AAV?$vector@KV?$allocator@K@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004648A1, 144 bytes, `__fastcall` (stream in ecx, the vector in edx, homed at [ebp-0Ch]), plain `ret`; ebp frame (a size-optimised /Os module: unaligned entry).
// Identity (proven): GFSerialiseVectorBinaryIn<unsigned long>(CMemoryDataInputStream&, vector<unsigned long>&) (FableWin.pdb name set); evidence: its caller is CPersistContext::Transfer(vector<unsigned long>&) 0x00464841, called by NUISystem::CUILocaleGraphicsDef::Transfer 0x0046457D (slot 18 of vtable 0x01235344) on this+0x48 (Ego_r.pdb CUILocaleGraphicsDef::HelpScreenGraphics at +0x50, vector<unsigned long>) and by CInventoryDef::Transfer 0x004678E2 (vtable 0x01233404; Ego_r.pdb StatLevelsTexts, vector<unsigned long>); element reads through CPersistTraits<unsigned long>::TransferBinaryIn 0x0040F8A0
// Label: the manifest's "GFSerialiseVectorBinaryIn<CRGBColour>" is a propagated label: this row reads vector<unsigned long> (family J062, each row its own instantiation).
// Callees: vector<unsigned long>::resize(size_type, const unsigned long&) 0x00464931, CPersistTraits<unsigned long>::TransferBinaryIn 0x0040F8A0,
//   CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (FableWin.pdb, private).
// Shape: FableWin.pdb ??$GFSerialiseVectorBinaryIn@<T>: one traits object for the call (CPersistTraits<T> has a constructor and a destructor), the count
//   through the inline ReadSLONG (CDataInputStream::Read: 64-bit range check, memcpy from the source chunk, else ReadWithSrcChunkOverflow), resize with a
//   default element, then each element read in place; the count stays in its stack slot (no register left), the index in esi.
// Model: the traits body (0x0040F8A0) was compiled earlier in the retail TU, so it is visible here: the traits object needs no store and shares the homed vector pointer's slot.
// Form: explicit instantiation of the shared engine/CPersistTraits.h template; the copy of CPersistTraits<unsigned long>::TransferBinaryIn is the pick-any one of 0x0040F8A0 (speed settings).
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<unsigned long>(CMemoryDataInputStream& is, std::vector<unsigned long, std::allocator<unsigned long> >& vec);
