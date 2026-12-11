#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#define FABLE_RETAIL_CTHINGTRACKNODE_CTOR
#define FABLE_RETAIL_CTHING_SETCURRENTTHINGMANAGER
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SAVE
#define FABLE_RETAIL_CTHING_PEEKTHINGMANAGER
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_SAVE_CALLED
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_SAVE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingTrackNode.h"
#include "engine/CThingManager.h"
#else
#include "00837570.cpp"
#endif
template<> void CBasicString<char>::SetString(const char* text, unsigned long length)
{
    PData=new char[length+1];
    memcpy(PData,text,length);
    PData[length]=0;
    StringLength=length;
    DataLength=length+1;
}
const char CCharString::NullChar=0;
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* value,long length)
    : PStringData(value && *value ? new CCharStringData(value, length<0 ? strlen(value) : length) : 0) {}
CCharString::CCharString(const CCharString& source)
    : PStringData(source.PStringData ? new CCharStringData(source.GetAsCharArray(),source.GetLength()) : 0) {}
CCharString::~CCharString()
{
    if (PStringData) {
        delete[] PStringData->Data.PeekData();
        delete PStringData;
    }
}
const CCharString& CCharString::operator=(const CCharString& source)
{
    CCharString temporary(source);
    CCharStringData* previous=PStringData;
    PStringData=temporary.PStringData;
    temporary.PStringData=previous;
    return *this;
}
CCharString FABLE_FASTCALL operator+(const char* left,const CCharString& right)
{
    const size_t left_length=strlen(left);
    char* buf=new char[left_length+right.GetLength()+1];
    memcpy(buf,left,left_length);
    strcpy(buf+left_length,right.GetAsCharArray());
    CCharString result(buf,-1);
    delete[] buf;
    return result;
}


CCharString FABLE_FASTCALL operator+(const CCharString& left,const char* right)
{
    return left.GetAsCharArray()+CCharString(right,-1);
}

const CCharString& CCharString::operator+=(const CCharString& rhs)
{
    return *this=GetAsCharArray()+rhs;
}

CCharString FABLE_FASTCALL GFUHUGEToCharString(unsigned __int64 value)
{
    char buffer[32];
    sprintf(buffer,"%I64u",value);
    return CCharString(buffer,-1);
}

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
void CThingGameObject::OnHit(CHitParameters&) { abort(); }
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) { abort(); }
void CThingPhysical::Save(CCharString& value) { value+=CCharString("base\r\n",-1); }
bool CThingTrackNode::ConstructFromLevelScript(const char*) { abort(); return false; }

class CMainGameComponent {};
class CGameDefinitionManager {};
class CPlayerManager {};
class CWorld {};
class CWorldMap {};
class CNavigatorManager {};
static CWorldMap testMap;
CClassFactory::CClassFactory(unsigned char) {}
CClassFactory::~CClassFactory() {}
void CClassFactory::AddNewClassType(const CClassTypeInit&) { abort(); }
void CClassFactory::OnCreateClass(CClass&) { abort(); }
void CClassFactory::OnDeleteClass(CClass&) { abort(); }
void CThingManager::OnCreateClass(CClass&) { abort(); }
void CThingManager::OnDeleteClass(CClass&) { abort(); }
CThingManager::CThingManager(const CMainGameComponent& component,const CGameDefinitionManager& defs,
    CWorld& world,CPlayerManager& player,CNavigatorManager& navigation,unsigned long* seed,
    unsigned long,unsigned long,unsigned long)
    : CClassFactory(0), Component(component), DefinitionManager(defs), World(world), WorldMap(testMap),
      WorldSeed(seed), PlayerManager(player), NavigationManager(navigation) {}
CThingManager::~CThingManager() {}
CThingManager* CThing::PCurrentThingManager=0;
void __fastcall CThing::SetCurrentThingManager(CThingManager& manager) { PCurrentThingManager=&manager; }

static unsigned state,remaps;
static unsigned __int64 nextUID;
static CThingTrackNode *previousNode,*nextNode;
static CThingManager* expectedManager;
bool CThing::IsLevelLess() const { return (state&32)!=0; }
unsigned __int64 CThingManager::RemapUIDForSerialisation(bool writing,bool levelLess,unsigned long map,unsigned __int64 uid) const
{
    if(this!=expectedManager || !writing || levelLess!=((state&32)!=0) || map!=13) abort();
    ++remaps;
    return uid+1130;
}
CThingTrackNode::CThingTrackNode()
    : NextNode(nextNode),PreviousNode(previousNode),NextNodeUID(0),PreviousNodeUID(0),
      TrackName((state&16) ? "Bowerstone track" : "",-1),IsStart((state&4)!=0),IsEnd((state&8)!=0)
{
    UniqueID=nextUID;
    CurrentMapNumber=13;

}

int main()
{
    CMainGameComponent component;
    CGameDefinitionManager defs;
    CWorld world;
    CPlayerManager player;
    CNavigatorManager navigation;
    unsigned long seed=0;
    CThingManager manager(component,defs,world,player,navigation,&seed,0,0,0);
    expectedManager=&manager;
    CThing::SetCurrentThingManager(manager);
    nextUID=0x100000007ui64;
    CThingTrackNode previous;
    nextUID=12;
    CThingTrackNode next;
    for(state=0;state<64;++state) {
        previousNode=(state&1) ? &previous : 0;
        nextNode=(state&2) ? &next : 0;
        CThingTrackNode subject;
        CCharString actual("existing;\r\n",-1);
        remaps=0;
        subject.Save(actual);
        char expected[256];
        sprintf(expected,"existing;\r\nbase\r\nLinkedToUID1 %s;\r\nLinkedToUID2 %s;\r\nStart %s;\r\nEnd %s;\r\nScriptName %s;\r\n",
            (state&1)?"4294968433":"0",(state&2)?"1142":"0",
            (state&4)?"TRUE":"FALSE",(state&8)?"TRUE":"FALSE",(state&16)?"Bowerstone track":"NULL");
        if(strcmp(expected,actual.GetAsCharArray()) || remaps!=unsigned(!!(state&1)+!!(state&2))) return 1;
    }
    puts("00837570_TEST PASS");
    return 0;
}
