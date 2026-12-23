// std::pair _Dest_val: release the second member, then tail-call the first
// Leaf: ?Destroy@Pair@@QAEXXZ
// (this+0x0 and this+0x8). __fastcall this=ecx. pack(1) pins the offsets.
// C32X (h12 caller respell): each half is a CInitBaseClass (shared engine/CInitBaseClass.h, 8 bytes); the callee 0x0099A410 is
// ~CInitBaseClass (Ego_r.pdb + FableWin.pdb ??1CInitBaseClass@@UAE@XZ), called directly (qualified), not the stand-in Part::Release_0099a410.
#include "engine/CInitBaseClass.h"
#pragma pack(push,1)
struct Pair {
    CInitBaseClass first;
    CInitBaseClass second;
    void Destroy();
};
#pragma pack(pop)
void Pair::Destroy() {
    this->second.CInitBaseClass::~CInitBaseClass();
    this->first.CInitBaseClass::~CInitBaseClass();
}