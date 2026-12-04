// Leaf: ?LoadFromFile@CSymbolMap@@QAE_NABVCWideString@@@Z
#define FABLE_RETAIL_SYMBOLMAP_READ_BUFFER
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSYMBOLMAP_NAMESUSED
#define FABLE_RETAIL_CSYMBOLMAP_CURRENTFILENAME
#define FABLE_RETAIL_CVECTORMAP_DEALLOCATEMEMORY
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE
#include <stdlib.h>
#include <string.h>
#include "engine/CDiskFileWin32.h"
#include "engine/CSymbolMap.h"

void FABLE_FASTCALL GFRemoveComments(char* buffer, const char* start, const char* end);

static inline char* ReadWholeFile(CDiskFileWin32& file)
{
    unsigned long length = file.CDiskFileWin32::GetLength() + 1;
    char* buffer = length ? static_cast<char*>(malloc(length)) : 0;
    memset(buffer, 0, length);
    buffer[file.CDiskFileWin32::GetLength()] = 0;
    file.CDiskFileWin32::Read(buffer, file.CDiskFileWin32::GetLength(), 0);
    return buffer;
}

bool CSymbolMap::LoadFromFile(const CWideString& filename)
{
    bool ok = false;
    SLONGMap.DeallocateMemory();
    NamesUsed.clear();
    CurrentFilename = filename;
    CDiskFileWin32 file;
    file.Open(filename, FILE_ACCESS_READ, 2);
    char* buffer = ReadWholeFile(file);
    GFRemoveComments(buffer, "//", "\n");
    GFRemoveComments(buffer, "//", "\r");
    GFRemoveComments(buffer, "/*", "*/");
    if (ParseBuffer(buffer))
        ok = true;
    SLONGMap.Update();
    SLONGMap.DeallocateUnusedMemory();
    CurrentFilename = L"";
    if (buffer)
        free(buffer);
    return ok;
}
