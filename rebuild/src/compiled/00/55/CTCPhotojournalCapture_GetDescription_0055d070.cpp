// Leaf: ?GetDescription@CTCPhotojournalCapture@@SI?AVCWideString@@ABV2@@Z
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_PHOTOJOURNAL_GET_DESCRIPTION
#include "engine/CTCPhotojournalCapture.h"
#include "engine/CDiskFileWin32.h"
void* __cdecl operator new[](unsigned int);
void __cdecl operator delete[](void*);
CWideString __fastcall CTCPhotojournalCapture::GetDescription(const CWideString& filename)
{
    CDiskFileWin32 file;
    file.Open(filename, FILE_ACCESS_READ_WRITE, 2);
    long fileLength = file.GetLength();
    file.SetPosition(fileLength - 4);
    long descriptionLength;
    file.Read(&descriptionLength, 4, 0);
    if (descriptionLength >= 0 && descriptionLength <= 0x200) {
        file.SetPosition(fileLength - descriptionLength - 4);
        wchar_t* buffer = new wchar_t[descriptionLength];
        file.Read(buffer, descriptionLength, 0);
        CWideString description(buffer);
        delete[] buffer;
        file.Close();
        return description;
    }
    file.Close();
    return CWideString::NullString;
}