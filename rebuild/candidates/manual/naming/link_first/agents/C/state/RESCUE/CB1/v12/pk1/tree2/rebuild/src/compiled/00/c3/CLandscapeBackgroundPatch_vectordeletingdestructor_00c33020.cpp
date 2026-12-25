
// Leaf: ??_GCDefaultAudioFile@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
class CDefaultAudioFile { public:
    CDefaultAudioFile();
    virtual ~CDefaultAudioFile();                       // out of line in Fable.exe: 0x00C33040
};
CDefaultAudioFile::CDefaultAudioFile()                                   // stores the class table, so VC7.1 writes the deleting destructor of its slot
{
}
