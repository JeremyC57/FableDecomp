// CCountedPointer<C3DSkeletalMorphParameter::CShared>::DeleteData(void* data) -- the counted pointer's per-type deleter for a morph parameter's shared targets: destroy them and free the block
// Leaf: ?DeleteData@?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A47040, 23 bytes (+ int3 padding), static __fastcall (the object in ecx), plain `ret`.
// Name (NFB9 2026-12-08, run dd2_shared; was the made-up `?CTCMapwho_OnDie@@YIXPAVCTCMapwho@@@Z`, shared with 0x0048D890 / 0x00AECBF0): Ego_r.pdb 0x00BA1870
//   and FableWin.pdb 0x0321F160 ?DeleteData@?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@SIXPAX@Z (one name per address in each PDB).
// Identity: its one retail reference is `mov dword ptr [eax+4], 0x00A47040` at 0x00A470B0 in Reset 0x00A47060 (Ego_r 0x00BA18B0 + FableWin 0x0321E8D0
//   ?Reset@?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@QAEXPAVCShared@C3DSkeletalMorphParameter@@@Z), called by the C3DSkeletalMorphParameter
//   ctor 0x00A454F0 (`SharedData.Reset(new CShared)`, `new` 0x24). The body calls ~CShared 0x00A46D90 (FableWin.pdb 0x0321F1F0
//   ??1CShared@C3DSkeletalMorphParameter@@QAE@XZ: it destroys NegativeTarget +0x10 then PositiveTarget +0x00; its other caller is the ??_G 0x00A46FA0),
//   then operator delete 0x00BFE9BC. Not an ICF fold: one name per address in each PDB, a call target of its own.
// Shape: the shared CCountedPointer<T>::DeleteData body `delete static_cast<T*>(data)`, explicit instantiation of the member alone (0x00443500 / 0x00AECCA0
//   form). C3DSkeletalMorphParameter has no engine header: its nested CShared is declared here with its out-of-line destructor only (the NFB7 0x009A73B0
//   CProfileManager precedent).
#include "engine/CCountedPointer.h"

class C3DSkeletalMorphParameter {
public:
    class CShared {
    public:
        ~CShared();                                // 0x00A46D90 (FableWin.pdb 0x0321F1F0 ??1CShared@C3DSkeletalMorphParameter@@QAE@XZ)
    };
};

template void FABLE_FASTCALL CCountedPointer<C3DSkeletalMorphParameter::CShared>::DeleteData(void*);
