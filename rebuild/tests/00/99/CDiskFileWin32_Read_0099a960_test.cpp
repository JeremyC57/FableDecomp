#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CAFILE_NOVTABLE
// Leaf: ?GetDescription@CTCPhotojournalCapture@@SI?AVCWideString@@ABV2@@Z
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
#include <io.h>
#include <wchar.h>
#include "engine/CFileInformation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const unsigned char* content;
static long contentSize;
static const CWideString* filenameExpected;
static unsigned opens,closes,conversions,baseCount,baseEnds,stringsMade,stringsEnded;
static bool isCaption,allowTemporary;
static FILE* sourceFile;
static wchar_t caption[264];
CCharString::CCharString(const char* p,long):PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(p))) {}
CCharString::CCharString(const CCharString& other):PStringData(other.PStringData) {}
CCharString::~CCharString() {}
CCharString::operator const char*() const { return reinterpret_cast<const char*>(PStringData); }
CWideString::CWideString(const wchar_t* p) { if(wcslen(p)>=264)abort();wcscpy(caption,p);PStringData=reinterpret_cast<CWideStringData*>(caption); }
CWideString::CWideString(const CWideString& x):PStringData(x.PStringData) {}
CWideString::operator const wchar_t*() const {return PStringData?reinterpret_cast<const wchar_t*>(PStringData):L"";}
CWideString CWideString::NullString;

CBaseClassNonCopyable::CBaseClassNonCopyable(){++baseCount;}
CBaseClassNonCopyable::~CBaseClassNonCopyable(){++baseEnds;}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass(){}
CWideString::CWideString() : PStringData(0) {++stringsMade;}
CWideString::~CWideString(){++stringsEnded;}
CWideString CCharString::ToWideString() const {++conversions;return CWideString();}
bool CAFile::IsIOFinished() const {abort();return false;}
long CAFile::GetAlignment() const {abort();return 0;}
CFileInformation CAFile::GetFileInformation(){abort();return CFileInformation();}
void CDiskFileWin32::Open(const CWideString& name, FileAccessType mode, unsigned long flags)
{
    if ((!allowTemporary && &name!=filenameExpected) || mode!=(isCaption?FILE_ACCESS_READ_WRITE:FILE_ACCESS_READ) || flags!=2 || Opened)abort();
    sourceFile=tmpfile();
    if(!sourceFile || fwrite(content,1,contentSize,sourceFile)!=(unsigned long)contentSize ||
       fflush(sourceFile) || fseek(sourceFile,0,SEEK_SET))abort();
    ++opens;Opened=true;Length=contentSize;Position=0;WinFileHandle=reinterpret_cast<void*>(_get_osfhandle(_fileno(sourceFile)));
}
void CDiskFileWin32::Close(){if(Opened){++closes;Opened=false;fclose(sourceFile);}}
void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*){abort();}
void CDiskFileWin32::SetPosition(long pos){if(pos<0 || pos>Length || fseek(sourceFile,pos,SEEK_SET))abort();Position=pos;}
void CDiskFileWin32::MovePosition(long){abort();}
void CDiskFileWin32::SetLength(long){abort();}
bool CDiskFileWin32::IsOpen() const {return Opened;}
CWideString CDiskFileWin32::GetPathname() const {abort();return CWideString();}
CAFile* CDiskFileWin32::Clone() const {abort();return 0;}
CFileInformation CDiskFileWin32::GetFileInformation(){abort();return CFileInformation();}

int main(){
    unsigned char payload[128],actual[128];CWideString name;filenameExpected=&name;
    for(unsigned n=0;n<=96;++n){
        for(unsigned i=0;i<n;++i)payload[i]=static_cast<unsigned char>(n+7*i);
        content=payload;contentSize=n;CDiskFileWin32 file;file.Open(name,FILE_ACCESS_READ,2);
        file.CDiskFileWin32::Read(actual,0,0);
        if(n){
            long first=n/2;file.CDiskFileWin32::Read(actual,first,0);file.CDiskFileWin32::Read(actual+first,n-first,0);
            if(memcmp(actual,payload,n) || file.GetPosition()!=long(n))return 1;
        }
        file.Close();
    }
    puts("0099a960_TEST PASS");return 0;
}

// R54-2 (agent BEH55): engine/CDiskFileWin32.h now declares GetPosition out of line (retail slot 7 = 0x0099ABD0), so this test,
// which emits the CDiskFileWin32 vtable, defines it as the header-inline body it used before (the cached Position).
long CDiskFileWin32::GetPosition() const { return Position; }
