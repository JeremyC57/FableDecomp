// std::pair _Dest_val: destroy the second string, then the first one (a tail call)
// Leaf: ?Destroy@Pair@@QAEXXZ
// (this+0x0 and this+0x4). __fastcall this=ecx. Callee: CCharString::~CCharString 0x0099EAE0, twice. The qualified calls emit no ??_GCCharString.
// Name: Pair::Destroy is a stand-in. No PDB has the class of this pair, so the row keeps it (EXTRA_RULES.md, "~pair without a PDB record").
#include "fable_string.h"
struct Pair {
    CCharString first;
    CCharString second;
    void Destroy();
};
void Pair::Destroy() {
    this->second.CCharString::~CCharString();
    this->first.CCharString::~CCharString();
}
