// CAFile::CAFile() -- the base constructor, then this class's vtable
// Leaf: ??0CAFile@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00415C10, 18 bytes. Callee: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0; the class table is
// 0x0122ECCC (rebuild/manifest/rtti-vtables.tsv).
// Name: Ego_r.pdb and FableWin.pdb. FableWin.pdb and Ego_d.pdb take the out-of-line copy from main_game_component.obj, which has nothing to do with the
// class, and Fable.exe has it expanded in the constructors of CDiskFileWin32 (0x0099AD80, 0x0099ADC0): it stands inline in the header. So this home is
// pick-any, as the copy in every other unit.
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CAFILE_INLINE_CTOR
#include "engine/CDiskFileWin32.h"

// Fidelity: scaffolding, not retail. Making the derived class has the compiler write the constructor of its base. Never called.
namespace {
CDiskFileWin32* MakeDiskFile()
{
    return new CDiskFileWin32;
}
}
