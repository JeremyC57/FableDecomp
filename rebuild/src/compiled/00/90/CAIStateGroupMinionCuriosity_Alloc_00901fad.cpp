// CAIStateGroup_MinionCuriosity::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionCuriosity (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_MinionCuriosity vftable 0x128B2A8
// Leaf: ?Alloc@CAIStateGroup_MinionCuriosity@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901FAD, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionCuriosity@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_MinionCuriosity) (Ego_r.pdb 32 bytes); vftable 0x128B2A8 (RTTI .?AVCAIStateGroup_MinionCuriosity@@ : CAIStateGroupBase).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionCuriosity's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionCuriosity` inlines the implicit one, as retail does.
// Layout: no engine header models CAIStateGroup_MinionCuriosity, so it is declared here (the no-header form of the landed b14 rows) on engine/CAIStateGroupBase.h
//   (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch + _MEMBERS, sizeof 0x14); own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment; the inlined ctor constructs none of them).
//   Virtuals: the slots where retail vftable 0x128B2A8 differs from the base's 0x01288C60, each with the base slot's signature and the
//   access of the spelling bound at that slot. Nothing else is declared.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#pragma pack(push, 1)
class CAIStateGroup_MinionCuriosity : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x00901FAD Ego_r.pdb + FableWin.pdb
    virtual bool IsRunnable();                                          // slot 11 0x00933AE0 Ego_r.pdb + FableWin.pdb, the landed row 0x00933AE0 ?IsRunnable@CAIStateGroup_MinionCuriosity@@UAE_NXZ
    virtual void Update();                                              // slot 12 0x00933B30 Ego_r.pdb + FableWin.pdb, the landed row 0x00933B30 ?Update@CAIStateGroup_MinionCuriosity@@UAEXXZ
public:
    unsigned char CuriosityPos[0xc];                        // +0x14 C3DVector
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionCuriosity) == 0x20);
FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_MinionCuriosity, CuriosityPos) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionCuriosity::Alloc()
{
    return new CAIStateGroup_MinionCuriosity;
}