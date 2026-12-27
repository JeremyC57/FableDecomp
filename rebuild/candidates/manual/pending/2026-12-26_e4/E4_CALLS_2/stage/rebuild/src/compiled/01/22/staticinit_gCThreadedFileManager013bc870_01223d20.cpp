// `dynamic initializer for 'CThreadedFile::Manager'' -- constructs the manager of the threaded files and registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01223D20, 22 bytes.
// Name: Ego_r.pdb lib_threaded_file.obj and FableWin.pdb have `dynamic initializer for 'CThreadedFile::Manager''. The static is ?Manager@CThreadedFile@@0VCThreadedFileManager@@A,
//   0x013BC870 (kit E4_CALLS_2; was g_CThreadedFileManager_013bc870). Its exit destructor is the row 0x0122A4D0.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_GETMANAGER
#include "fable_threaded_file.h"
class CThreadedFileManager { public:
    CThreadedFileManager();             // 0x0098F3A0
    ~CThreadedFileManager();            // 0x0098E690, reached through the atexit thunk
};

CThreadedFileManager CThreadedFile::Manager;   // 0x013BC870
