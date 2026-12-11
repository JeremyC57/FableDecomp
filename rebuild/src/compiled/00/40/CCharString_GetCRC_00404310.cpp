// CCharString::GetCRC() const -- CRC-32 of the string's characters (the empty string's when there is no data)
// Leaf: ?GetCRC@CCharString@@QBEKXZ
// Retail: Fable.exe @ 0x00404310, 46 bytes, plain `ret`; Ego_r.pdb ?GetCRC@CCharString@@QBEKXZ. Body:
// CCRC::Calc(0, GetPString(), GetLength()) -- 0x004014A0 is ?Calc@CCRC@@SIKKPBXK@Z (fastcall seed/data, length on the
// stack; landed callers declare it that way, e.g. 0x008C7C00) -- with GetLength (PStringData ? +4 : 0) evaluated first and
// GetPString (PStringData ? +0 : the shared "" at 0x0129AAF4), and the call duplicated into both arms. Catalog name
// CCharString_ComputeCRC32 is descriptive; 15+ game callers (0x0047F150, 0x0048F6DC, 0x00497EF4, ..). A byte-identical
// body at 0x009914B0, beside CCRC::CalcFromPathname, is the CCRC::CalcFromString(const CCharString&) twin.
// Layout: Ego_r.pdb CCharString { CCharStringData* PStringData } with CBasicString<char> { char* PData; ulong StringLength }
// at the head of CCharStringData. No engine/ header for CCharString.
// Shape: /O2; both getters test the null case first (`PStringData == 0 ? .. : ..`), which puts the empty-string arms first.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT;
//   FableWin.pdb keeps its copy in main.obj, not the char-string TU). The row defined it strongly out of line over a local model, so
//   every includer that emits the same inline (Codex pass 32 row 0x00A36A80) gave LNK2005 in the /FORCE link. The row now includes
//   the shared fable_string.h body (FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE) and takes its address in an anonymous-namespace helper,
//   so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Was: a local CCharString / CCharStringData model binding the ?g_EmptyString@@3QBDB stand-in for ?NullChar@CCharString@@1DB.
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#include "fable_string.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared CCharString::GetCRC so this object emits it out of line as a
// pick-any COMDAT (retail 0x00404310 is that out-of-line copy). Internal to this TU; never called.
unsigned long (CCharString::* ReferenceGetCRC())() const
{
    return &CCharString::GetCRC;
}
}
