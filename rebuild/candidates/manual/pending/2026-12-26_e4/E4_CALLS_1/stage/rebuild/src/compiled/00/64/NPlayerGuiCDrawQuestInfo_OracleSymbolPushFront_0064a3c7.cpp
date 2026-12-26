#pragma optimize("y", off)
// Leaf: ?OracleSymbolPushFront@CDrawQuestInfo@NPlayerGui@@QAEXABVCCharString@@@Z
#pragma optimize("s", on)
// NPlayerGui::CDrawQuestInfo::OracleSymbolPushFront(const CCharString&) -- resolve the symbol to a sprite index and prepend it to the oracle-symbol list when it is a real sprite
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064A3C7, length 38 bytes.
// Callees: CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) @ 0x0064A37B, list<long>::push_front(const long&) @ 0x00655ECE (on OracleSymbols +0x40; manifest "list<C2DCoordI>::_Construct_n" is propagated;
// the body inserts before the head node = end(), so this is push_front; the sibling @ 0x0064A3C7 inserts before head->next = push_front).
// Shape: a frame-pointer size TU; the sprite index is a local whose address is passed on, and VC homes it in the dead `symbol` argument slot
// (`mov [ebp+8],eax ; lea eax,[ebp+8]`); `jle` skips non-positive indices.
class CCharString;

#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"               // list<long>::push_front 0x00655ECE
namespace std { template<> void list<long>::push_front(const long& value); }   // only declared: the row calls it

namespace NPlayerGui {

class CDrawQuestInfo { public:
    unsigned char   _pad[0x40];
    std::list<long> OracleSymbols;                 // +0x40
    long GetScriptSpriteBySymbol(const CCharString& symbol) const;   // 0x0064A37B   // naming step 3: ?GetScriptSpriteBySymbol@CDrawQuestInfo@NPlayerGui@@QBEJABVCCharString@@@Z (PDB access/const)
    void OracleSymbolPushFront(const CCharString& symbol);
};

void CDrawQuestInfo::OracleSymbolPushFront(const CCharString& symbol)
{
    long sprite = GetScriptSpriteBySymbol(symbol);
    if (sprite > 0)
        OracleSymbols.push_front(sprite);
}

}