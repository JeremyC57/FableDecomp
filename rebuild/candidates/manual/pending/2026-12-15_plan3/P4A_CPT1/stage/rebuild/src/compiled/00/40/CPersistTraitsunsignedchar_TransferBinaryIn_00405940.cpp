// CPersistTraits<unsigned char>::TransferBinaryIn(CMemoryDataInputStream*, unsigned char*) -- binary persist read of a 4-byte value narrowed to unsigned char
// Leaf: ?TransferBinaryIn@?$CPersistTraits@E@@QAEXAAVCMemoryDataInputStream@@AAE@Z
// Naming (PLAN5 P4A_MIX16): the PDB spelling (Ego_r.pdb / FableWin.pdb): the stream and the value by reference, not const;
//   was ?TransferBinaryIn@?$CPersistTraits@..@@QBEXPAUCMemoryDataInputStreamReader@@PA..@Z (stand-in stream class and pointers).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00405940, 144 bytes, `__fastcall` (the empty traits object in ecx is never read), `ret 8`.
// Callee: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0.
// Home (PLAN5 CPersistTraits unit, S2_SUBDEF-4): retail's member is a header inline (engine/CPersistTraits.h's guarded
//   FABLE_RETAIL_CPERSISTTRAITS_ROUTE_BYTE_READER_PASS26 specialization, the body 0x008008B0's pick-any copy already emits); this row
//   emits the same pick-any COMDAT through an address-taking scaffolding helper (comdat_cmp IDENTICAL to 0x008008B0's copy).
#define FABLE_RETAIL_CTCPRECALCULATEDNAVIGATIONROUTE_LOAD_PASS26
#define FABLE_RETAIL_CWORLDMAP_LOCAL_TO_WORLD_VECTOR_PASS26
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_VECTOR_DEFAULT_PASS26
#define FABLE_RETAIL_CPERSISTTRAITS_ROUTE_BYTE_READER_PASS26
#define FABLE_RETAIL_CPERSISTCONTEXT_GETDEFAULTVAL_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_NAMED_DEFAULTS
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY
#include "engine/CThing.h"
#include "engine/CTCPreCalculatedNavigationRoute.h"
#include "engine/CWorldMap.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline specialization's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CPersistTraits<unsigned char>::*TransferBinaryInUCharPtr)(CMemoryDataInputStream&, unsigned char&);
TransferBinaryInUCharPtr AddressOfTransferBinaryInUChar() { return &CPersistTraits<unsigned char>::TransferBinaryIn; }
}
