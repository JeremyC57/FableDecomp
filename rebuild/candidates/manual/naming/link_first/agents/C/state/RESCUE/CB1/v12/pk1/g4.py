exec(open(__import__('os').environ['L']+'/v12/pk1/w.py').read())
def thin(a,cls,parent,text,size=30):
    w(a,"// %s::`scalar deleting destructor'(unsigned int) -- compiler-generated%s\n// Leaf: ??_G%s@@UAEPAXI@Z\n"%(cls,text,cls)+nm(a)+'// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n// Thin row: the file of the constructor 0x%s, included below, emits the class table with this function; no code of its own.\n#include "../%s"\n'%(a.upper(),size,parent.upper(),path(parent).split('rebuild/')[1]))
thin('00c33020','CDefaultAudioFile','00c32fc0',', slot 4 of the class table 0x012B4F4C: calls ~CDefaultAudioFile 0x00C33040')
thin('00c330c0','CForwardingAudioFile','00c330a0',', slot 4 of the class table 0x012B4F60: calls ~CForwardingAudioFile 0x00C330E0')
thin('00c1b970','CForwardingFileManager','00c1b950',', slot 1 of the class table 0x012B3224: calls ~CForwardingFileManager 0x00C1B990')
s=open(D+'src/00c09b40.cpp').read()
w('00c33000',"// CAudioFile::`scalar deleting destructor'(unsigned int) -- the inline empty destructor puts the class table 0x012B4F38 back, then operator delete when bit 0 is set\n// Leaf: ??_GCAudioFile@@UAEPAXI@Z\n"+nm('00c33000')+'''// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33000, 31 bytes, slot 4 of the class table 0x012B4F38.
// Table (kit C_PKTABLES_1): 0x012B4F38 has five slots, 0 to 3 pure (0x00BFEA08), 4 this function; the row had a local class with the destructor alone.
#define FABLE_RETAIL_CAUDIOFILE_INLINE_DTOR
#include "libpk/CAudioFile.h"

namespace {
// Fidelity: scaffolding, not retail: the call of the inline destructor makes the compiler write the class table and this function.
void EmitFileDestructor(CAudioFile* file)
{
    file->CAudioFile::~CAudioFile();
}
}
''')
