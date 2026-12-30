// CPersistTraits<CFaction>::CPersistTraits() -- constructs DefaultVal, a CFaction at +0x00, and nothing else
// Leaf: ??0?$CPersistTraits@VCFaction@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BAA40, 12 bytes: `push esi ; mov esi,ecx ; call 0x006BA420 (CFaction::CFaction) ; mov eax,esi ; pop esi ; ret`.
// Name: FableWin.pdb and Ego_d.pdb have the function (FableWin 0x02446F00, faction_manager.obj); its debug body calls CFaction::CFaction and nothing else. Nothing in
//   Fable.exe calls the retail function; the place decides: it is the next function behind CPersistTraits<CFaction>::TransferBinaryIn 0x006BA8B0,
//   as 0x006DC1B0 stands behind the TransferBinaryIn of its traits class. The five other callers of 0x006BA420 have PDB names of their own.
// Form: explicit instantiation of the constructor in engine/CPersistTraits.h, as row 0x006DC1B0.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CFACTION_CTOR_OUTOFLINE
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_map.h"
#include "engine/CFaction.h"
#include "engine/CPersistTraits.h"

template CPersistTraits<CFaction>::CPersistTraits();
