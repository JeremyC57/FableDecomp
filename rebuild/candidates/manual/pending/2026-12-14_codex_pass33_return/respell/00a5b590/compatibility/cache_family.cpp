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
    CCharString text("test");
    CCharString copy(text);
    const char* c=copy;
    assert(c==msg);
    require<CCharString (__fastcall*)(const CCharString&, const char*)>(&operator+);
    require<CCharString (__fastcall*)(const CCharString&,const CCharString&)>(&operator+);
    require(&CWideString::ToCharString);
    require(&CAFile::PathExists);require(&CAFile::ConvertPathToFullPath);
    require(&CCountedPointer<CAFile>::Reset);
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
        assert(!f.BufferStartPosition && !f.Opened && !f.BufferValid && !f.PDiskFile.Get());
        assert(f.DataBuffer.size()==i);
        for(int j=0;j<i;++j)assert(!f.DataBuffer[j]);
        converted=0;
        f.Position=(long)(i*2654435761UL);
        assert(file.GetPosition()==f.Position);
        converted=0;
        CWideString value=file.GetPathname();
        assert(!memcmp(&value,&f.Pathname,4));
        converted=0;
        f.PDiskFile.Data=i%2?&disk:0;
        assert(file.GetLength()==(i%2?long(i*31):0));
        converted=0;
        try { file.Write(&i,i,0);abort(); }
        catch(const CBBBFileException& e){checkError(e,8);}
        converted=0;
        try { file.SetLength(i-512);abort(); }
        catch(const CBBBFileException& e){checkError(e,8);}
        converted=0;
        f.Position=-13;f.BufferValid=true;f.Opened=false;
        exists=(i%3)!=0;diskClone=i%2?&disk:0;cloned=diskClosed=0;
        try {
            file.Open(input,FileAccessType(i%5),i+91);
            assert(exists && cloned==1 && diskClosed==1);
            assert(diskFlags==i+91 && diskAccess==FileAccessType(i%5));
            assert(!f.BufferValid && f.Opened && !f.Position && f.PDiskFile.Get()==diskClone);
            assert(!memcmp(&input,&f.Pathname,4));
        } catch(const CBBBFileException& e) {
            assert(!exists && !cloned && !diskClosed && f.Position==-13 && f.BufferValid && !f.Opened);
            checkError(e,10);
        }
        converted=0;
        int before=closed;
        CAFile* heap=new CCachedFile(i);
        delete heap;
        assert(closed==before+1);
    }
    printf("00a5b590_TEST PASS 1024 cases\n");
    return 0;
}
