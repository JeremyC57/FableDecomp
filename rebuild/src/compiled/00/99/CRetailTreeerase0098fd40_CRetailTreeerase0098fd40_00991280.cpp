// CThreadedFileManager::CPendingObjectMap::~CPendingObjectMap() -- the compiler-generated destructor: CurrentPosition (trivial), then the
//   Objects map's ~map / ~_Rb_tree inline (clear(): _M_erase 0x0098FD40 on the root when the tree holds nodes, header reset, count zeroed;
//   then the header node freed, free 0x00BFEA14); no vtable store (the class has no virtual functions)
// Leaf: ??1CPendingObjectMap@CThreadedFileManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00991280, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// PDB: FableWin.pdb ??1CPendingObjectMap@CThreadedFileManager@@QAE@XZ (0x0300CE00, directly after its ??0 0x0300CD90); the type record lists
//   ~CPendingObjectMap compiler-generated in both PDBs (FableWin TPI 0xD52B, Ego_r TPI 0xD72A: onemethod attr=103 compgen=1). Layout Objects
//   (map) +0x00, CurrentPosition (map iterator) +0x0C (engine/CThreadedFileManager.h).
// Identity (B1b, B_RTREEDTOR_16, ruling R-B1-2 step 4, the triple's third member): byte-identical twin of 0x009904F0 (~_Rb_tree) and
//   0x00990BD0 (~map) over the proven callee 0x0098FD40; this body directly follows CPendingObjectMap::CPendingObjectMap() 0x00991240
//   (agree_pdb), as FableWin's ??1 follows its ??0 (FableWin.pdb spelling: no descriptive line, A log 2643).
// Form (owner 2026-12-19, compiler-generated destructors land in their implicit form, CX1_DEFDTOR_1): the class declares no destructor; the
//   emission harness below (not a retail function; anonymous namespace, so no global symbol) makes VC7.1 emit the implicit destructor's
//   pick-any COMDAT, identical to the copies landed objects already emit (0x0098E690 ~CThreadedFileManager's object among them). The
//   harness is a class template explicitly instantiated over the private nested type (explicit instantiation skips the access check;
//   VC7.1 refuses a function template there), and calls the destructor qualified, as the landed harness 0x004554C6 does.
// Was the stand-in ??1CRetailTree_erase0098fd40@@QAE@XZ over a local node model, shared with 0x009904F0 / 0x00990BD0 (group-1 collision).
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_REMOVE_FROM_PENDING_DECL
#define FABLE_RETAIL_STLP_MAP
#include "engine/CThreadedFileManager.h"

namespace {
template <class T>
struct CImplicitDestructorEmission {
    static void Destroy(T* object) { object->T::~T(); }
};
template struct CImplicitDestructorEmission<CThreadedFileManager::CPendingObjectMap>;
}
