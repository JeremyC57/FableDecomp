// 0044c6c2 CGameDefinitionManager::CGameDefinitionManager
// Flags:
// Leaf: ??0CGameDefinitionManager@@QAE@XZ
#pragma optimize("s",on)
#include "rebuild_abi.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
#define CDefinitionManager CDefinitionManagerFields
#include "engine/CDefinitionManager.h"
#undef CDefinitionManager
#define CResourceList CResourceListFields
#include "engine/CResourceList.h"
#undef CResourceList
// Layout: RTTI CResourceList : CFailedAllocationHandler. Native list size3c.
class CFailedAllocationHandler {public:virtual ~CFailedAllocationHandler();virtual bool HandleFailedAllocation(unsigned long)=0;};
class CResourceList:public CFailedAllocationHandler {
public:
 virtual ~CResourceList();
 virtual bool HandleFailedAllocation(unsigned long);
 void SetMaximumMemory(unsigned long);
private:
 CResource Head;
 unsigned long ResourceCount;
 long AllocatedMemory,MaximumMemory;
 unsigned long CurrentFrame,DebugStatsFrame,UnloadDelay,UnloadedThisFrame;
};
class CCharString;
class CWideStringData;
class CWideString {
 CWideStringData* PStringData;
public:CWideString(const unsigned short*);~CWideString();
};
// Layout: original resource-list base3c, unread manager data throughcf, extentd0.
class CDefinitionManager:public CResourceList {
 unsigned char unreadManagerState[sizeof(CDefinitionManagerFields)-sizeof(CResourceList)];
public:
 CDefinitionManager(const CWideString&,void(__fastcall*)(const CCharString&));
 CDefinitionManager(const CDefinitionManager&);   // for the scaffold below: declared only, so this object holds no copy of the base classes
 virtual ~CDefinitionManager();
 virtual void InitAndCompile();
};
class CGlobalDef;class CEngineDef;class CEnvironmentDef;class CHeroStatsDef;
// Layout: InitAndCompile stores GLOBAL/ENGINE/ENVIRONMENT/HERO_STATS definitions
// into d0/d4/d8/dc. Original GetDef template donor order proves their const types.
// Member spellings do not survive either PDB; the four names are descriptive, as in engine/CGameDefinitionManager.h.
// The destructor is the compiler's own: 0x00450BFF stores no class table. This object writes it (0x00450BFF) and the deleting destructor 0x00450BE3.
class CGameDefinitionManager:public CDefinitionManager {
 CDefPointer<const CGlobalDef> PGlobalDef;
 CDefPointer<const CEngineDef> PEngineDef;
 CDefPointer<const CEnvironmentDef> PEnvironmentDef;
 CDefPointer<const CHeroStatsDef> PHeroStatsDef;
protected:static void __fastcall ErrorCallback(const CCharString&);
public:
 CGameDefinitionManager();
 virtual void InitAndCompile();
};
namespace {
// The first user of the class table. It has no frame pointer, so the compiler writes the deleting destructor 0x00450BE3 as in Fable.exe.
void* FirstUse(const CGameDefinitionManager& other){return new CGameDefinitionManager(other);}   // Fidelity: scaffolding, not retail; makes the compiler write the class table and the functions in it
}
#pragma optimize("y",off)
CGameDefinitionManager::CGameDefinitionManager():CDefinitionManager(L"game.bin",ErrorCallback){SetMaximumMemory(0x80000);}
FABLE_STATIC_ASSERT(sizeof(CResourceList)==sizeof(CResourceListFields));
FABLE_STATIC_ASSERT(sizeof(CDefinitionManager)==0xd0);
FABLE_STATIC_ASSERT(sizeof(CGameDefinitionManager)==0xe0);