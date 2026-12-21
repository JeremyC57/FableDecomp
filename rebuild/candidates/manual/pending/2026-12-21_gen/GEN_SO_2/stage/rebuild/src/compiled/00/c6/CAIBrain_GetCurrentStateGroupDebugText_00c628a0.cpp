// Leaf: ?ForwardToMemberVirtualIfSet_00c628a0@CAIBrain@@QAEHXZ
// Name: ForwardToMemberVirtualIfSet_00c628a0 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardToMemberVirtualIfSet) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?GetCurrentStateGroupDebugText@CAIBrain@@QAEHXZ was a shared catalog label, also
//   defined at 0x00C628D0. Callers resolve through the alias table: they keep their spelling (?GetUnitSize@CPKDecompressedStream@@QAEJXZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   Rejected name evidence (PB1 review 2026-12-21, cheaper edit; owner "Yes to both"): no PDB / map name and no binder spelling in a PDB set or STLport: cheaper edit. Evidence seen: class token CAIBrain on ?GetCurrentStateGroupDebugText@CAIBrain@@QAEHXZ.
//   The class token CAIBrain is a pre-existing stand-in, kept because renaming it would move other symbols.
#include "rebuild_abi.h"
// CAIBrain::GetCurrentStateGroupDebugText @ 0x00c628a0
// mov eax,[ecx+4]; test; jne L; or eax,-1; ret; L: mov ecx,[ecx+4]; mov eax,[ecx]; jmp [eax+N]
// If no active state group, return -1; else tail-call a virtual on it.
struct CStateGroup {
    virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4();
};
class CAIBrain { public: void *pad0; CStateGroup *m_group; int ForwardToMemberVirtualIfSet_00c628a0(); };
int CAIBrain::ForwardToMemberVirtualIfSet_00c628a0()
{
    if (m_group == 0) return -1;
    return m_group->v1();
}