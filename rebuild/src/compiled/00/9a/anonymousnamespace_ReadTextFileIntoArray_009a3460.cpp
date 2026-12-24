// Leaf: ?ReadTextFileIntoArray@?A0xcd77839d@@YIKABVCWideString@@AAV?$CArray@G@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CARRAY
#include "engine/CDiskFileWin32.h"
#include "engine/CArray.h"
namespace {
unsigned long __fastcall ReadTextFileIntoArray(const CWideString& filename, CArray<unsigned short>& text)
{
    CDiskFileWin32 file;
    file.CDiskFileWin32::Open(filename, FILE_ACCESS_READ, 2);
    unsigned long length = file.GetLength();
    CArray<char> buffer;
    buffer.resize(length + 1);
    file.CDiskFileWin32::Read(buffer.GetAsCArray(), length, 0);
    file.CDiskFileWin32::Close();
    if (static_cast<unsigned char>(buffer[0]) == 0xFF && static_cast<unsigned char>(buffer[1]) == 0xFE) {
        unsigned long count = length / 2 - 1;
        text.resize(count + 1);
        for (unsigned long i = 0; i < count; ++i)
            text[i] = (unsigned short)(((unsigned short)static_cast<unsigned char>(buffer[i * 2 + 3]) << 8) + (unsigned short)static_cast<unsigned char>(buffer[i * 2 + 2]));
        text[count] = 0;
        return count;
    } else if (static_cast<unsigned char>(buffer[0]) == 0xFE && static_cast<unsigned char>(buffer[1]) == 0xFF) {
        unsigned long count = length / 2 - 1;
        text.resize(count + 1);
        for (unsigned long i = 0; i < count; ++i)
            text[i] = (unsigned short)(((unsigned short)static_cast<unsigned char>(buffer[i * 2 + 2]) << 8) + (unsigned short)static_cast<unsigned char>(buffer[i * 2 + 3]));
        text[count] = 0;
        return count;
    } else {
        unsigned long count = length;
        text.resize(count + 1);
        for (unsigned long i = 0; i < count; ++i)
            text[i] = (unsigned short)static_cast<unsigned char>(buffer[i]);
        text[count] = 0;
        return count;
    }
}
unsigned long __fastcall ReadTextFileIntoArray(const CCharString& name,CArray<unsigned short>& dest)
{
    return ReadTextFileIntoArray(name.ToWideString(),dest);
}
}