// CPersistContext::Transfer<CCharString>(const char* name, std::vector<CCharString>& value) -- persist one vector member ("TextTags"): CRC-check the key, then by mode text load / text save / binary load / binary save / reset to empty
// Leaf: ??$TransferVector@VCCharString@@@CPersistContext@@QAEXPBDAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049B8D0 (the switch table follows the code), `ret 8`. Called from CProgressDisplay::InitialiseTextures (0x0049A0B0) with the key "TextTags".
// Callees: CPersistContext::CheckCRC 0x00404500, CPersistContext::TransferVectorLoadText 0x009BB110 and TransferVectorSaveText
//   0x009BAC80 (both take the CPersistContext_TransferableVector<T> wrapper, vtable 0x012387E4), GFSerialiseVectorBinaryIn<T>
//   0x00433273 and GFSerialiseVectorBinaryOut<T> 0x00433227 (both `__fastcall` stream, vector), and for the reset mode
//   the inline `clear()` calling the out-of-line `erase(begin(), end())` (0x0043336A, result dropped).
// Shape: the persist mode (CPersistContext +0x18: 0 text load, 1 text save, 2 binary load, 3 binary save, 4 reset) is a
//   closed enum, so the switch ends in `default: __assume(0)` and VC7.1 emits the bare `jmp [eax*4+table]` with no range
//   check; VC7.1 lays the case bodies out in source order, and retail has them 4,3,2,1,0, so the source lists them in that
//   order. The 8-byte frame is the {vtable, vector*} wrapper shared by the two text arms; the key stays in edi from the
//   CheckCRC push. CPersistContext layout from Ego_r.pdb (0x2C bytes): UseDefaults +0x14, Mode +0x18, PLoadStream +0x24,
//   PSaveStream +0x28. The element type comes from the PDB member that owns the key where one exists.
// Model: the shared headers; shared body FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY, whose comment names this address; as the landed 0x00F333B0.
// Pick-any: ?clear@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXXZ (home 0x00485FE8) is emitted here but not referenced; the copy is the one the landed 0x00B33390 emits (PK_DEBT).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "engine/CPersistContext.h"
#include "fable_string.h"

template void CPersistContext::TransferVector<CCharString>(const char* name, std::vector<CCharString, std::allocator<CCharString> >& value);
