#ifndef FABLE_ENGINE_CTHREADEDFILECALLBACK_H
#define FABLE_ENGINE_CTHREADEDFILECALLBACK_H
#include "engine/CBaseClassNonCopyable.h"
#include "engine/EThreadedFilePriority.h"
// Retail opt-in (Codex pass 17): both PDBs give CBaseClassNonCopyable@0, no data, and these three virtual slots.
class CThreadedFileCallback : public CBaseClassNonCopyable {
public:
    CThreadedFileCallback() { }
#ifndef FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR
    virtual ~CThreadedFileCallback() { }
#endif  // opt-in (row 0x009D61F0): the destructor is compiler-generated in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, so it stores no class table
    virtual bool OnFileReadBegin(void**, EThreadedFilePriority);
    virtual void OnFileReadCompletion(bool);
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CThreadedFileCallback)==4);
#endif
