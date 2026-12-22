// CFileInstaller::CActiveFile::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x009C6DE0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCActiveFile@CFileInstaller@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C6EE0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: No PDB lists this ??_G; the class is fixed by the destructor it calls: calls 009c6de0, landed ??1CActiveFile@CFileInstaller@@QAE@XZ;
//   ~CActiveFile 0x009C6DE0 has both PDB sets; FableWin has the same use as ??_G_Node@?$_List_nod@VCActiveFile@CFileInstaller@@ (Dinkumware list
//   node), and STLport destroys the element itself, hence ??_GCActiveFile; unit lib_file_installer.obj. No other deleting destructor calls that
//   destructor.
// Callees: ??1CActiveFile@CFileInstaller@@QAE@XZ 0x009C6DE0, operator delete 0x00BFE9BC.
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
void EmitCActiveFileDeletingDestructor(CFileInstaller::CActiveFile* p)
{
    p->~CActiveFile();
}
}
