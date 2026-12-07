// Owner 0x00523CF0 gained thing_manager.obj's RuntimeSaveEntities / SaveThingsOnLevelReadyForUnloading / OnLevelsUnload / OnLevelUnload
// (agent BEH53, 2026-12-07); this test does not run them, so their outside callees link to never-called stand-ins.
extern "C" void __cdecl beh53_not_called() {}
extern "C" unsigned char beh53_unused_data[8] = {0};
#pragma comment(linker,"/alternatename:?IsLevelPersistent@CThing@@QBE_NXZ=_beh53_not_called")
#pragma comment(linker,"/alternatename:?Kill@CThing@@QAEX_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?OnDeactivateEntity@CQuestManager@@QAEXAAVCThing@@_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?SetLevelPersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z=_beh53_not_called")
#pragma comment(linker,"/alternatename:?UpdateDeaths@CThingManager@@QAEXXZ=_beh53_not_called")
#pragma comment(linker,"/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_beh53_unused_data")
#pragma comment(linker,"/alternatename:?g_bRuntimeSaveBinary@@3_NA=_beh53_unused_data")
#define FABLE_RETAIL_CTHINGMANAGER_SAVE_SCRIPT
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_RESERVE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_CLASSLIST
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_SAVE
#define FABLE_RETAIL_CTHING_GETSERIALISATIONSECTIONNAME
#define FABLE_RETAIL_CTHING_SAVEBINARY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_ONHIT_TEST_ACCESS
#include "engine/CThingManager.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryItem.h"
#include "engine/fable_script_text.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class COnHitFixture {
public:
    static void Initialise(CThing& thing, short map, CTCBase* inventory)
    {
        thing.CurrentMapNumber = map;
        new (&thing.SerialisationSectionName) CCharString("World");
        new (&thing.Components) Map;
        if (inventory) {
            thing.Components.push_back(std::pair<ETCInterfaceType, CTCBase*>(TCI_INVENTORY_ITEM, inventory));
            thing.UsingComponents[TCI_INVENTORY_ITEM] = true;
        }
    }
    static void PlaceInLimbo(CThing& thing) { thing.InLimbo = true; }
    static void RemoveInventoryFlag(CThing& thing) { thing.UsingComponents[TCI_INVENTORY_ITEM] = false; }
    static void Clear(CThing& thing)
    {
        thing.SerialisationSectionName.~CCharString();
        thing.Components.~Map();
    }
private:
    typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > Map;
};

namespace {
template<class T> union Storage {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T& Get() { return *reinterpret_cast<T*>(bytes); }
};
enum { Count = 8, Hero = Count };
struct Record {
    bool serialisable, forced, persisted, levelless;
    const CThing* owner;
};
Storage<CThing> things[Count];
Storage<CTCInventoryItem> items[Count];
Storage<CThingPlayerCreature> hero;
Storage<CPlayer> player;
Storage<CPlayerManager> manager;
Storage<CThingManager> world;
Record records[Count + 1];
void* thingVtable[23];
unsigned int saved[Count + 1], saveCount, mapChanges, savingCalls;

unsigned int Index(const CThing* thing)
{
    if (thing == &hero.Get())
        return Hero;
    for (unsigned int i = 0; i < Count; ++i)
        if (thing == &things[i].Get())
            return i;
    abort();
    return 0;
}
bool __fastcall IsSerialisable(const CThing* thing, void*)
{
    return records[Index(thing)].serialisable;
}
void __fastcall Save(CThing* thing, void*, CCharString& script)
{
    saved[saveCount++] = Index(thing);
    if (world.bytes[0x9a])
        ++savingCalls;
    script += "Fixture;\r\n";
}
void PopulateList(unsigned int count, std::_List_node<CClass*>* nodes)
{
    for (unsigned int i = 0; i <= count; ++i) {
        nodes[i]._M_next = nodes + (i+1) % (count+1);
        nodes[i]._M_prev = nodes + (i+count) % (count+1);
        nodes[i]._M_data = i == 0 ? 0 : &things[i-1].Get();
    }
    *reinterpret_cast<std::_List_node<CClass*>**>(world.bytes+0x18) = nodes;
}
void Prepare(unsigned int count, bool inventory)
{
    thingVtable[2] = reinterpret_cast<void*>(&Save);
    thingVtable[22] = reinterpret_cast<void*>(&IsSerialisable);
    for (unsigned int i = 0; i < count; ++i) {
        *reinterpret_cast<void***>(things[i].bytes) = thingVtable;
        COnHitFixture::Initialise(things[i].Get(), 3, inventory ? &items[i].Get() : 0);
        records[i].serialisable = records[i].persisted = true;
        records[i].owner = &hero.Get();
    }
    *reinterpret_cast<void***>(hero.bytes) = thingVtable;
    COnHitFixture::Initialise(hero.Get(), 3, 0);
    *reinterpret_cast<CPlayerManager**>(world.bytes+0x30) = &manager.Get();
    *reinterpret_cast<long*>(world.bytes+0xd8) = 12;
}
}

template<> void CBasicString<char>::SetString(const char* text, unsigned long length)
{
    StringLength = length;
    PData = new char[length+1];
    memcpy(PData,text,length);
    PData[length] = '\0';
    DataLength = length+1;
}
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const char* text,long length)
    : PStringData(new CCharStringData(text, length < 0 ? strlen(text) : static_cast<unsigned long>(length))) {}
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData)
{
    if (PStringData) ++PStringData->NoRefs;
}
void CCharString::UnassignString()
{
    if (PStringData && --PStringData->NoRefs == 0)
        delete PStringData;
    PStringData = 0;
}
CCharString::~CCharString() { UnassignString(); }
const char CCharString::NullChar = '\0';
const CCharString& CCharString::operator=(const CCharString& other)
{
    if (PStringData != other.PStringData) {
        UnassignString();
        PStringData = other.PStringData;
        if (PStringData) ++PStringData->NoRefs;
    }
    return *this;
}
const CCharString& CCharString::operator+=(const char* right) { return *this = *this + right; }
const CCharString& CCharString::operator+=(const CCharString& right) { return *this += right.GetAsCharArray(); }
CCharString __fastcall operator+(const CCharString& left,const char* right)
{
    char text[1024];
    if (strlen(left.GetAsCharArray())+strlen(right) >= sizeof(text)) abort();
    strcpy(text,left.GetAsCharArray());
    strcat(text,right);
    return CCharString(text);
}
CCharString __fastcall operator+(const char* left,const CCharString& right)
{
    return CCharString(left) + right.GetAsCharArray();
}
CCharString __fastcall GFIntToCharString(long value)
{
    char text[20];
    sprintf(text,"%ld",value);
    return CCharString(text);
}
void CCharString::Reserve(long length) { if (length != 0x4000) abort(); }
void CCharString::SetUseFastExtend(bool enable) { if (!enable) abort(); }
const CCharString& CThing::GetTypeName() const { static const CCharString type("Actor"); return type; }
bool CThing::IsForceNoSerialise() const { return records[Index(this)].forced; }
bool CThing::IsGameStatePersisted() const { return records[Index(this)].persisted; }
bool CThing::IsLevelLess() const { return records[Index(this)].levelless; }
void CThing::SetCurrentMapNumber(long value)
{
    ++mapChanges;
    CurrentMapNumber = static_cast<short>(value);
}
const CThing* CTCInventoryItem::GetInventoryOwner() const
{
    for (unsigned int i = 0; i < Count; ++i)
        if (this == &items[i].Get())
            return records[i].owner;
    abort();
    return 0;
}
CPlayer& CPlayerManager::GetMainPlayer() { return player.Get(); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { return &hero.Get(); }

template<> void __cdecl std::_Rb_global<bool>::_Rebalance(
    std::_Rb_tree_node_base* node, std::_Rb_tree_node_base*& root)
{
    // Both scenarios use one section. A second distinct key leaves this fixture's scope.
    if (root != node) abort();
    root->_M_color = true;
}

typedef std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString> > SectionTree;
template std::pair<SectionTree::iterator,bool> SectionTree::insert_unique(const CCharString&);
template void std::vector<CThing*>::_M_insert_overflow(CThing**, CThing* const&, const std::__true_type&, unsigned int, bool);

int main()
{
    std::_List_node<CClass*> list[Count+1];
    PopulateList(Count,list);
    Prepare(Count,true);
    records[0].levelless = true;
    things[0].Get().SetCurrentMapNumber(7);
    COnHitFixture::RemoveInventoryFlag(things[1].Get());
    records[2].persisted = false;
    records[3].owner = &things[0].Get();
    COnHitFixture::PlaceInLimbo(things[4].Get());
    things[4].Get().SetCurrentMapNumber(9);
    things[5].Get().SetCurrentMapNumber(4);
    mapChanges = 0;

    CCharString script;
    world.Get().SaveMainPlayerCreatureState(script);
    const unsigned int expectedSaved[] = {Hero,0,4,6,7};
    if (saveCount != 5 || memcmp(saved,expectedSaved,sizeof(expectedSaved)) ||
        savingCalls != saveCount || world.bytes[0x9a] || mapChanges != 2 ||
        things[0].Get().GetCurrentMapNumber()!=3 || things[4].Get().GetCurrentMapNumber()!=3 ||
        strstr(script.GetAsCharArray(),"XXXSectionStart World;\r\n")==0)
        return 1;
    for (unsigned int i = 0; i < Count; ++i)
        COnHitFixture::Clear(things[i].Get());
    COnHitFixture::Clear(hero.Get());
    puts("00522880_TEST PASS");
    return 0;
}

// Fail on unrelated binary saver, compressor or game-wide persistence calls.
extern "C" void __cdecl UnexpectedWriterDependency() { abort(); }
extern "C" void* UnexpectedGameComponent = 0;
#pragma comment(linker, "/alternatename:??0CACompressor@@QAE@J@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:??0CCompressorZlib@@QAE@XZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:??0CMemoryDataOutputStream@@QAE@XZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:??1CCompressorZlib@@UAE@XZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:??1CMemoryDataOutputStream@@UAE@XZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:??MCCharString@@QBE_NABV0@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:??_GCCompressorZlib@@UAEPAXI@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?Compress@CACompressor@@UAEXPAXK0KAAVCCompressionInfo@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?Compress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?CompressAsImage@CACompressor@@UAEXPAXK0KJJJAAVCCompressionInfo@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?CompressAsImage@CCompressorZlib@@UAEXPBXKPAXKJJJAAVCCompressionInfo@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?Decompress@CACompressor@@UAEXPAXK0KAAVCCompressionInfo@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?Get@CMainGameComponent@@SIPAV1@XZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?GetLength@CMemoryDataOutputStream@@QBEKXZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?GetRequiredWorkspaceSize@CCompressorZlib@@SIKXZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?Initialise@CCompressorZlib@@AAEXXZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?PeekData@CMemoryDataOutputStream@@QBEPBXXZ=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?ReserveSize@CMemoryDataOutputStream@@QAEXK@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?RuntimeSaveGamePersistentEntitiesInLoadedMaps@CThingManager@@AAEX_N@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?SaveBinary@CThing@@QAEXAAVCDataOutputStream@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?SaveEntitiesBinary@CThingManager@@QAEXAAVCMemoryDataOutputStream@@JABV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@4@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?SetGamePersistentSaveData@CEntityRuntimePersistence@NThingManager@@QAEXJPBXK@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?SetGamePersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?SetQuality@CACompressor@@UAEXM@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?Write@CMemoryDataOutputStream@@UAEXPBXJ@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?WriteNullTerminatedString@CDataOutputStream@@QAEXABVCCharString@@@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?WriteULONG@CDataOutputStream@@QAEXK@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@AAE?AU?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@2@PAU_Rb_tree_node_base@2@0ABVCCharString@@0@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@std@@@std@@QAEXI@Z=_UnexpectedWriterDependency")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_UnexpectedGameComponent")
