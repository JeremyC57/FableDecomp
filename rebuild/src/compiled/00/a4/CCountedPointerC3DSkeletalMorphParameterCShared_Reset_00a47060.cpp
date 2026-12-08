// CCountedPointer<C3DSkeletalMorphParameter::CShared>::Reset(CShared* data) -- drop the current share (destroying the shared targets on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@QAEXPAVCShared@C3DSkeletalMorphParameter@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A47060, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00A47040.
// Name (NFB9 2026-12-08, run dd2_shared; was the stand-in CCountedPointer_00a47040::Reset with a local count-block model): Ego_r.pdb 0x00BA18B0 and
//   FableWin.pdb 0x0321E8D0 ?Reset@?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@QAEXPAVCShared@C3DSkeletalMorphParameter@@@Z, the spelling its
//   caller, the C3DSkeletalMorphParameter ctor 0x00A454F0, already binds (two calls, 0x00A45543 / 0x00A455F4); the body stores
//   CCountedPointer<CShared>::DeleteData 0x00A47040 (Ego_r 0x00BA1870 + FableWin 0x0321F160) as the count block's DeleteFunc.
// Shape: engine/CCountedPointer.h Reset (the 0x0069C3D0 / 0x009A7510 / 0x00AECCC0 recipe). The DeleteData COMDAT this TU instantiates is 0x00A47040's
//   body: CShared declared as in that row (destructor 0x00A46D90 out of line).
#include "engine/CCountedPointer.h"

class C3DSkeletalMorphParameter {
public:
    class CShared {
    public:
        ~CShared();                                // 0x00A46D90 (FableWin.pdb 0x0321F1F0 ??1CShared@C3DSkeletalMorphParameter@@QAE@XZ)
    };
};

template void CCountedPointer<C3DSkeletalMorphParameter::CShared>::Reset(C3DSkeletalMorphParameter::CShared*);
