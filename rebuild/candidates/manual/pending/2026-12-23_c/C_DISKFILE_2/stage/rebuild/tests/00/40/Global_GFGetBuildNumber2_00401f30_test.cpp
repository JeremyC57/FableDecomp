#include <stdio.h>
#include <stddef.h>
// Behaviour spies for the callees GFGetBuildNumber2 (0x00401F30) binds: the two string classes' ctors and
// destructors, CAFile::PathExists, the CDiskFileWin32 ctor/Close and the base destructor.
// The classes come from the shared headers, with the row's switches (kit C_DISKFILE_2), so that both files write one class table.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29   // CCharString(CAFile&, long)
#include "fable_string.h"
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24            // CFileInformation(), complete for the two empty bodies below
#include "engine/CFileInformation.h"
#include "engine/CDiskFileWin32.h"
void __cdecl GFGetBuildNumber2();
enum BuildEvent
{
    EVENT_ASSIGN_WIDE,
    EVENT_PATH_EXISTS,
    EVENT_DESTROY,
    EVENT_DISK_CONSTRUCT,
    EVENT_FILE_CONSTRUCT,
    EVENT_ASSIGN_STRING,
    EVENT_DISK_CLOSE,
    EVENT_DISK_BASE_CLEANUP
};

struct BuildCall
{
    BuildEvent Event;
    const void* Self;
    const void* Argument;
    int ValueA;
    int ValueB;
};

CCharString GVersionString;                        // test placeholder (the spy log is reset before every check)
static BuildCall gCalls[20];
static int gCallCount;
static bool gPathExists;
static const void* gDiskVtable;          // the CDiskFileWin32 vtable, as constructed

static void Record(BuildEvent event, const void* self, const void* argument, int valueA, int valueB)
{
    if (gCallCount >= 20) return;
    BuildCall& call = gCalls[gCallCount++];
    call.Event = event;
    call.Self = self;
    call.Argument = argument;
    call.ValueA = valueA;
    call.ValueB = valueB;
}

CWideString::CWideString(const wchar_t* text)
{
    if (text == 0) return;          // the spy file's own Pathname member below
    Record(EVENT_ASSIGN_WIDE, this, text, 0, 0);
}

bool __fastcall CAFile::PathExists(const CWideString& path)
{
    Record(EVENT_PATH_EXISTS, &path, 0, 0, 0);
    return gPathExists;
}

CWideString::~CWideString()
{
    Record(EVENT_DESTROY, this, 0, 0, 0);
}

CCharString::~CCharString()
{
    Record(EVENT_DESTROY, this, 0, 0, 0);
}

CDiskFileWin32::CDiskFileWin32(const CWideString& path, FileAccessType accessType, unsigned long shareMode) : Pathname((const wchar_t*)0)
{
    gDiskVtable = *reinterpret_cast<void* const*>(this);
    Record(EVENT_DISK_CONSTRUCT, this, &path, (int)accessType, (int)shareMode);
}

CCharString::CCharString() : PStringData(0)
{
}

CCharString::CCharString(CAFile& file, long length)
{
    Record(EVENT_FILE_CONSTRUCT, this, &file, length, 0);
}

const CCharString& CCharString::operator=(const CCharString& other)
{
    Record(EVENT_ASSIGN_STRING, this, &other, 0, 0);
    return *this;
}

void CDiskFileWin32::Close()
{
    Record(EVENT_DISK_CLOSE, this, *reinterpret_cast<void* const*>(this), 0, 0);   // the vtable the destructor stored
}

// The other virtual functions fill the class table only; the row does not call them.
void CDiskFileWin32::Open(const CWideString&, FileAccessType, unsigned long) {}
void CDiskFileWin32::Read(void*, long, CASuspendableProcess*) {}
void CDiskFileWin32::Write(const void*, long, CASuspendableProcess*) {}
void CDiskFileWin32::SetPosition(long) {}
void CDiskFileWin32::MovePosition(long) {}
long CDiskFileWin32::GetPosition() const { return 0; }
void CDiskFileWin32::SetLength(long) {}
bool CDiskFileWin32::IsOpen() const { return false; }
CWideString CDiskFileWin32::GetPathname() const { return CWideString((const wchar_t*)0); }
CFileInformation CDiskFileWin32::GetFileInformation() { return CFileInformation(); }
CFileInformation CAFile::GetFileInformation() { return CFileInformation(); }
CAFile* CDiskFileWin32::Clone() const { return 0; }
long CAFile::GetAlignment() const { return 1; }
bool CAFile::IsIOFinished() const { return true; }

CBaseClass::CBaseClass()
{
}

CBaseClass::~CBaseClass()
{
}

CBaseClassNonCopyable::CBaseClassNonCopyable()
{
}

CBaseClassNonCopyable::~CBaseClassNonCopyable()
{
    Record(EVENT_DISK_BASE_CLEANUP, this, 0, 0, 0);
}

int main()
{
    gCallCount = 0;
    gPathExists = false;
    GFGetBuildNumber2();
    if (gCallCount != 3) return 1;
    if (gCalls[0].Event != EVENT_ASSIGN_WIDE) return 2;
    if (gCalls[1].Event != EVENT_PATH_EXISTS) return 3;
    if (gCalls[2].Event != EVENT_DESTROY) return 4;

    gCallCount = 0;
    gPathExists = true;
    GFGetBuildNumber2();
    if (gCallCount != 12) return 5;
    if (gCalls[0].Event != EVENT_ASSIGN_WIDE ||
        gCalls[1].Event != EVENT_PATH_EXISTS ||
        gCalls[2].Event != EVENT_DESTROY) return 6;
    if (gCalls[3].Event != EVENT_ASSIGN_WIDE) return 7;
    if (gCalls[4].Event != EVENT_DISK_CONSTRUCT ||
        gCalls[4].ValueA != 1 || gCalls[4].ValueB != 2) return 8;
    if (gCalls[5].Event != EVENT_DESTROY) return 9;
    if (gCalls[6].Event != EVENT_FILE_CONSTRUCT || gCalls[6].ValueA != -1) return 10;
    if (gCalls[7].Event != EVENT_ASSIGN_STRING ||
        gCalls[7].Self != &GVersionString ||
        gCalls[7].Argument != gCalls[6].Self) return 11;
    if (gCalls[8].Event != EVENT_DESTROY || gCalls[8].Self != gCalls[6].Self) return 12;
    if (gCalls[9].Event != EVENT_DISK_CLOSE ||
        gCalls[9].Self != gCalls[4].Self ||
        gCalls[9].Argument != gDiskVtable) return 13;        // the destructor restored CDiskFileWin32's vtable before Close
    if (gCalls[10].Event != EVENT_DESTROY) return 14;
    if (gCalls[11].Event != EVENT_DISK_BASE_CLEANUP ||
        gCalls[11].Self != gCalls[9].Self) return 15;

    printf("GF_GET_BUILD_NUMBER_2_TEST PASS\n");
    return 0;
}
