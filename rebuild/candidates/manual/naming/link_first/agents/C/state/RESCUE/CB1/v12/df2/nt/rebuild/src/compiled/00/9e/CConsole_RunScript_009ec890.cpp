// CConsole::RunScript(const CWideString& filename) -- run a console script file: when the file exists read it whole into a NUL-terminated char buffer, strip // (to \n, \r or the end) and /* */ comments, and hand the text to RunTextCommand
// Leaf: ?RunScript@CConsole@@QAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EC890, 402 bytes, thiscall, `ret 4`.
// Identity: Ego_r.pdb `?RunScript@CConsole@@QAEXABVCWideString@@@Z`; donor order RunTextCommand (landed 0x009EC710),
//   RunScript, ProcessBindKeyInput matches retail, and the landed console command CConsole::ConsoleRunScript 0x009ECB70
//   calls this address (0x009ECC53). Every caller binds the invented `?ExecuteConfigFile@CConsole@@QAEXABVCWideString@@@Z`
//   (in neither PDB; NAME_FIXES.tsv).
// Callees: CBaseClassNonCopyable() 0x0099A2F0 / ~ 0x0099A300, CWideString() 0x0099AED0 / ~ 0x0099B510 (the inlined
//   CDiskFileWin32 default ctor and dtor, vtable 0x0122D06C), CAFile::PathExists 0x00999230 (static __fastcall),
//   CDiskFileWin32::Open 0x0099A6A0 / Read 0x0099A960 / Close 0x0099A920 (direct: the file is a local of known type),
//   CArray<char>(unsigned) 0x00411910, GFRemoveComments 0x00A60410 (x4), CCharString(const char*, long) 0x0099EBF0 / () 0x0099E4B0 /
//   ~ 0x0099EAE0, CStringParser(const char*, callback, const CCharString&, long) 0x00414E30 with its inlined dtor
//   (~_List_base<CStringParserCommentBoundaries> 0x004046B0, ~CBaseClass 0x0099A2E0), CConsole::RunTextCommand 0x009EC710, free.
// Shape: an early `return` when the path is missing (the hoisted `lea ecx, file` before the branch: the if-block form
//   recomputes it after the Open pushes); the default ctor assigns Opened in its body (after the Pathname ctor); the parser
//   and a CParsedItem are built and left unused (as in RunTextCommand's loop prologue); the text is the buffer's
//   GetAsCArray() (its own address when empty) converted implicitly to the const CCharString& parameter (a frame
//   temporary passed by `lea`; an explicit CCharString(...) passes the constructor's eax).
// Literals: "//" 0x0129B204, "\n" 0x0129B208, "\r" 0x0129B200, "\0" 0x0129C5F0, "/*" 0x0129B1F8, "*/" 0x0129B1FC, "" 0x0122D70E.
// Layout: Ego_r.pdb CDiskFileWin32 (0x1c) and CStringParser (retail 0x28: STLport list is 4 bytes); CParsedItem as the
//   landed RunTextCommand 0x009EC710.
// Table (kit C_DISKFILE_2): CDiskFileWin32 comes from engine/CDiskFileWin32.h and the strings from fable_string.h; the class table 0x0122D06C is whole.
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY           // ~list<CStringParserCommentBoundaries> 0x004046B0: called, no copy here
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE   // DEF60 bq409: retail calls CArray<char>(unsigned) 0x00411910 out of line (FableWin twin 0x030AC8E3 calls ??0?$CArray@D@@QAE@I@Z)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
class CASuspendableProcess;
void __fastcall GFRemoveComments(char* text, const char* start, const char* end);   // 0x00A60410

#define FABLE_RETAIL_CSTRINGPARSER                     // the constructor 0x00414E30 is declared only
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// NF245 (2026-11-22, the 0x004046B0 family; nf243 ruling 2 (a)): the row-local std::allocator / std::list stand-ins replaced by the
//   shared STLport list (declaration-only _List_base ctor / dtor): the comment list's destructor call
//   binds ??1?$_List_base@VCStringParserCommentBoundaries@@..@std@@QAE@XZ (0x004046B0; list's own ~list is the 5-byte jmp 0x00404710).
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/CStringParser.h"
// NF245 / DEF60 bq409: the row-local CArray stand-in replaced by engine/CArray.h (the size constructor declared only).

class CConsole { public:
    void RunTextCommand(const CCharString& text);       // 0x009EC710
    void RunScript(const CWideString& filename);
};

void CConsole::RunScript(const CWideString& filename)
{
    CDiskFileWin32 file;
    if (!CAFile::PathExists(filename))
        return;
    file.Open(filename, FILE_ACCESS_READ, 2);
    CArray<char> buffer(file.GetLength() + 1);
    file.Read(&buffer[0], file.GetLength(), 0);
    buffer[file.GetLength()] = 0;
    GFRemoveComments(&buffer[0], "//", "\n");
    GFRemoveComments(&buffer[0], "//", "\r");
    GFRemoveComments(&buffer[0], "//", "\0");             // 0x0129C5F0: a 4-aligned literal of zero bytes (not the shared "" 0x0122D70E)
    GFRemoveComments(&buffer[0], "/*", "*/");
    CStringParser parser(&buffer[0], 0, CCharString(""), 0);
    CParsedItem item;
    RunTextCommand(buffer.GetAsCArray());
}