#include <assert.h>
#include <stdio.h>
#include <map>
#include <string>
#include <vector>

#ifndef _MSC_VER
#define __int64 long long
#endif
#define FABLE_RETAIL_ASSERT(condition) ((void)0)
typedef unsigned __int64 EntityUID;
typedef std::vector<unsigned char> Bytes;
typedef std::vector<std::string> Events;

static Events events;

struct CCharString {
    std::string value;
};

class CMemoryDataInputStream {
public:
    CMemoryDataInputStream() : data_(0), size_(0), position_(0) {}

    void OpenMemorySource(const void* data, unsigned long size)
    {
        assert(data != 0 && size > 0);
        data_ = static_cast<const unsigned char*>(data);
        size_ = size;
        position_ = 0;
        events.push_back("open");
    }

    const unsigned char* ReadConstData(long size)
    {
        if (size <= 0)
            return 0;
        const unsigned long amount = static_cast<unsigned long>(size);
        assert(amount <= size_ - position_);
        const unsigned char* result = data_ + position_;
        position_ += amount;
        return result;
    }

    EntityUID ReadScalar(unsigned bytes)
    {
        const unsigned char* ptr = ReadConstData(bytes);
        EntityUID result = 0;
        for (unsigned index = 0; index < bytes; ++index)
            result |= static_cast<EntityUID>(ptr[index]) << (8 * index);
        return result;
    }

    unsigned long GetPosition() const { return position_; }

private:
    const unsigned char* data_;
    unsigned long size_;
    unsigned long position_;
};

class CPersistContext {
public:
    CPersistContext(CMemoryDataInputStream& input, bool crc) : stream_(&input)
    {
        assert(crc);
    }

    CMemoryDataInputStream* GetPLoadStream() { return stream_; }

    void Transfer(long& value)
    {
        const EntityUID raw = stream_->ReadScalar(4);
        value = static_cast<long>(raw & 0x7fffffffUL);
        if (raw & 0x80000000UL) {
            value -= 2147483647L;
            --value;
        }
    }

    void Transfer(unsigned long& value)
    {
        value = static_cast<unsigned long>(stream_->ReadScalar(4));
    }

    void Transfer(EntityUID& value)
    {
        value = stream_->ReadScalar(8);
    }

    void Transfer(CCharString& value)
    {
        for (;;) {
            const char part = static_cast<char>(stream_->ReadScalar(1));
            if (!part)
                break;
            value.value += part;
        }
        events.push_back("script-read");
    }

private:
    CMemoryDataInputStream* stream_;
};

class CWorldMap {
public:
    CWorldMap() : count(3) {}
    long GetNoMaps() const { return count; }

    long GetMapNumberFromMapUID(unsigned long id) const
    {
        looked_up.push_back(id);
        return id == 7 ? 2 : (id == 8 ? 0 : -1);
    }

    long count;
    mutable std::vector<unsigned long> looked_up;
};

class CWorld {
public:
    const CWorldMap& PeekWorldMap() const { return map; }
    CWorldMap map;
};

class CMainGameComponent {
public:
    static CMainGameComponent* Get() { return &instance; }
    const CWorld& PeekWorld() const { return world; }
    CWorld world;
    static CMainGameComponent instance;
};
CMainGameComponent CMainGameComponent::instance;

namespace NThingManager {
class CEntityRuntimePersistence {
public:
    struct CPersistedDeadEntity {
        CPersistedDeadEntity() : UID(0), GamePersistent(false), SectionNameCRC(0) {}
        EntityUID UID;
        bool GamePersistent;
        unsigned long SectionNameCRC;
    };

    struct StoredScript {
        StoredScript() : advertised_size(0), original_size(0), null_data(false) {}
        Bytes contents;
        unsigned long advertised_size;
        unsigned long original_size;
        bool null_data;
        std::string script;
    };

    void Clear()
    {
        saved.clear();
        dead.clear();
        events.push_back("clear");
    }

    void SetGamePersistentSaveDataCompressed(long map, const void* data, unsigned long size, unsigned long plain)
    {
        StoredScript& item = saved[map];
        item.advertised_size = size;
        item.original_size = plain;
        item.null_data = data == 0;
        if (data != 0) {
            const unsigned char* bytes = static_cast<const unsigned char*>(data);
            item.contents.assign(bytes, bytes + size);
        }
        events.push_back("data");
    }

    void SetGamePersistentScript(long map, const CCharString& script)
    {
        saved[map].script = script.value;
        events.push_back("script");
    }

    void AddPersistedDeadEntity(EntityUID uid, bool persistent, unsigned long crc)
    {
        events.push_back("dead");
        if (uid != 0) {
            CPersistedDeadEntity entry;
            entry.UID = uid;
            entry.GamePersistent = persistent;
            entry.SectionNameCRC = crc;
            dead.insert(std::make_pair(uid, entry));
        }
    }

    void LoadFromGameStateBinary(CPersistContext&);
    std::map<long, StoredScript> saved;
    std::map<EntityUID, CPersistedDeadEntity> dead;
};
}

void NThingManager::CEntityRuntimePersistence::LoadFromGameStateBinary(CPersistContext& context)
{
    Clear();
    const CWorldMap& world_map = CMainGameComponent::Get()->PeekWorld().PeekWorldMap();
    long no_scripts = 0;
    context.Transfer(no_scripts);
    for (long c1 = 0; c1 < no_scripts; ++c1) {
        long script_size = 0;
        context.Transfer(script_size);
        if (script_size > 0) {
            CMemoryDataInputStream script_is;
            script_is.OpenMemorySource(context.GetPLoadStream()->ReadConstData(script_size), script_size);
            CPersistContext script_context(script_is, true);
            unsigned long level_id = 0;
            script_context.Transfer(level_id);
            if (level_id >= static_cast<unsigned long>(world_map.GetNoMaps())) {
                long map_number = world_map.GetMapNumberFromMapUID(level_id);
                if (map_number > 0)
                    level_id = map_number;
            }
            unsigned long data_size = 0;
            script_context.Transfer(data_size);
            unsigned long uncompressed_size = 0;
            script_context.Transfer(uncompressed_size);
            const void* save_data = script_context.GetPLoadStream()->ReadConstData(data_size);
            FABLE_RETAIL_ASSERT(save_data != NULL);
            SetGamePersistentSaveDataCompressed(level_id, save_data, data_size, uncompressed_size);
            CCharString script;
            script_context.Transfer(script);
            SetGamePersistentScript(level_id, script);
            FABLE_RETAIL_ASSERT(script_context.GetPLoadStream()->GetPosition() == script_size);
        }
    }
    unsigned long no_dead_things = 0;
    context.Transfer(no_dead_things);
    for (unsigned long c_dead = 0; c_dead < no_dead_things; ++c_dead) {
        CPersistedDeadEntity dead_entity;
        context.Transfer(dead_entity.UID);
        context.Transfer(dead_entity.SectionNameCRC);
        AddPersistedDeadEntity(dead_entity.UID, true, dead_entity.SectionNameCRC);
    }
}


static void Put(Bytes& b, EntityUID value, unsigned count)
{
    for (unsigned byte = 0; byte < count; ++byte)
        b.push_back(static_cast<unsigned char>(value >> (8 * byte)));
}

static void PutScript(Bytes& stream, unsigned long key, const Bytes& compressed, unsigned long plain, const char* const script)
{
    Bytes section;
    Put(section, key, 4);
    Put(section, compressed.size(), 4);
    Put(section, plain, 4);
    section.insert(section.end(), compressed.begin(), compressed.end());
    for (const char* ptr = script; *ptr; ++ptr)
        section.push_back(static_cast<unsigned char>(*ptr));
    section.push_back(0);
    Put(stream, section.size(), 4);
    stream.insert(stream.end(), section.begin(), section.end());
}

static void PutDead(Bytes& data, EntityUID uid, unsigned long crc)
{
    Put(data, uid, 8);
    Put(data, crc, 4);
}

static void Load(NThingManager::CEntityRuntimePersistence& store, const Bytes& bytes)
{
    CMemoryDataInputStream stream;
    stream.OpenMemorySource(&bytes[0], bytes.size());
    events.clear();
    CMainGameComponent::Get()->world.map.looked_up.clear();
    CPersistContext context(stream, true);
    store.LoadFromGameStateBinary(context);
    assert(stream.GetPosition() == bytes.size());
    assert(!events.empty() && events[0] == "clear");
}

int main()
{
    NThingManager::CEntityRuntimePersistence persistence;
    Bytes empty;
    Put(empty, 0, 4);
    Put(empty, 0, 4);
    persistence.saved[99].script = "prior";
    persistence.dead[55].SectionNameCRC = 1;
    Load(persistence, empty);
    assert(persistence.saved.empty() && persistence.dead.empty() && events.size() == 1);

    Bytes negative;
    Put(negative, 0xffffffffUL, 4);
    Put(negative, 3, 4);
    const EntityUID high_uid = (static_cast<EntityUID>(0xa1b2c3d4UL) << 32) | 0x12345678UL;
    PutDead(negative, 0, 873);
    PutDead(negative, high_uid, 0xe13592d6UL);
    PutDead(negative, high_uid, 1);
    Load(persistence, negative);
    assert(persistence.saved.empty() && persistence.dead.size() == 1 && events.size() == 4);
    assert(persistence.dead[high_uid].GamePersistent && persistence.dead[high_uid].SectionNameCRC == 0xe13592d6UL);

    Bytes scripts;
    Bytes zip_data;
    zip_data.push_back(0x75);
    zip_data.push_back(0x00);
    zip_data.push_back(0xa9);
    Put(scripts, 6, 4);
    Put(scripts, 0, 4);
    Put(scripts, 0xffffffffUL, 4);
    PutScript(scripts, 1, zip_data, 13, "known-map");
    PutScript(scripts, 7, zip_data, 37, "converted-uid");
    PutScript(scripts, 8, Bytes(), 0, "");
    PutScript(scripts, 9, zip_data, 9, "unmapped-uid");
    Put(scripts, 1, 4);
    PutDead(scripts, 1, 77);
    Load(persistence, scripts);
    assert(persistence.saved.size() == 4 && persistence.dead.size() == 1);
    assert(persistence.saved[1].contents == zip_data && persistence.saved[1].advertised_size == 3);
    assert(persistence.saved[1].original_size == 13 && persistence.saved[1].script == "known-map");
    assert(persistence.saved[2].original_size == 37 && persistence.saved[2].script == "converted-uid");
    assert(persistence.saved[8].script.empty() && persistence.saved[8].null_data);
    assert(persistence.saved[9].script == "unmapped-uid" && persistence.saved[9].contents == zip_data);
    assert(persistence.dead[1].SectionNameCRC == 77 && persistence.dead[1].GamePersistent);
    const std::vector<unsigned long>& calls = CMainGameComponent::Get()->world.map.looked_up;
    assert(calls.size() == 3 && calls[0] == 7 && calls[1] == 8 && calls[2] == 9);
    assert(events.size() == 18 && events.back() == "dead");
    for (unsigned record = 0; record < 4; ++record) {
        const unsigned pos = 1 + record * 4;
        assert(events[pos] == "open" && events[pos + 1] == "data");
        assert(events[pos + 2] == "script-read" && events[pos + 3] == "script");
    }

    puts("00524ec0_TEST PASS");
    return 0;
}
