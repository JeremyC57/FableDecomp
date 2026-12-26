import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
# --- CAFile::ReadVar<unsigned long> 0x00516D90 and its five callers
K='??$ReadVar@K@CAFile@@QAEXAAKPAVCASuspendableProcess@@@Z'
wr(path('00516d90'),'''// CAFile::ReadVar<unsigned long>(unsigned long& var, CASuspendableProcess* psuspendable) -- reads one unsigned long from the file; when the file needs
//   aligned reads, through a zeroed byte buffer rounded up to the alignment
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00516D90, length 114 bytes. Byte-identical to 0x00516180, another 4-byte instantiation.
// Identity: FableWin.pdb, debug\\world_map.obj: symbols 1790 and 1791 are ReadVar<unsigned long> and ReadVar<unsigned char>, side by side; in Fable.exe
//   the next function after this one is ReadVar<unsigned char> 0x00516E10. All callers are the ReadFromFile members of CBaseSerialise / CReplaceSerialise
//   (0x0051A240, 0x0051CBB0, 0x008269A0, 0x00826A00, 0x008275B0), which read the unsigned long ByteLength. Was ReadVar<int>(int*).
// Callees: CAFile virtual slot 13 (+0x34) GetAlignment, slot 3 (+0x0c) Read(void*, long, CASuspendableProcess*), CArray<unsigned char>(unsigned int)
//   0x00514E20, free 0x00BFEA14 (the inline destructor).
// Shape: the shared body of engine/CAFile.h, as in 0x00516180 (its header has the notes on the two GetAlignment calls and on the size constructor).
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_VISIBLE_NOINLINE
#include "engine/CAFile.h"

template void CAFile::ReadVar<unsigned long>(unsigned long& var, CASuspendableProcess* psuspendable);
'''%K,'\n')
fresh('008269a0','008275b0','0051a240','0051cbb0','00826a00')
for a in ('008269a0','008275b0','0051a240','0051cbb0','00826a00'):
    cut(a,'class CAFile {','#',"#define FABLE_RETAIL_CAFILE\n#define FABLE_RETAIL_CAFILE_READVAR_DECL\n#include \"engine/CAFile.h\"                              // ReadVar<unsigned long> 0x00516D90, ReadVar<unsigned char> 0x00516E10\n\n")
    ed(a,('    int length;\n    file.ReadVar(&length, process);','    unsigned long length;\n    file.ReadVar(length, process);'),('file.ReadVar(&version, process)','file.ReadVar(version, process)'))
    t,n=rd(path(a)); t=t.replace('ReadVar<int>','ReadVar<unsigned long>'); wr(path(a),t,n)
