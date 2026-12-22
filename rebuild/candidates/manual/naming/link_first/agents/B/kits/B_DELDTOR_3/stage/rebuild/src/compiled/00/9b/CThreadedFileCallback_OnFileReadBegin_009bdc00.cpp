// CThreadedFileCallback::OnFileReadBegin(void**, EThreadedFilePriority) -- the default: returns true
// Leaf: ?OnFileReadBegin@CThreadedFileCallback@@UAE_NPAPAXW4EThreadedFilePriority@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BDC00, slot 1 of the class table 0x0129B388.
// Naming (2026-12-22, kit B_DELDTOR_3): the virtual with its PDB signature (FableWin.pdb); was a plain member with two int parameters on a local model.
#define FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR   // compiler-generated in Ego_r.pdb, FableWin.pdb and Ego_d.pdb
#include "engine/CThreadedFileCallback.h"

bool CThreadedFileCallback::OnFileReadBegin(void**, EThreadedFilePriority) { return true; }
