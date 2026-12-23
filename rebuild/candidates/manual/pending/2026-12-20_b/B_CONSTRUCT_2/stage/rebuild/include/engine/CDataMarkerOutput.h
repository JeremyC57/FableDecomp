#ifndef FABLE_ENGINE_CDATAMARKEROUTPUT_H
#define FABLE_ENGINE_CDATAMARKEROUTPUT_H
// New header (row 0x00CD4E30 std::_Construct<CDataMarkerOutput::CElement>). Ego_r.pdb + FableWin.pdb: public nested class CElement and the
// public member Elements (vector<CElement>); retail CElement is 12 bytes (__uninitialized_copy 0x00CD4E60, __uninitialized_fill_n 0x00CD4EA0).
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CDataMarkerOutput {
public:
    class CElement {
    public:
        CCharString   VariableName;                          // +0x00
        CCharString   DataAsString;                          // +0x04
        unsigned long DataAsULONG;                           // +0x08
    };
    std::vector<CElement> Elements;                          // +0x00
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CDataMarkerOutput::CElement) == 0xc);
#endif
