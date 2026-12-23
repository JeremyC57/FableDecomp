// Leaf: ??RCSetIllustratorAsDrawing@@QAIXPAUCDrawBase@@@Z
// Calls std::sort on the pair<unsigned long, C3DHelperPoint> records [data, data + count), then clears the flag at +0xC (twin of 0x00A35330).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
struct CDrawBase;

typedef std::pair<unsigned long, C3DHelperPoint> TElem;            // 0x14 bytes
typedef CKeyPairCompareLess<unsigned long, C3DHelperPoint> TLess;   // empty, passed by value

struct CSetIllustratorAsDrawing {
    TLess compare;        // +0
    TElem* base;          // +4
    int index;            // +8
    unsigned char done;   // +0xc

    void __fastcall operator()(CDrawBase* db);
};

void __fastcall CSetIllustratorAsDrawing::operator()(CDrawBase* db)
{
    std::sort(base, base + index, compare);   // 0x00A35150
    done = 0;
}
