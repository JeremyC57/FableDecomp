// CCarriedReadableDef::Transfer(CPersistContext& context) -- persist the readable item's two text tags (title and body CDefString table positions) through the context: load or save each after its CRC check
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E1E30, length 119 bytes (ret 4).
// Callees: CPersistContext::CheckCRC(const char*) @ 0x00404500 (with the empty literal 0x0122D70E), the CDefString
// binary read @ 0x0044FC00 (`__fastcall` on the tag, the load stream as argument; manifest label
// "CPersistTraits<float>::TransferBinaryIn" is propagated), CDataOutputStream's long write @ 0x00993EB0 (manifest
// label "WriteCBYTE" is propagated).
// Layout: rebuild/include/engine/CCarriedReadableDef.h (Ego_r.pdb): TitleTextTag_TablePos +0x28,
// BodyTextTag_TablePos +0x2c (each a CDefString = one TablePos long). The context's mode is at +0x18 (2 = load from
// the stream at +0x24, 3 = save to the stream at +0x28), as the landed CPersistContext::TransferBinary bodies.
// Shape: two inlined per-tag transfers (`CheckCRC("")` then a two-case `switch` lowered to `sub eax,2 ; je ;
// dec eax ; jne`); the first tag's address is formed up front (`lea ebx,[edi+28h]`), the second by `add edi,2Ch`;
// the second save path returns directly (tail-duplicated epilogue).
// Leaf: ?Transfer@CCarriedReadableDef@@UAEXAAVCPersistContext@@@Z
// Class-model move (NF322, 2026-11-23): defined on the real class of engine/CCarriedReadableDef.h under FABLE_RETAIL_CCARRIEDREADABLEDEF_VIRTUAL_MODEL (the opt-in polymorphic model;
//   was CCarriedReadableDef_Methods::Transfer); the retail RTTI vftable placement names this PDB member here.
#define FABLE_RETAIL_CCARRIEDREADABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCarriedReadableDef.h"

#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER                 // CDefString::TransferBinaryOut, inline: writes TablePos
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext.h"

// The specialization of the home 0x0045228F, expanded twice below. Compiled in size mode at its own point, so that the unused copy equals the home.
#pragma optimize("s", on)
template <> inline void CPersistContext::Transfer<CDefString>(CDefString& value)
{
    CheckCRC("");
    switch (Mode) {
    case MODE_LOAD_BINARY:
        value.TransferBinaryIn(*PLoadStream);
        break;
    case MODE_SAVE_BINARY:
        value.TransferBinaryOut(*PSaveStream);
        break;
    }
}
#pragma optimize("", on)

void CCarriedReadableDef::Transfer(CPersistContext& context) {
    context.Transfer(*reinterpret_cast<CDefString*>(&TitleTextTag_TablePos));
    context.Transfer(*reinterpret_cast<CDefString*>(&BodyTextTag_TablePos));
}
