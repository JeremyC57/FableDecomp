// std::pair<const CWideString, bool>::pair(const pair& p) -- copy a map entry: the string by its copy constructor, then the flag
// Leaf: ??0?$pair@$$CBVCWideString@@_N@std@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004853BD, 27 bytes, `ret 4`, returns `this`.
// Identity: called by the node factory 0x00485A46 (value at +0x10) of the tree whose _M_insert 0x00485BF0 and _M_find 0x004856CD are
//   map<CWideString, bool>, and by the _Construct helper 0x00485722. STLport 4.6 _pair.h; the form of the landed 0x004297DB.
//   The equal body 0x00485125 is the converting constructor. Was the propagated label ??4CTavernTableDef.
// Callee: CWideString::CWideString(const CWideString&) 0x0099B720.
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::pair<const CWideString, bool>::pair(const std::pair<const CWideString, bool>&);
