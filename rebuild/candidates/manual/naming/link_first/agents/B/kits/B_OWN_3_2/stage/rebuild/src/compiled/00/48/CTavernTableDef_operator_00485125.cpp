// std::pair<const CWideString, bool>::pair(const pair<CWideString, bool>& p) -- build a map entry from a make_pair result
// Leaf: ??$?0VCWideString@@_N@?$pair@$$CBVCWideString@@_N@std@@QAE@ABU?$pair@VCWideString@@_N@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485125, 27 bytes, `ret 4`, returns `this`.
// Identity: called by the two VerifySignatureCached rows 0x0047ED0A and 0x005957D9 (cache.insert(make_pair(filename, valid))), which bind this
//   name. STLport 4.6 _pair.h member-template constructor. The equal body 0x004853BD is the copy constructor. Was the propagated label ??4CTavernTableDef.
// Callee: CWideString::CWideString(const CWideString&) 0x0099B720.
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::pair<const CWideString, bool>::pair(const std::pair<CWideString, bool>&);
