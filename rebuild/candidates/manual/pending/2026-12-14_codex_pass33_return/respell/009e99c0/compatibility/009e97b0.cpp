// Leaf: ??0CMemoryFile@@QAE@ABVCWideString@@W4FileAccessType@@K@Z
#define FABLE_RETAIL_MEMFILE_CONSTRUCTORS_PASS33
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CMemoryFile.h"

CMemoryFile::CMemoryFile(const CWideString& pathname, FileAccessType access, unsigned long flags)
{
    Open(pathname, access, flags);
}
