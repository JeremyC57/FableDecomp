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
inline CCachedFile::CCachedFile(long n):Position(n),Opened(false),BufferValid(false){}
inline long CCachedFile::GetPosition() const{abort();}
inline CWideString CCachedFile::GetPathname() const{abort();}
inline void CCachedFile::Write(const void*,long,CASuspendableProcess*){abort();}
inline void CCachedFile::SetLength(long){abort();}
inline void CCachedFile::Open(const CWideString&, FileAccessType,unsigned long){abort();}
inline CDiskFileWin32::CDiskFileWin32(const CWideString&,FileAccessType a,unsigned long f)
    :AccessType(a), Position(0), Length(f), Opened(true) {diskFlags=f;diskAccess=a;}
inline void CDiskFileWin32::Close(){++diskClosed;}
inline void CDiskFileWin32::Open(const CWideString&, FileAccessType,unsigned long){abort();}
inline void CDiskFileWin32::Read(void*,long,CASuspendableProcess*){abort();}
inline void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*){abort();}
inline void CDiskFileWin32::SetPosition(long){abort();}
inline void CDiskFileWin32::MovePosition(long){abort();}
inline long CDiskFileWin32::GetPosition()const{return Position;}
inline void CDiskFileWin32::SetLength(long){abort();}
inline bool CDiskFileWin32::IsOpen()const{return Opened;}
inline CWideString CDiskFileWin32::GetPathname()const{abort();}
inline CFileInformation CDiskFileWin32::GetFileInformation(){abort();}
inline CAFile* CDiskFileWin32::Clone() const{++cloned;return diskClone;}
inline CWideString __fastcall CAFile::ConvertPathToFullPath(const CWideString& path){return path;}
inline bool __fastcall CAFile::PathExists(const CWideString&){return exists;}
inline CCharString CWideString::ToCharString() const{return CCharString("fixture");}
template<> inline void CCountedPointer<CAFile>::Reset(CAFile* file){assert(!Info);Data=file;}
int main() {
    for(int i=0;i<1024;++i){
        CCachedFile f(i);
        CAFile& file=f;
        CWideString input; unsigned long tag=0;
        if(i&2)tag=reinterpret_cast<unsigned long>(&i);
        memcpy(&input,&tag,4); f.Pathname=input;
        CWideString witness(input);
        assert(!memcmp(&witness,&input,4));
        CDiskFileWin32 disk(input,FILE_ACCESS_READ,i*31);
        converted=0;
        f.PDiskFile.Data=i%2?&disk:0;
        assert(file.GetLength()==(i%2?long(i*31):0));
    }
    printf("00a5b200_TEST PASS 1024 cases\n");
    return 0;
}
