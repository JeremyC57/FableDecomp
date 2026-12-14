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
inline long CCachedFile::GetLength() const{abort();}
inline void CCachedFile::Write(const void*,long,CASuspendableProcess*){abort();}
inline void CCachedFile::Open(const CWideString&, FileAccessType,unsigned long){abort();}
inline CCharString::CCharString(const char* text,long len):PStringData(0){assert(text && len==-1);}
inline CCharString::CCharString(const CCharString& s):PStringData(s.PStringData){}
inline CCharString::~CCharString(){}
inline CCharString::operator const char*()const{++converted;return msg;}
inline CCharString __fastcall operator+(const CCharString&,const char* text){
    msg=text;return CCharString(text);
}
inline CCharString __fastcall operator+(const CCharString&,const CCharString&){
    msg="missing";return CCharString(msg);
}
static void checkError(const CBBBFileException& e,int type){
    int value;memcpy(&value,&e,4);
    assert(value==type && converted==1);
    if(type==8)assert(!strcmp(msg,"File is not open for writing"));
    else assert(type==10 && !strcmp(msg,"missing"));
}
int main() {
    CCharString text("test");
    CCharString copy(text);
    const char* c=copy;
    assert(c==msg);
    require<CCharString (__fastcall*)(const CCharString&, const char*)>(&operator+);
    require<CCharString (__fastcall*)(const CCharString&,const CCharString&)>(&operator+);
    for(int i=0;i<1024;++i){
        CCachedFile f(i);
        CAFile& file=f;
        CWideString input; unsigned long tag=0;
        if(i&2)tag=reinterpret_cast<unsigned long>(&i);
        memcpy(&input,&tag,4); f.Pathname=input;
        CWideString witness(input);
        assert(!memcmp(&witness,&input,4));
        converted=0;
        try { file.SetLength(i-512);abort(); }
        catch(const CBBBFileException& e){checkError(e,8);}
    }
    printf("00a5b190_TEST PASS 1024 cases\n");
    return 0;
}
