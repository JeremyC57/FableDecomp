#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CCachedFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CFileInformation.h"
#include "engine/CBBBFileException.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

namespace {
int closed,converted,cloned,diskClosed;
bool exists;
unsigned long diskFlags;
FileAccessType diskAccess;
CAFile* diskClone;
const char* msg;
template<class T> void require(T f){assert(f!=0);}
}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CAFile::~CAFile() {}
inline bool CAFile::IsIOFinished() const{return true;}
inline long CAFile::GetAlignment() const{return 1;}
inline CFileInformation CAFile::GetFileInformation(){abort();}
inline CWideString::CWideString():PStringData(0){}
inline CWideString::CWideString(const CWideString& text):PStringData(text.PStringData){}
inline CWideString::~CWideString(){}
inline const CWideString& CWideString::operator=(const CWideString& rhs){PStringData=rhs.PStringData;return *this;}
inline void CCachedFile::Close(){++closed;}
inline void CCachedFile::Read(void*,long,CASuspendableProcess*){abort();}
inline void CCachedFile::SetPosition(long){abort();}
inline void CCachedFile::MovePosition(long){abort();}
inline bool CCachedFile::IsOpen()const{return Opened;}
inline CAFile* CCachedFile::Clone()const{abort();}
inline long CCachedFile::GetPosition() const{abort();}
inline CWideString CCachedFile::GetPathname() const{abort();}
inline long CCachedFile::GetLength() const{abort();}
inline void CCachedFile::Write(const void*,long,CASuspendableProcess*){abort();}
inline void CCachedFile::SetLength(long){abort();}
inline void CCachedFile::Open(const CWideString&, FileAccessType,unsigned long){abort();}
int main() {
    struct BaseProbe : CBaseClassNonCopyable {} base;
    for(int i=0;i<1024;++i){
        CCachedFile f(i);
        CAFile& file=f;
        CWideString input; unsigned long tag=0;
        if(i&2)tag=reinterpret_cast<unsigned long>(&i);
        memcpy(&input,&tag,4); f.Pathname=input;
        CWideString witness(input);
        assert(!memcmp(&witness,&input,4));
        converted=0;
        assert(!f.BufferStartPosition && !f.Opened && !f.BufferValid && !f.PDiskFile.Get());
        assert(f.DataBuffer.size()==i);
        for(int j=0;j<i;++j)assert(!f.DataBuffer[j]);
    }
    printf("00a5b590_TEST PASS 1024 cases\n");
    return 0;
}
