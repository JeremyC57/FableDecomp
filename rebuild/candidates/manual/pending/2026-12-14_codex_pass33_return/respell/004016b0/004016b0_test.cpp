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

#ifndef FABLE_TEST_WITH_SEEK
inline void CDiskFileWin32::SetPosition(long n) { Position=n; }
#endif
static bool CheckCallbacks(CDiskFileWin32& f) {
    CWideString initial;
    f.CDiskFileWin32::Close();
    if (closed!=bases+1) return false;
    closed=bases;
    CWideString path=f.CDiskFileWin32::GetPathname();
    if (f.CDiskFileWin32::IsOpen()) return false;
    f.CDiskFileWin32::Open(path,FILE_ACCESS_READ,0);
    f.CDiskFileWin32::SetLength(0);
#ifndef FABLE_TEST_WITH_SEEK
    f.CDiskFileWin32::SetPosition(0);
    f.CDiskFileWin32::MovePosition(1);
    if (f.CDiskFileWin32::GetPosition()!=1) return false;
#endif
    f.CDiskFileWin32::Read(0,0,0);
    f.CDiskFileWin32::Write(0,0,0);
    f.CDiskFileWin32::GetFileInformation();
    return !f.CDiskFileWin32::Clone() && f.CAFile::IsIOFinished() && f.CAFile::GetAlignment()==1;
}

template<class T> T* CreateInstance();
struct EmptyFile : CAFile {
    void Open(const CWideString&,FileAccessType,unsigned long) {}
    void Close() {}
    void Read(void*,long,CASuspendableProcess*) {}
    void Write(const void*,long,CASuspendableProcess*) {}
    void SetPosition(long) {}
    void MovePosition(long) {}
    long GetPosition() const { return 0; }
    void SetLength(long) {}
    long GetLength() const { return 0; }
    bool IsOpen() const { return false; }
    CWideString GetPathname() const { return CWideString(); }
    CAFile* Clone() const { return 0; }
};
int main() {
    { EmptyFile empty; empty.GetFileInformation(); }
    if (bases!=1) return 4;
    bases=0;
    for (int i=0; i<2048; ++i) {
        CDiskFileWin32* p=CreateInstance<CDiskFileWin32>();
        if (!p) return 1;
        if (!CheckCallbacks(*p) || strings!=1) return 2;
        CAFile* object=p;
        if (i&1) delete object;
        else {
            object->~CAFile();
            ::operator delete(p);
        }
        if (closed!=i+1 || bases!=i+1 || strings!=0) return 3;
    }
    puts("004016b0_TEST PASS 2048 virtual destruction paths");
    return 0;
}
