// CTCPhotojournalCapture::AddDescription(const CWideString& filename, const CWideString& description) -- append a caption to a saved photojournal screenshot: open the file read/write, seek to its end, write the caption's UTF-16 characters, then its character count as a trailing long, close
// Leaf: ?AddDescription@CTCPhotojournalCapture@@SIXABVCWideString@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055CFB0, 178 bytes (192 with padding), plain `ret` (static /Gr __fastcall:
//   filename in ecx, description in edx). No direct callers found (xref.py: 0); the reader is its twin
//   GetDescription 0x0055D070 (seek to end - 4, read the count, accept 0..0x200).
// Callees: CBaseClassNonCopyable() 0x0099A2F0, CWideString() 0x0099AED0, CDiskFileWin32::Open 0x0099A6A0 /
//   SetPosition 0x0099ABF0 / Write 0x0099AA90 / Close 0x0099A920 (direct calls: the local's dynamic type is known),
//   CWideString::GetAsCharArray 0x0099AF10, CWideString::GetLength 0x0099B220, ~CWideString 0x0099B510,
//   ~CBaseClassNonCopyable 0x0099A300.
// Label correction: catalogued as unscoped "AddDescription"; Ego_r.pdb
//   `?AddDescription@CTCPhotojournalCapture@@SIXABVCWideString@@0@Z` (static, __fastcall).
// Layout: the classes of engine/CDiskFileWin32.h and engine/CAFile.h (slots 12 and 13 of 0x0122D06C, IsIOFinished 0x00401650 and GetAlignment
//   0x00401660, are functions of CAFile).
// Shape: the default constructor stores Opened = false after the Pathname constructor (scheduled among the Open
//   pushes); the text pointer is taken into a local before the length call (edi), and the count is a second
//   GetLength into a stack long; the explicit Close() precedes the inline destructor's own Close().
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#include "engine/CDiskFileWin32.h"

class CTCPhotojournalCapture {
public:
    static void __fastcall AddDescription(const CWideString& filename, const CWideString& description);
};

void __fastcall CTCPhotojournalCapture::AddDescription(const CWideString& filename, const CWideString& description)
{
    CDiskFileWin32 file;
    file.Open(filename, FILE_ACCESS_READ_WRITE, 2);
    file.SetPosition(file.GetLength());
    const wchar_t* text = description.GetAsCharArray();
    file.Write(text, description.GetLength() * sizeof(wchar_t), 0);
    long length = description.GetLength();
    file.Write(&length, sizeof(length), 0);
    file.Close();
}