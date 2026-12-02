// Exercise the native player-interface constructor with its shared 32-bit types.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CGAMEEVENT_DEFAULT_CONSTRUCTOR_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGlobalDef.h"
#include "engine/CGameDefinitionManager.h"


#include "engine/CPlayerManager.h"
#include "engine/CFontBank.h"

static void expect(bool value){if (!value) std::abort();}
template<class T> union TestStorage {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T& ref(){return *reinterpret_cast<T*>(bytes);}
};
static TestStorage<CMainGameComponent> mainStorage;
static TestStorage<CPlayerManager> playerStorage;
static TestStorage<CGlobalDef> globalStorage;
static TestStorage<CGameDefinitionManager> definitions;
static TestStorage<CGamePlayerInterface> inputStorage;
static int schemes,clears,reads;
static long expected;
bool GOnlyBuildStaticMaps;
CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CBaseClassNonCopyable::CBaseClassNonCopyable(){}
CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
CInputProcessManager::CInputProcessManager(){}
CInputProcessManager::~CInputProcessManager(){}
CGamePlayerInterface::~CGamePlayerInterface(){}
bool CGamePlayerInterface::GetGameEvent(CGameEvent&) const{return false;}
void CGamePlayerInterface::SetControlScheme(long scheme){
    expect(this==&inputStorage.ref() && scheme==expected);++schemes;
}
void CProcessedInput::Clear(){
    expect(reinterpret_cast<unsigned char*>(this)==inputStorage.bytes+0x7e0);++clears;
}
const CGameDefinitionManager& CMainGameComponent::PeekDefinitionManager() const {
    expect(this==&mainStorage.ref());++reads;return definitions.ref();
}
CWideString::~CWideString(){}
static unsigned long word(const unsigned char* bytes,unsigned off){
    unsigned long v;std::memcpy(&v,bytes+off,sizeof(v));return v;
}
int main(){
    CGlobalDef* g=&globalStorage.ref();std::memcpy(definitions.bytes+0xd0,&g,sizeof(g));
    for(int n=0;n<64;++n){
        GOnlyBuildStaticMaps=(n&1)!=0;expected=n*173-911;g->ControlSchemePC=expected;
        std::memset(inputStorage.bytes,0xa5,sizeof(inputStorage.bytes));
        schemes=reads=clears=0;
        new(inputStorage.bytes) CGamePlayerInterface(mainStorage.ref(),playerStorage.ref());
        expect(clears==1 && reads==!GOnlyBuildStaticMaps && schemes==!GOnlyBuildStaticMaps);
        expect(word(inputStorage.bytes,0x6f8)==reinterpret_cast<unsigned long>(&mainStorage.ref()));
        expect(word(inputStorage.bytes,0x6fc)==reinterpret_cast<unsigned long>(&playerStorage.ref()));
        expect(!inputStorage.bytes[0x700]&&!inputStorage.bytes[0x701]&&!inputStorage.bytes[0x720]);
        expect(!inputStorage.bytes[0x79c]&&!inputStorage.bytes[0x894]);
        expect(!word(inputStorage.bytes,0x7a4)&&!word(inputStorage.bytes,0x7dc)&&!word(inputStorage.bytes,0x890));
        inputStorage.ref().~CGamePlayerInterface();
    }
    std::puts("004473a0_TEST PASS");return 0;
}
// Native virtual tables require the unused file and resource operations. Any
// unexpected call through those services fails the fixture immediately.
#include "engine/CFileInformation.h"
CLinkedList<CAInputProcess>::CLinkedList(){}
CWideString::CWideString(){}
CFailedAllocationHandler::~CFailedAllocationHandler(){}
CResourceList::~CResourceList(){}
bool CResourceList::HandleFailedAllocation(unsigned long){std::abort();return false;}


CSavedInputEvent::~CSavedInputEvent(){}
CResource::CResource(){}
CResource::~CResource(){}
bool CResource::UnloadResource(){std::abort();return false;}
unsigned long CResource::GetUnloadableMemory() const{std::abort();return 0;}
bool CResource::IsResourceLoaded() const{std::abort();return false;}
void CResource::OnResourceLoaded(){std::abort();}
bool CResource::CanAbortResourceLoad(long) const{std::abort();return false;}
void CResource::OnResourceLoadAborted(){std::abort();}
unsigned long CResource::GetDebugMemoryInUse() const{std::abort();return 0;}
void CResource::ResetDebugMemoryInUse(){std::abort();}
CAFile::~CAFile(){}
long CDiskFileWin32::GetPosition() const{std::abort();return 0;}
bool CAFile::IsIOFinished() const{std::abort();return false;}
long CAFile::GetAlignment() const{std::abort();return 0;}
CFileInformation CAFile::GetFileInformation(){std::abort();return CFileInformation();}
void CDiskFileWin32::Open(const CWideString&,FileAccessType,unsigned long){std::abort();}
void CDiskFileWin32::Close(){}
void CDiskFileWin32::Read(void*,long,CASuspendableProcess*){std::abort();}
void CDiskFileWin32::Write(const void*,long,CASuspendableProcess*){std::abort();}
void CDiskFileWin32::SetPosition(long){std::abort();}
void CDiskFileWin32::MovePosition(long){std::abort();}
void CDiskFileWin32::SetLength(long){std::abort();}
bool CDiskFileWin32::IsOpen() const{std::abort();return false;}
CWideString CDiskFileWin32::GetPathname() const{std::abort();return CWideString();}
CFileInformation CDiskFileWin32::GetFileInformation(){std::abort();return CFileInformation();}
CAFile* CDiskFileWin32::Clone() const{std::abort();return 0;}
CInputEvent::CInputEvent(){}
CInputEvent::~CInputEvent(){}
void CIVCountedPointeeBase::Delete() const{std::abort();}
