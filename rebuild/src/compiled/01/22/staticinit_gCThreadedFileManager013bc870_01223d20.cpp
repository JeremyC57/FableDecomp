// `dynamic initializer for 'CThreadedFile::Manager'' -- constructs the manager of the threaded files and registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01223D20, 22 bytes.
// Name: Ego_r.pdb lib_threaded_file.obj and FableWin.pdb have `dynamic initializer for 'CThreadedFile::Manager''. The static is ?Manager@CThreadedFile@@0VCThreadedFileManager@@A,
//   0x013BC870 (kit E4_CALLS_2; was g_CThreadedFileManager_013bc870). Its exit destructor is the row 0x0122A4D0.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_GETMANAGER
#include "engine/CThreadedFileManager.h"

CThreadedFileManager CThreadedFile::Manager;   // 0x013BC870
