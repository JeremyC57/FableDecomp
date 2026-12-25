
// Leaf: ??_GCInstanceRegistry@@QAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
class CInstanceRegistry { public:
    ~CInstanceRegistry();                       // out of line in Fable.exe: 0x00C2BE10
};
void DeleteCInstanceRegistry(CInstanceRegistry* object)
{
    delete object;
}
