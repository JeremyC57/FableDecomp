#ifndef FABLE_ENGINE_NGAMECOMPONENTHELPERS_CCASEINSENSITIVESTRINGCOMPARE_H
#define FABLE_ENGINE_NGAMECOMPONENTHELPERS_CCASEINSENSITIVESTRINGCOMPARE_H
// The comparator that the front end sorts its wide-string lists with (std::sort 0x004977D0). Type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb: size 1,
// base std::binary_function<CWideString,CWideString,bool>, no members, one function: operator() const, _wcsicmp(a, b) < 0, expanded in Fable.exe.
#include "stlport/fable_containers.h"
class CWideString;
namespace NGameComponentHelpers {
class CCaseInsensitiveStringCompare : public std::binary_function<CWideString, CWideString, bool> {
public:
    bool operator()(const CWideString& a, const CWideString& b) const;
};
}
#endif
