// public: void __thiscall C3DAnimationManager::Initialise(CMeshDataBank *)
// Leaf: ?Initialise@C3DAnimationManager@@QAEXPAVCMeshDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A9D730.
// Name: as in the PDB name sets; the class is the one of the shared header.
class CMeshDataBank;
class C3DAnimationManager { public: char pad[0x4]; unsigned long f; void M(unsigned long v); 
    public: void Initialise(CMeshDataBank *);
};
// Leaf: ?M@C3DAnimationManager@@QAEXK@Z
void C3DAnimationManager::Initialise(CMeshDataBank * v_)
{
    unsigned long v = (unsigned long)(v_); this->f = v; }
