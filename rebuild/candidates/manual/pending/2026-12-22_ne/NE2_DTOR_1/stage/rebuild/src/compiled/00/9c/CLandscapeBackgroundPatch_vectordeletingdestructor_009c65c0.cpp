// CFileInstaller::CBufferChunk::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x009C6020, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBufferChunk@CFileInstaller@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C65C0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_file_installer.obj, symbol 408); one PDB set is enough. No other deleting destructor
//   calls that destructor.
// Callees: ??1CBufferChunk@CFileInstaller@@QAE@XZ 0x009C6020, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CFileInstaller.h"

namespace {
void EmitCBufferChunkDeletingDestructor(CFileInstaller::CBufferChunk* p)
{
    p->~CBufferChunk();
}
}
