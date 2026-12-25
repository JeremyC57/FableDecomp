
// Leaf: ??_GCForwardingAudioFile@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
class CForwardingAudioFile { public:
    CForwardingAudioFile();
    virtual ~CForwardingAudioFile();                       // out of line in Fable.exe: 0x00C330E0
};
CForwardingAudioFile::CForwardingAudioFile()                                   // stores the class table, so VC7.1 writes the deleting destructor of its slot
{
}
