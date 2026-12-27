
// Leaf: ??_GCInstanceManager@@QAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
struct CInstanceManager { public:
    ~CInstanceManager();                       // out of line in Fable.exe: 0x00C2D3B0
};
void DeleteCInstanceManager(CInstanceManager* object)
{
    delete object;
}
