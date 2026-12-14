#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#include "engine/CFileInformation.h"
static int closed, strings, bases;
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CAFile::~CAFile() { ++bases; }
inline CWideString::CWideString():PStringData(0) { ++strings; }
inline CWideString::CWideString(const CWideString& text):PStringData(text.PStringData) { ++strings; }
inline CWideString::~CWideString() { --strings; }
inline CDateAndTime::CDateAndTime():Year(0),Month(0),Day(0),Hour(0),Minute(0),Second(0),Millisecond(0) {}
inline bool CAFile::IsIOFinished() const { return true; }
inline long CAFile::GetAlignment() const { return 1; }
inline CFileInformation CAFile::GetFileInformation() { return CFileInformation(); }
inline void CDiskFileWin32::Open(const CWideString&,FileAccessType,unsigned long) { Opened=true; }
inline void CDiskFileWin32::Close() { ++closed; Opened=false; }
inline void CDiskFileWin32::Read(void*,long,CASuspendableProcess*) {}
inline void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*) {}
inline void CDiskFileWin32::MovePosition(long n) { Position+=n; }
inline long CDiskFileWin32::GetPosition() const { return Position; }
inline void CDiskFileWin32::SetLength(long n) { Length=n; }
inline bool CDiskFileWin32::IsOpen() const { return Opened; }
inline CWideString CDiskFileWin32::GetPathname() const { return Pathname; }
inline CAFile* CDiskFileWin32::Clone() const { return 0; }
inline CFileInformation CDiskFileWin32::GetFileInformation() { return CFileInformation(); }


#include <string.h>
#include <stdlib.h>
#include <eh.h>
#pragma comment(lib, "kernel32.lib")
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void*, long, long*, unsigned long);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*,unsigned long,unsigned long,
    void*,unsigned long,unsigned long,void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) unsigned __stdcall GetTempFileNameA(const char*,const char*,unsigned,char*);
extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char*);

static void* handle;
static CDiskFileWin32* current;
static int converted, copied, live;
inline CCharString::CCharString(const char* s,long)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(s))) { ++live; }
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData) { ++live; ++copied; }
inline CCharString::~CCharString() { --live; }
inline CCharString::operator const char*() const {
    const char* text=reinterpret_cast<const char*>(PStringData);
    if (!strcmp(text,"Cannot seek past end of file")) ++converted;
    return text;
}
inline CDiskFileWin32::CDiskFileWin32(const CWideString& file,FileAccessType mode,unsigned long)
    : AccessType(mode),Position(0),Length(100),WinFileHandle(handle),Opened(true),Pathname(file) {}

// Under /Od without exception unwinding, the uncaught bad seek reaches
// the CRT terminate handler. Check the diagnostic and both positions first.
static void __cdecl CheckBadSeek() {
    bool ok=converted==1 && copied==1 && current->GetPosition()==100 &&
        SetFilePointer(handle,0,0,1)==100;
    CloseHandle(handle);
    if (ok) puts("0099abf0_TEST PASS 101 seeks, unchanged cursor and invalid seek");
    exit(ok ? 0 : 4);
}
int main() {
    // Confirm that the test observes the by-value conversion and release.
    {
        CCharString value("fixture",-1);
        CCharString copy(value);
        if (strcmp(static_cast<const char*>(copy),"fixture")) return 1;
    }
    if (live || copied!=1 || converted) return 1;
    copied=0;
    char temp[260];
    if (!GetTempFileNameA(".","wad",0,temp)) return 1;
    handle=CreateFileA(temp,0xc0000000UL,0,0,3,0x04000080,0);
    if (handle==(void*)-1) { DeleteFileA(temp); return 2; }
    CWideString path;
    CDiskFileWin32 file(path,FILE_ACCESS_READ_WRITE,0);
    for (long i=0;i<=100;++i) {
        file.SetPosition(i);
        if (file.GetPosition()!=i || SetFilePointer(handle,0,0,1)!=(unsigned long)i) return 3;
    }
    SetFilePointer(handle,7,0,0);
    file.SetPosition(100);
    if (SetFilePointer(handle,0,0,1)!=7) return 3;
    SetFilePointer(handle,100,0,0);
    current=&file;
    set_terminate(CheckBadSeek);
    file.SetPosition(101);
    return 5;
}
