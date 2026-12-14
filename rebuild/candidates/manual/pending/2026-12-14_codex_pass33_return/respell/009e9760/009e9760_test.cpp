#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_MEMORY_FILE_LIFETIME_PASS33
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_MEMFILE_COPY_PASS33
struct CopyTest;
#define private private: friend struct ::CopyTest; private
#include "engine/CMemoryFile.h"
#undef private
struct CopyTest {
    static void Apply(CMemoryFile& dest,const CMemoryFile& source){dest.Copy(source);}
};

long CWideString::NoStrings=0;
struct Probe: CWideString {
    static long live() {return NoStrings;}
};
static unsigned sample, opens;
static const CWideString* given;
struct View {
    void* vt;FileAccessType access;long pos,length;
    unsigned char *first,*last,*limit;
    bool opened;
    void* pathname;
};
void CMemoryFile::Open(const CWideString& path, FileAccessType access, unsigned long flags)
{
    View& v=*reinterpret_cast<View*>(this);
    assert(!v.first && !v.last && !v.limit && !v.pathname && flags==sample);
    assert(access==FILE_ACCESS_READ_WRITE && &path==given && !opens++);
    v.access=access;
    v.length=sample%43;
    v.pos=v.length?sample%v.length:0;
    v.opened=(sample&1)!=0;
    if(v.length){
        v.first=static_cast<unsigned char*>(std::malloc(v.length));
        v.last=v.limit=v.first+v.length;
        for(long i=0;i<v.length;++i)v.first[i]=static_cast<unsigned char>(i*7+sample);
    }
}
void CMemoryFile::Read(void*,long,CASuspendableProcess*){std::abort();}
void CMemoryFile::Write(const void*,long,CASuspendableProcess*){std::abort();}
void CMemoryFile::SetPosition(long){std::abort();}
void CMemoryFile::MovePosition(long){std::abort();}
void CMemoryFile::SetLength(long){std::abort();}
class CFileInformation {};
CFileInformation CAFile::GetFileInformation(){std::abort();}
int main()
{
    assert(sizeof(View)==sizeof(CMemoryFile));
    for(sample=0;sample<8192;++sample){
        assert(!Probe::live());
        CWideString path;
        given=&path;opens=0;
        CMemoryFile* file=new CMemoryFile(path,FILE_ACCESS_READ_WRITE,sample);
        View& a=*reinterpret_cast<View*>(file);
        assert(opens==1 && Probe::live()==2 && a.length==long(sample%43));
        CAFile* copy=file->Clone();
        View& b=*reinterpret_cast<View*>(copy);
        assert(opens==1 && Probe::live()==3);
        assert(copy->GetPosition()==file->GetPosition() && copy->GetLength()==file->GetLength());
        assert(copy->IsOpen()==file->IsOpen() && copy->IsIOFinished() && copy->GetAlignment()==1);
        assert(a.vt==b.vt && b.access==a.access && b.length==a.length && b.pos==a.pos);
        if(a.length){
            assert(b.first && b.first!=a.first && b.last-b.first==a.length);
            assert(!std::memcmp(a.first,b.first,a.length));
        } else assert(!b.first && !b.last);
        {
            CWideString name=copy->GetPathname();
            assert(Probe::live()==4);
        }
        copy->Close();
        assert(!b.opened && b.first==b.last);
        b.access=FILE_ACCESS_NULL;b.pos=-2;b.length=-1;
        CopyTest::Apply(*static_cast<CMemoryFile*>(copy),*file);
        assert(a.opened==b.opened && b.access==a.access && a.pos==b.pos && a.length==b.length);
        if(a.length) {
            assert(b.last-b.first==a.length && !std::memcmp(a.first,b.first,a.length));
        }else assert(b.first==b.last);
        delete copy;
        assert(Probe::live()==2);
        if(sample&2)file->CMemoryFile::~CMemoryFile();
        else file->~CMemoryFile();
        assert(Probe::live()==1 && !a.opened && a.last==a.first);
        ::operator delete(file);
    }
    assert(!Probe::live());
    std::puts("009e9760_TEST PASS 8192 memory file construction, cloning, close and deletion cases");
    return 0;
}
