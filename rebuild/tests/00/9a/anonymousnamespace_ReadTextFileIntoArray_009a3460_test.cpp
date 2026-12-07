#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "../src/compiled/00/9a/anonymousnamespace_ReadTextFileIntoArray_009a3460.cpp"
#include "engine/CFileInformation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const unsigned char* content;
static long contentSize;
static const CWideString* filenameExpected;
static unsigned opens,reads,closes;
CBaseClassNonCopyable::CBaseClassNonCopyable(){}
CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass(){}
CWideString::CWideString() : PStringData(0) {}
CWideString::~CWideString(){}
CWideString CCharString::ToWideString() const {return CWideString();}
bool CAFile::IsIOFinished() const {abort();return false;}
long CAFile::GetAlignment() const {abort();return 0;}
CFileInformation CAFile::GetFileInformation(){abort();return CFileInformation();}
void CDiskFileWin32::Open(const CWideString& name, FileAccessType mode, unsigned long flags)
{
    if (&name!=filenameExpected || mode!=FILE_ACCESS_READ || flags!=2 || Opened) abort();
    ++opens; Opened=true; Length=contentSize; Position=0;
}
void CDiskFileWin32::Read(void* target,long size,CASuspendableProcess* process)
{
    if (!Opened || process || size!=Length || Position) abort();
    ++reads; if(size) memcpy(target,content,size); Position+=size;
}
void CDiskFileWin32::Close(){if(Opened) {if(Position!=Length) abort(); ++closes; Opened=false;}}
void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*){abort();}
void CDiskFileWin32::SetPosition(long){abort();}
void CDiskFileWin32::MovePosition(long){abort();}
void CDiskFileWin32::SetLength(long){abort();}
bool CDiskFileWin32::IsOpen() const {abort();return false;}
CWideString CDiskFileWin32::GetPathname() const {abort();return CWideString();}
CAFile* CDiskFileWin32::Clone() const {abort();return 0;}
CFileInformation CDiskFileWin32::GetFileInformation(){abort();return CFileInformation();}
int main()
{
    CWideString path;
    filenameExpected=&path;
    unsigned char data[128];unsigned short expected[65];
    CArray<unsigned short> result;
    for(unsigned n=0;n<56;++n) for(unsigned kind=0;kind<3;++kind) {
        unsigned at=0;
        if(kind) {data[at++]=kind==1?0xff:0xfe;data[at++]=kind==1?0xfe:0xff;}
        for(unsigned i=0;i<n;++i) {
            unsigned short v=(unsigned short)((i*79+n+7)&255);
            if(kind)v=(unsigned short)(v|((i*37 & 255)<<8));
            expected[i]=v;
            if(!kind)data[at++]=(unsigned char)v;
            else if(kind==1){ data[at++]=(unsigned char)v;data[at++]=(unsigned char)(v>>8); }
            else { data[at++]=(unsigned char)(v>>8);data[at++]=(unsigned char)v; }
        }
        content=data;contentSize=at;
        unsigned long count=ReadTextFileIntoArray(path,result);
        if(count!=n || result.size()!=n+1 || result[n]!=0)return 1;
        for(unsigned i=0;i<n;++i) if(result[i]!=expected[i])return 2;
    }
    if(opens!=168 || reads!=168 || closes!=168)return 3;
    printf("009a3460_TEST PASS %u text files\n",opens);return 0;
}

// R54-2 (agent BEH55): engine/CDiskFileWin32.h now declares GetPosition out of line (retail slot 7 = 0x0099ABD0), so this test,
// which emits the CDiskFileWin32 vtable, defines it as the header-inline body it used before (the cached Position).
long CDiskFileWin32::GetPosition() const { return Position; }
