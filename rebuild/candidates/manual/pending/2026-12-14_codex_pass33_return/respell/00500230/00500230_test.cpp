#define FABLE_RETAIL_MEMFILE_DEFAULT_PASS33
#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_MEMORY_FILE_LIFETIME_PASS33
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CNAVIGATORMANAGER_ADDNAVIGATIONMAP_PROCESSREF   // NF173 q4785: AddNavigationMap takes the process by reference (Ego_r.pdb / FableWin.pdb)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_READVAR_DECL
#define FABLE_RETAIL_CMEMORYFILE
#define FABLE_RETAIL_CMEMORYFILE_OPENFROMFILE
#define FABLE_RETAIL_CNAVIGATORMANAGER_LEVELMAPS
#define FABLE_RETAIL_CFILEFORMATBRUSH
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_NAVIGATORMANAGER
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CWORLDMAP_CREATENAVMAP
#define FABLE_RETAIL_CWORLDMAP_NAVIGATIONSECTION
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/C2DBoxI.h"
#include "engine/CAFile.h"
#include "engine/CMemoryFile.h"
#include "engine/CFileFormatBrush.h"
#include "engine/CNavigatorManager.h"
#include "engine/CMapInfo.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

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
void CMemoryFile::SetPosition(long n){Position=n;}
void CMemoryFile::MovePosition(long){std::abort();}
void CMemoryFile::SetLength(long){std::abort();}
class CFileInformation {};
CFileInformation CAFile::GetFileInformation(){std::abort();}

class CASuspendableProcess {};
static unsigned scans,sectionsSeen,added,removed,strings;
static CMemoryFile* input;
static CASuspendableProcess* process;
static const void* expectedArea;
CCharString::CCharString(const char* text,long length) : PStringData(0) {assert(text && length==-1);++strings;}
CCharString::CCharString(const CCharString&) : PStringData(0) {++strings;}
CCharString::~CCharString() {assert(strings);--strings;}
template<> void CReplaceSerialise<CFileFormatLevel,COldFileFormatLevel3>::ReadFromFile(CAFile& f,CASuspendableProcess* p){
    assert(&f==input && p==process && !f.GetPosition() && !scans++);
    CFileFormatLevel* level=static_cast<CFileFormatLevel*>(this);
    level->NavigationSectionsOffset=(sample&1)?31:0;
    level->NavigationDataOffset=(sample&2)?95:0;
}
template<> void CAFile::ReadVar<int>(int& end,CASuspendableProcess* p){
    assert(this==input && p==process && GetPosition()==31);
    SetPosition(35);end=93;
}
void CMemoryFile::OpenFromFile(CAFile& original,long bytes,CASuspendableProcess* p){
    assert(&original==input && bytes==58 && p==process && !Opened);
    Opened=true;Length=bytes;Position=0;
}
std::pair<CCharString,long> CWorldMap::GetNavigationSectionOffsetInFile(CAFile& f,const std::set<CCharString>&) const{
    assert(!sectionsSeen++ && f.IsOpen() && f.GetLength()==58);
    return std::pair<CCharString,long>(CCharString("section"),sample&4?129:-1);
}
bool CNavigatorManager::IsNavigationMapLoadedWithSectionName(long n,const CCharString&) const{assert(!n && (sample&5)==5);return (sample&8)!=0;}
bool CNavigatorManager::IsNavigationMapLoaded(long n)const{assert(!n);return (sample&16)!=0;}
void CNavigatorManager::RemoveNavigationMap(long n){assert(!n && !removed++ && (sample&16));}
void CNavigatorManager::AddNavigationMap(long n,const C2DBoxI& a,const CCharString&,CAFile& f,CASuspendableProcess& p){
    assert(!n && &a==expectedArea && &f==input && &p==process && !added++);
    assert(f.GetPosition()==(sample&1?129:95) && strings);
}
static void navcase(){
    CMemoryFile file;
    input=&file;
    CASuspendableProcess proc;
    process=&proc;
    long map[sizeof(CWorldMap)/4+1]={0}, world[sizeof(CWorld)/4+1]={0};
    long info[sizeof(CMapInfo)/4+1]={0}, manager[4]={0}, sections[4]={0};
    map[2]=reinterpret_cast<long>(world);
    world[18]=reinterpret_cast<long>(manager);
    map[8]=reinterpret_cast<long>(info);
    expectedArea=&reinterpret_cast<CMapInfo*>(info)->Area;
    scans=sectionsSeen=added=removed=strings=0;
    reinterpret_cast<CWorldMap*>(map)->CreateNavMap(0,*reinterpret_cast<std::set<CCharString>*>(sections),file,proc);
    bool add=(sample&1)?((sample&12)==4):((sample&18)==2);
    assert(scans==1 && sectionsSeen==(sample&1) && !strings);
    assert(added==unsigned(add) && removed==unsigned(add && (sample&17)==17));
}
int main()
{
    assert(sizeof(View)==sizeof(CMemoryFile));
    for(sample=0;sample<8192;++sample){
        navcase();
        assert(!Probe::live());
        {
            CMemoryFile blank;
            View& view=*reinterpret_cast<View*>(&blank);
            assert(!blank.IsOpen() && !view.opened && view.vt);
            assert(!view.first && !view.last && !view.limit && !view.pathname);
            assert(Probe::live()==1);
        }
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
        delete copy;
        assert(Probe::live()==2);
        if(sample&2)file->CMemoryFile::~CMemoryFile();
        else file->~CMemoryFile();
        assert(Probe::live()==1 && !a.opened && a.last==a.first);
        ::operator delete(file);
    }
    assert(!Probe::live());
    std::puts("00500230_TEST PASS 8192 navigation and memory file construction, cloning, close and deletion cases");
    return 0;
}
