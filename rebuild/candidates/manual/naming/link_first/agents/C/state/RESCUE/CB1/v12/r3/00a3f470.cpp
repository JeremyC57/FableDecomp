// Pair::Destroy() -- destroy the two strings of the pair at +0x0, the second one first (the last call is a tail call)
// Leaf: ?Destroy@Pair@@QAEXXZ
// Callee: CCharString::~CCharString 0x0099EAE0, twice. The name of the function itself is a stand-in: no PDB has a pair with these element types.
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
