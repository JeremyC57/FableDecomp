class C3DMeshInfo
{ public:
    int unused00[15];
    int physicsMeshIndex; // +0x3c

    bool HasPhysicsMesh() const;
};

bool C3DMeshInfo::HasPhysicsMesh() const
{
    return physicsMeshIndex != -1;
}
// Naming (NF494, 2026-11-29): self ?HasPhysicsMesh@C3DMeshInfo@@QAI_NPAX@Z -> ?HasPhysicsMesh@C3DMeshInfo@@QBE_NXZ (both PDB sets; NF492 PROVEN; R493-4 fastcall-with-unused-edx -> PDB thiscall const).
