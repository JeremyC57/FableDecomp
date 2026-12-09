# Overlay for 0x008411D0 LHNetworkLib::LHHttp2::HelperGetDocument (B13A run 1, 2026-12-09)
All three edited headers are the CURRENT repo files plus add-only opt-ins (default branches unchanged).
- engine/LHHttp2.h: FABLE_RETAIL_LHHTTP2_HELPERGETDOCUMENT (inside the FABLE_RETAIL_LHHTTP2 class) declares
  `LH_RETURN Open(const std::string&, unsigned short)` (0x0083FB20), `LH_HTTP_STATUS HelperGetDocument(bool)` (0x008411D0) and,
  unless FABLE_RETAIL_LHHTTP2_DTOR declares it, `LH_RETURN Close()` (0x00840070). Evidence: Ego_r.pdb + FableWin.pdb spellings;
  Ego_r 0x0084E950 / FableWin 0x029E7210 Open(string, port) = assign + port + Open(), retail 0x0083FB20 the same (NAME_FIXES.tsv).
- engine/LHHttpHeaderStatus.h: FABLE_RETAIL_LHHTTPHEADERSTATUS_GETLOCATIONPORT, inline
  `unsigned short GetLocationPort() { ParseLocationData(); return hsPort; }` (Ego_r + FableWin ?GetLocationPort@LHHttpHeaderStatus@LHNetworkLib@@QAEGXZ;
  out-of-line copy 0x0083F640; expanded at 0x008412D9..0x008412E7).
- stlport/fable_string.h:
  - FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED: basic_string(const C*, const A&) defined as the landed 0x00568440 row has it
    (`_Base(a)`, `_M_range_initialize(s, s + T::length(s), forward_iterator_tag())`), and the tagged `_M_range_initialize` member
    template declaration-only (out of line in retail, <const char*> 0x005672D0). The visible constructor is still called out of line;
    its emitted copy equals retail 0x00568440 (both pick-any checkers EQ). Effect: c2 sees the constructor never keeps the allocator's
    address, so the caller's empty allocator temporary shares the materialised bool's frame byte as retail does.
  - FABLE_RETAIL_STLP_STRING_NE_CSTR_OUTOFLINE: `operator!=(const basic_string&, const C*)` declared __cdecl, no inline body
    (retail calls 0x00566EA0 out of line at 0x008412BA).
- engine/LHNetworkTypes.h: verbatim copy of the repo file (no change), only so the overlay LHHttp2.h's `#include "LHNetworkTypes.h"`
  resolves next to it; drop it at landing.
