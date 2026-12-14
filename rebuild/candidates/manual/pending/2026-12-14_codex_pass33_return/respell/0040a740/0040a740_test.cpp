#define FABLE_RETAIL_PROFILE_SAVE_PASS33
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILENAME_MEMBER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETPROFILEDIR
#define FABLE_RETAIL_CMEMORYFILE_DUMPTOFILE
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
#include "engine/CMemoryFile.h"
#include "engine/CUserProfileManager.h"

long CWideString::NoStrings=0;
struct Probe: CWideString {
    static long live() {return NoStrings;}
};
static unsigned sample, dirs, compares, opens, saves, dumps;
static const CWideString* current;
static const CAFile* opened;
CWideString CUserProfileManager::GetProfileDir(const CWideString& name,bool create){
    assert(!dirs++ && create && &name==&ProfileName);
    return CWideString();
}
bool CWideString::operator!=(const wchar_t* text)const{
    assert(dirs && !compares++ && !*text);
    current=this;
    return (sample&2)!=0;
}
void CMemoryFile::Open(const CWideString& path, FileAccessType access, unsigned long flags){
    assert(!opens++ && &path==current && flags==2 && access==FILE_ACCESS_CREATE);
    opened=this;Opened=(sample&4)!=0;
}
void CUserProfileManager::SaveGameState(CAFile& file){
    assert(&file==opened && file.IsOpen() && !saves++);
}
void CMemoryFile::DumpToFile(){
    assert(this==opened && Opened && saves && !dumps++);
}
void CMemoryFile::Read(void*,long,CASuspendableProcess*){std::abort();}
void CMemoryFile::Write(const void*,long,CASuspendableProcess*){std::abort();}
void CMemoryFile::SetPosition(long){std::abort();}
void CMemoryFile::MovePosition(long){std::abort();}
void CMemoryFile::SetLength(long){std::abort();}
class CFileInformation {};
CFileInformation CAFile::GetFileInformation(){std::abort();}
int main(){
    for(sample=0;sample<8192;++sample){
        assert(!Probe::live());
        CUserProfileManager profile;
        profile.UseNewProfileValues=(sample&1)!=0;
        dirs=compares=opens=saves=dumps=0;
        profile.Save();
        assert(Probe::live()==1 && dirs==unsigned(!(sample&1)) && compares==dirs);
        assert(opens==unsigned((sample&3)==2) && saves==unsigned((sample&7)==6) && dumps==saves);
    }
    assert(!Probe::live());
    std::puts("0040a740_TEST PASS 8192 profile save branch and lifetime cases");
    return 0;
}
