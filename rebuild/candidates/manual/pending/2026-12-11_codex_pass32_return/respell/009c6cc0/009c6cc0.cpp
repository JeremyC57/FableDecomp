// Leaf: ?clear@?$_List_base@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@V?$allocator@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@@std@@@std@@QAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#define FABLE_RETAIL_FILE_INSTALLER_SHUTDOWN_PASS32
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFCLASS
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "engine/CFileInstaller.h"

typedef CCountedPointer<const CFileInstaller::CFileInfo> FileInfoPointer;
template void std::_List_base<FileInfoPointer, std::allocator<FileInfoPointer> >::clear();
