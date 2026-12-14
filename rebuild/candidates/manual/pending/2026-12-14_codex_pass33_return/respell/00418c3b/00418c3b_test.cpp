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
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_CAFILE_SCANNEXTFILE
#define FABLE_RETAIL_CMEMORYFILE_DUMPTOFILE
#include "engine/CMemoryFile.h"
#include "engine/CBinaryFileDataWriter.h"
#include <wchar.h>

long CWideString::NoStrings=0;
struct Probe: CWideString {
    static long live() {return NoStrings;}
};

class CMainGameComponent { public:static void __fastcall GenerateMetFilesFromLugFiles(); };
class CSystemManager { public:unsigned long words[64]; };
CSystemManager GSystemManager;
static unsigned count, current, scans, splits, opened, extracted, written, dumped;
static CMemoryFile* active;
static const wchar_t* text(const CWideString& s)
{
    const wchar_t* const* h=*reinterpret_cast<const wchar_t* const* const*>(&s);
    assert(h && *h);
    return *h;
}
static const wchar_t* names[]={L"Alpha",L"beta_2",L"Z",L"extra.long.name"};
static const wchar_t* filename(unsigned i, const wchar_t* extension)
{
    static wchar_t buf[96];
    wcscpy(buf,L"Data\\Sound\\");
    wcscat(buf,names[i%4]);
    return wcscat(buf,extension);
}
bool __fastcall CAFile::StartFileScan(const CWideString& pattern,CFileScanInfo& info,wchar_t* output)
{
    assert(!wcscmp(text(pattern),L"Data\\Sound\\*.lug") && !scans++);
    info.SearchHandle=73;info.Stopped=false;
    if(!count)return false;
    wcscpy(output,filename(0,L".lug"));
    return true;
}
bool __fastcall CAFile::ScanNextFile(const CWideString& pattern,CFileScanInfo& info,wchar_t* output)
{
    assert(!wcscmp(text(pattern),L"Data\\Sound\\*.lug") && info.SearchHandle==73 && !info.Stopped);
    assert(dumped==current+1);++scans;++current;
    if(current==count)return false;
    wcscpy(output,filename(current,L".lug"));
    return true;
}
void __fastcall CAFile::SplitPath(const CWideString& s,CWideString* drive,CWideString* dir,CWideString* name,CWideString* ext)
{
    assert(!drive && !dir && !wcscmp(text(s),filename(current,L".lug")) && splits++==current);
    *name=CWideString(names[current%4]);
    *ext=CWideString(L".lug");
}
void CMemoryFile::Open(const CWideString& path,FileAccessType access,unsigned long flags)
{
    assert(opened++==current && access==FILE_ACCESS_READ_WRITE_CREATE && flags==2);
    assert(!wcscmp(text(path),filename(current,L".met")));
    Opened=true;Pathname=path;
    AccessType=access;Position=Length=0;
    active=this;
}
void CMemoryFile::Read(void*,long,CASuspendableProcess*){std::abort();}
void CMemoryFile::SetPosition(long){std::abort();}
void CMemoryFile::MovePosition(long){std::abort();}
void CMemoryFile::SetLength(long){std::abort();}
class CFileInformation {};
CFileInformation CAFile::GetFileInformation(){std::abort();}
void CMemoryFile::Write(const void* bytes,long size,CASuspendableProcess* io)
{
    assert(this==active && Opened && !io && written++==current);
    assert(size==4 && *static_cast<const unsigned*>(bytes)==current+17);
    Position=Length=size;
}
void CMemoryFile::DumpToFile()
{
    assert(this==active && Opened && written==current+1 && dumped++==current);
    assert(Length==4 && !wcscmp(text(Pathname),filename(current,L".met")));
}
class SoundProbe {
public:
#define UNUSED(n) virtual void unused##n(){std::abort();}
#define TEN(n) UNUSED(n##0) UNUSED(n##1) UNUSED(n##2) UNUSED(n##3) UNUSED(n##4) UNUSED(n##5) UNUSED(n##6) UNUSED(n##7) UNUSED(n##8) UNUSED(n##9)
    TEN(0) TEN(1) TEN(2) TEN(3) TEN(4) UNUSED(50)
    virtual bool ExtractMetaData(const CWideString& path,CBinaryFileDataWriter* writer)
    {
        assert(extracted++==current && !wcscmp(text(path),filename(current,L".lug")));
        unsigned data=current+17;
        assert(writer->Write(&data,sizeof(data)));
        return (current&1)!=0;
    }
};
int main()
{
    SoundProbe sound;
    GSystemManager.words[0x7c/4]=reinterpret_cast<unsigned long>(&sound);
    for(unsigned i=0;i<2048;++i){
        current=scans=splits=opened=extracted=written=dumped=0;
        count=i%9;
        CMainGameComponent::GenerateMetFilesFromLugFiles();
        assert(scans==count+1 && splits==count && opened==count && extracted==count);
        assert(current==count && written==count && dumped==count && !Probe::live());
    }
    std::puts("00418c3b_TEST PASS 2048 empty and multi-file sound scans, writer calls and complete cleanup");
    return 0;
}
