
// Leaf: ??_GCForwardingFileManager@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
class CForwardingFileManager { public:
    CForwardingFileManager();
    virtual ~CForwardingFileManager();                       // out of line in Fable.exe: 0x00C1B990
};
CForwardingFileManager::CForwardingFileManager()                                   // stores the class table, so VC7.1 writes the deleting destructor of its slot
{
}
