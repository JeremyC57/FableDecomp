// CAFile::CAFile() -- the base constructor, then this class's vtable
// Leaf: ??0CAFile@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00415C10, length 18 bytes (+ int3 padding).
// Name: Ego_r.pdb and FableWin.pdb declare the constructor (user-declared); FableWin.pdb and Ego_d.pdb take its out-of-line copy from main_game_component.obj.
// It stands inline in the shared header: main_game_component.obj has nothing to do with the class.
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0. The vtable is 0x0122ECCC (rtti-vtables.tsv).
#define FABLE_RETAIL_CAFILE_DEFAULT_CTOR_FORCEINLINE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#include "engine/CAFile.h"
// Fidelity: scaffolding, not retail. The helper only makes the compiler emit the header's constructor.
namespace { class __declspec(novtable) CEmitFile : public CAFile { public: CEmitFile(); }; CEmitFile::CEmitFile() { } }
