#define FABLE_RETAIL_CTHINGMANAGER_HEROSAVE
#define FABLE_RETAIL_STLP_STRING_ERASE_RANGE_ABI
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#include "fable_compiler.h"
#define FABLE_FASTCALL __fastcall
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE
#define FABLE_RETAIL_SPEECH_SET_DTOR26
// Leaf: ?RuntimeSaveGamePersistentEntitiesInLoadedMaps@CThingManager@@AAEX_N@Z
#define FABLE_RETAIL_CTHINGMANAGER_SAVE_SCRIPT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_DRAWABLE
#define FABLE_RETAIL_CTHING_ISPLACED

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_RESERVE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_CLASSLIST
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_SAVE
#define FABLE_RETAIL_CTHING_GETSERIALISATIONSECTIONNAME
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTHING_SAVEBINARY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITESTREAM
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_STRING_SET_RANGE_INSERT_ABI
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_INTERNALCOMPRESS
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETNOMAPS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM_RESERVESIZE
#define FABLE_RETAIL_CTHINGMANAGER_RUNTIMESAVE
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_SETGAMESCRIPT
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThingManager.h"

#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CWorld.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"
#include "engine/CMemoryDataOutputStream.h"
#include "engine/CCompressorZlib.h"

#include "engine/fable_script_text.h"


namespace std {
template<> inline void __fastcall _Destroy(CCharString* first, CCharString* last)
{
    for (; first != last; ++first)
        _Destroy(first);
}

template<class RandomAccessIterator, class OutputIterator>
FABLE_FORCEINLINE OutputIterator copy(RandomAccessIterator first, RandomAccessIterator last, OutputIterator result)
{
    for (ptrdiff_t count = last - first; count > 0; --count) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

#pragma optimize("y", off)
#pragma optimize("s", on)
#pragma auto_inline(off)
template<> __declspec(noinline) vector<CCharString>::iterator vector<CCharString>::erase(iterator first, iterator last)
{
    iterator result = copy(last, this->_M_finish, first);
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
#pragma auto_inline(on)
#pragma optimize("", on)
}

template<> inline __declspec(noinline) long FABLE_FASTCALL CBasicString<char>::Compare(const char* a, const char* b)
{
    while (*a || *b) {
        if (*a < *b)
            return -1;
        if (*a > *b)
            return 1;
        ++a;
        ++b;
    }
    return 0;
}


namespace std {
template<> FABLE_FORCEINLINE set<CCharString>::~set() {}
}


namespace std {
typedef set<CCharString>::iterator StringSetIterator;

template<> FABLE_FORCEINLINE vector<CCharString>::~vector()
{
    _Destroy(this->_M_start, this->_M_finish);
}


template<> __declspec(noinline) inline void vector<CCharString>::_M_clear()
{
    _Destroy(this->_M_start, this->_M_finish);
    this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
}

template<class I> __declspec(noinline) ptrdiff_t __cdecl __distance(const I& first, const I& last,
                                                                  const input_iterator_tag&)
{
    ptrdiff_t count = 0;
    I it = first;
    while (it != last) {
        ++it;
        ++count;
    }
    return count;
}

template<class I, class D> __declspec(noinline) void __cdecl __advance(I& it, D count,
                                                                       const bidirectional_iterator_tag&)
{
    if (count > 0) {
        while (count--)
            ++it;
    } else {
        while (count++)
            --it;
    }
}

template<> __declspec(noinline) inline CCharString* __fastcall __uninitialized_copy(
    CCharString* first, CCharString* last, CCharString* result, const __false_type&)
{
    CCharString* current = result;
    for (; first != last; ++first, ++current)
        _Construct(&*current, *first);
    return current;
}

template<> __declspec(noinline) inline CCharString* __fastcall __uninitialized_copy(
    StringSetIterator first, StringSetIterator last, CCharString* result, const __false_type&)
{
    for (; first != last; ++first, ++result)
        _Construct(&*result, *first);
    return result;
}

template<class I, class O, class D> FABLE_FORCEINLINE O __copy_backward(
    I first, I last, O result, const random_access_iterator_tag&, D*)
{
    for (D count = last - first; count > 0; --count)
        *--result = *--last;
    return result;
}

template<class I, class O> __declspec(noinline) O __fastcall __copy_backward_ptrs(
    I first, I last, O result, const __false_type&)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0);
}

template<> __declspec(noinline) inline CCharString* __fastcall __copy(StringSetIterator first,
    StringSetIterator last, CCharString* result, const input_iterator_tag&, ptrdiff_t*)
{
    for (; first != last; ++result, ++first)
        *result = *first;
    return result;
}

template<> template<> __declspec(noinline) void vector<CCharString>::_M_range_insert(
    CCharString* position, StringSetIterator first, StringSetIterator last, const bidirectional_iterator_tag&)
{
    if (first._M_node != last._M_node) {
        unsigned int n = __distance(first, last, input_iterator_tag());
        if ((unsigned int)(this->_M_end_of_storage._M_data - this->_M_finish) >= n) {
            const unsigned int elems_after = this->_M_finish - position;
            CCharString* old_finish = this->_M_finish;
            if (elems_after > n) {
                __uninitialized_copy(this->_M_finish - n, this->_M_finish, this->_M_finish, __false_type());
                this->_M_finish += n;
                __copy_backward_ptrs(position, old_finish - n, old_finish, __false_type());
                __copy(first, last, position, input_iterator_tag(), (ptrdiff_t*)0);
            } else {
                StringSetIterator mid = first;
                __advance(mid, elems_after, bidirectional_iterator_tag());
                __uninitialized_copy(mid, last, this->_M_finish, __false_type());
                this->_M_finish += n - elems_after;
                __uninitialized_copy(position, old_finish, this->_M_finish, __false_type());
                this->_M_finish += elems_after;
                __copy(first, mid, position, input_iterator_tag(), (ptrdiff_t*)0);
            }
        } else {
            const unsigned int old_size = size();
            const unsigned int len = old_size + (max)(old_size, n);
            CCharString* new_start = this->_M_end_of_storage.allocate(len);
            CCharString* new_finish = new_start;
            new_finish = __uninitialized_copy(this->_M_start, position, new_start, __false_type());
            new_finish = __uninitialized_copy(first, last, new_finish, __false_type());
            new_finish = __uninitialized_copy(position, this->_M_finish, new_finish, __false_type());
            _M_clear();
            _M_set(new_start, new_finish, new_start + len);
        }
    }
}
}

#pragma auto_inline(off)
void CThingManager::SaveEntitiesBinary(CMemoryDataOutputStream& stream, long version,
                                       const std::vector<CThing*>& things, std::vector<CCharString>& names)
{
    if (things.empty())
        return;
    SerialiseVersionNumber = version;
    std::set<CCharString> sections;
    for (std::vector<CThing*>::const_iterator it = things.begin(); it != things.end(); ++it)
        sections.insert((*it)->GetSerialisationSectionName());
    names.clear();
    names.insert(names.end(), sections.begin(), sections.end());
    stream.WriteULONG(sections.size());
    SerialiseVersionNumber = version;
    for (std::set<CCharString>::iterator s = sections.begin(); s != sections.end(); ++s) {
        CCharString section(*s);
        stream.WriteNullTerminatedString(section);
        CMemoryDataOutputStream sectionStream;
        for (std::vector<CThing*>::const_iterator it = things.begin(); it != things.end(); ++it) {
            CThing* thing = *it;
            if (thing->GetSerialisationSectionName() == section) {
                CMemoryDataOutputStream thingStream;
                thingStream.WriteNullTerminatedString(thing->GetTypeName());
                thing->SaveBinary(thingStream);
                sectionStream.WriteULONG(thingStream.GetLength());
                sectionStream.Write(thingStream.PeekData(), thingStream.GetLength());
            }
        }
        sectionStream.WriteULONG(0);
        stream.WriteULONG(sectionStream.GetLength());
        static_cast<CDataOutputStream&>(stream).Write(sectionStream.PeekData(), sectionStream.GetLength());
    }
}
void CThingManager::SaveEntitiesToScript(CCharString& script, long version, const std::vector<CThing*>& things,
                                         std::vector<CCharString>& names)
{
    if (things.empty())
        return;
    SerialiseVersionNumber = version;
    std::set<CCharString> sections;
    for (std::vector<CThing*>::const_iterator it = things.begin(); it != things.end(); ++it)
        sections.insert((*it)->GetSerialisationSectionName());
    names.clear();
    names.insert(names.end(), sections.begin(), sections.end());
    SerialiseVersionNumber = version;
    for (std::set<CCharString>::iterator s = sections.begin(); s != sections.end(); ++s) {
        CCharString section(*s);
        script += "\r\nXXXSectionStart " + section + ";\r\n";
        for (std::vector<CThing*>::const_iterator it = things.begin(); it != things.end(); ++it) {
            CThing* thing = *it;
            if (thing->GetSerialisationSectionName() == section) {
                CCharString thingScript;
                thingScript.Reserve(0x4000);
                thingScript.SetUseFastExtend(true);
                thingScript += "\r\n";
                thingScript += "NewThing ";
                thingScript += thing->GetTypeName();
                thingScript += ";\r\n";
                thing->Save(thingScript);
                thingScript += "EndThing;\r\n";
                script += thingScript;
            }
        }
        script += "\r\nXXXSectionEnd;\r\n\r\n";
    }
}
#pragma auto_inline(on)
void CThingManager::SaveToScript(CCharString& script, long map, std::vector<CCharString>& entity_names)
{
    script += "Version " + GFIntToCharString(SerialiseVersionNumber) + ";\r\n";
    std::vector<CThing*> things;
    for (std::list<CClass*>::const_iterator it = ClassList.begin(); it != ClassList.end(); ++it) {
        CThing* thing = static_cast<CThing*>(*it);
        if (thing->GetCurrentMapNumber() == map && !thing->IsForceNoSerialise() && thing->IsEntitySerialisable())
            things.push_back(thing);
    }
    SaveEntitiesToScript(script, 2, things, entity_names);
}

void CThingManager::SaveMainPlayerCreatureState(CCharString& script)
{
    SerialisingGameState = true;
    CThingCreatureBase* hero = PlayerManager.GetMainPlayer().GetPControlledCreature();
    long map = hero->GetCurrentMapNumber();
    std::vector<CThing*> things;
    things.push_back(hero);
    for (std::list<CClass*>::const_iterator it = ClassList.begin(); it != ClassList.end(); ++it) {
        CThing* thing = static_cast<CThing*>(*it);
        if (thing->IsGameStatePersisted()) {
            if (thing->IsLevelLess() || thing->IsInLimbo())
                thing->SetCurrentMapNumber(map);
            if (thing->GetCurrentMapNumber() == map && thing->HasTC(TCI_INVENTORY_ITEM) &&
                static_cast<const CTCInventoryItem&>(thing->GetTC(TCI_INVENTORY_ITEM)).GetInventoryOwner() == hero)
                things.push_back(static_cast<CThing*>(thing));
        }
    }
    std::vector<CCharString> names;
    SerialisingGameState = true;
    SaveEntitiesToScript(script, 2, things, names);
    SerialisingGameState = false;
}

// Same-TU body: the landed NThingManager::CEntityRuntimePersistence::SetGamePersistentSaveData 0x00523860 (ThingManager.cpp,
// earlier than this row); retail expands it in this row's text path (size 0: no compressor) and calls it in the binary path.
void NThingManager::CEntityRuntimePersistence::SetGamePersistentSaveData(long index, const void* data, unsigned long size)
{
    unsigned long needed = index + 1;
    GamePersistentEntityScripts.resize(needed > GamePersistentEntityScripts.size() ? needed : GamePersistentEntityScripts.size());
    CEntityScriptInfo& info = GamePersistentEntityScripts[index];
    info.UncompressedSize = size;
    if (size > 0) {
        CCompressorZlib compressor;
        compressor.InternalCompress(data, size, info.SaveData);
    }
    info.Valid = true;
}

void CThingManager::RuntimeSaveGamePersistentEntitiesInLoadedMaps(bool binary)
{
    for (long map = 1; map < WorldMap.GetNoMaps(); ++map) {
        if (!WorldMap.IsMapLoaded(map))
            continue;
        std::vector<CThing*> things;
        things.clear();     // retail re-stores the empty vector's _M_finish after the construction stores (start, eos, finish)
        if (World.IsSerialisingHeroState()) {
            CThing* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
            if (hero && !hero->IsDead() && hero->GetCurrentMapNumber() == map)
                things.push_back(hero);
        } else {
            for (std::list<CClass*>::iterator it = ClassList.begin(); it != ClassList.end(); ++it) {
                CThing* thing = static_cast<CThing*>(*it);
                if (thing->IsGameStatePersisted() && thing && !thing->IsDead() && thing->GetCurrentMapNumber() == map)
                    things.push_back(thing);
            }
        }
        std::vector<CCharString> names;
        SerialisingGameState = true;
        if (binary) {
            CMemoryDataOutputStream stream;
            stream.ReserveSize(0x2000);
            SaveEntitiesBinary(stream, 2, things, names);
            EntityRuntimePersistence.SetGamePersistentSaveData(map, stream.PeekData(), stream.GetLength());
            CCharString noScript("");
            EntityRuntimePersistence.SetGamePersistentScript(map, noScript);
        } else {
            CCharString text;
            text.Reserve(0x8000);
            text.SetUseFastExtend(true);
            SaveEntitiesToScript(text, 2, things, names);
            EntityRuntimePersistence.SetGamePersistentScript(map, text);
            EntityRuntimePersistence.SetGamePersistentSaveData(map, 0, 0);
        }
        SerialisingGameState = false;
    }
}

void CThingManager::RuntimeSaveGameHero(bool binary)
{
    CThing* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero != 0 && !hero->IsDead()) {
        std::vector<CThing*> things;
        things.push_back(hero);
        std::vector<CCharString> names;
        SerialisingGameState = true;
        if (binary) {
            CMemoryDataOutputStream stream;
            stream.ReserveSize(0x2000);
            SaveEntitiesBinary(stream, 2, things, names);
            EntityRuntimePersistence.SetGamePersistentSaveData(1, stream.PeekData(), stream.GetLength());
            CCharString noScript("");
            EntityRuntimePersistence.SetGamePersistentScript(1, noScript);
        } else {
            CCharString script;
            script.Reserve(0x8000);
            script.SetUseFastExtend(true);
            SaveEntitiesToScript(script, 2, things, names);
            EntityRuntimePersistence.SetGamePersistentScript(1, script);
            EntityRuntimePersistence.SetGamePersistentSaveData(1, 0, 0);
        }
        SerialisingGameState = false;
    }
}
