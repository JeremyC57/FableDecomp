#ifndef FABLE_ENGINE_NGAMECOMPONENTHELPERS_CCASEINSENSITIVESTRINGCOMPARE_H
#define FABLE_ENGINE_NGAMECOMPONENTHELPERS_CCASEINSENSITIVESTRINGCOMPARE_H
// The comparator that the front end sorts its wide-string lists with (std::sort 0x004977D0). Type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb: size 1,
// base std::binary_function<CWideString,CWideString,bool>, no members, one function: operator() const, _wcsicmp(a, b) < 0, expanded in Fable.exe.
#include "stlport/fable_containers.h"
class CWideString;
namespace NGameComponentHelpers {
class CCaseInsensitiveStringCompare : public std::binary_function<CWideString, CWideString, bool> {
public:
#ifndef FABLE_RETAIL_CCASEINSENSITIVESTRINGCOMPARE_BODY
    bool operator()(const CWideString& a, const CWideString& b) const;
#else
    // Opt-in (unit 0x004977D0): the body, inline as in FableWin.pdb (game_component_helpers.hpp, lines 20-22). The file reads fable_string.h (CWideString) and <string.h> before.
    bool operator()(const CWideString& a, const CWideString& b) const { return _wcsicmp(a.GetAsCharArray(), b.GetAsCharArray()) < 0; }
#endif
};
}
#endif
