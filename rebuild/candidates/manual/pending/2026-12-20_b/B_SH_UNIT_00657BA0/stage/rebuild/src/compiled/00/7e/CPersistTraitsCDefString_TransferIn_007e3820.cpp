// CPersistTraits<CDefString>::TransferIn(CPersistContext* context, CStringParser* parser, CDefString* value) -- reads a double-quoted def name and resolves it to its CDefString table index; a missing quote reports a parse error
// Leaf: ?TransferIn@?$CPersistTraits@VCDefString@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCDefString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E3820, 209 bytes (+15 int3 padding), `ret 0Ch`.
// Callees: 0x009BA790 CStringParser::ReadAsSymbol() (by value), 0x0099E960 CCharString::operator!=(const char*) const,
// 0x0099EBF0 CCharString::CCharString(const char*, long), 0x009BA330 CStringParser::ReadAsStringUntilString(const
// CCharString&) (by value), 0x009D5060 CDefString::SetString(const CCharString&), 0x009BAA90 CPersistContext::PersistError(const CStringParser&,
// const CCharString&), 0x0099EAE0 ~CCharString. Strings "\"" @ 0x0122DF24, "Unable to find quoted string" @ 0x01270500,
// "Unable to find closing quote" @ 0x0122DF04.
// The manifest's `CPersistTraits<CCharString>` is propagated: the landed CPersistContext_TransferableVector<CDefString>::
// TransferIn 0x00F33480 tail-jumps here, and the text is handed to CDefString::SetString (0x009D5060, a void member:
// no `mov eax,esi`, so not a constructor; Ego_r.pdb ?SetString@CDefString@@QAEXABVCCharString@@@Z) instead of assigned.
// The CCharString twin is 0x0040E510 (same shape, operator= and one error message for both quotes).
// CDefString is one long table index (Ego_r.pdb); `value->SetString(text)` gives `mov ecx,[esp+18h] ; push eax ; call`.
// Shape: the `parser` argument slot is dead once the parser is in esi, so every by-value symbol / message temporary is
// built there ([esp+14h]); the ReadAsStringUntilString result is the one `push ecx` frame word. The early error return
// is tail-merged by VC into the second error call (the first arm pushes its message and jumps to the shared `push esi ;
// call PersistError`). The implicit const char* -> CCharString conversions use the (text, -1) constructor.
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; the parameters are references, as in both PDBs; the row is an explicit instantiation (strong becomes pick-any, bytes unchanged).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTTRAITS_CDEFSTRING_TRANSFERIN_BODY
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template void CPersistTraits<CDefString>::TransferIn(CPersistContext&, CStringParser&, CDefString&);
