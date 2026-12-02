// Production-linked binary entity writer fixture.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
#include "engine/CMemoryDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "fable_game.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

typedef NThingManager::CEntityRuntimePersistence Runtime;
namespace {
void Check(bool value, int line) {
    if (!value) { printf("binary save check failed at %d\n", line); exit(1); }
}
#define CHECK(value) Check((value), __LINE__)
template<class T> union Slot {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T& Get() { return *reinterpret_cast<T*>(bytes); }
};
Slot<CMainGameComponent> game;
Slot<CWorld> world;
Slot<CWorldMap> worldMap;
void* worldVtable[15];
struct WorldCalls {
    const CWorldMap& Peek() const {
        CHECK(this == static_cast<const void*>(world.bytes)); return worldMap.Get();
    }
};
void PutPointer(void* slot, const void* p) { memcpy(slot, &p, sizeof p); }
struct Buffer {
    unsigned char bytes[300];
    unsigned size;
    void Append(const void* data, unsigned length) {
        CHECK(size + length <= sizeof bytes);
        if (length) { CHECK(data != 0); memcpy(bytes + size, data, length); }
        size += length;
    }
    void Word(unsigned long value) { CHECK(sizeof value == 4); Append(&value, sizeof value); }
    void UID(unsigned __int64 value) { Append(&value, sizeof value); }
};
struct Output : CDataOutputStream {
    Buffer stored;
    Output() { stored.size = 0; }
    virtual void SetPosition(unsigned long) { abort(); }
    virtual unsigned long GetPosition() const { return stored.size; }
    virtual void Close() { abort(); }
    virtual void Write(const void* data, long n) { CHECK(n >= 0); stored.Append(data, n); }
};
CMemoryDataOutputStream* active;
Buffer inner;
const CCharString* strings[3];
unsigned stringCalls, mapCalls, opens, closes;
unsigned char StringByte(unsigned i) { return (unsigned char)(0x60 + i * 7); }
unsigned long MapID(unsigned i) { return 0xe30000ul + i * 17; }
}
CMainGameComponent* CMainGameComponent::PMainGameComponent = &game.Get();
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataOutputStream::~CDataOutputStream() {}
CCharString::CCharString() {}
CCharString::~CCharString() {}
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*,long) { abort(); }
void CDataOutputStream::WriteSLONG(long v) { Write(&v, sizeof v); }
void CDataOutputStream::WriteUHUGE(unsigned __int64 v) { Write(&v, sizeof v); }
CMemoryDataOutputStream::CMemoryDataOutputStream() {
    CHECK(active == 0); active = this; inner.size = 0; ++opens;
}
CMemoryDataOutputStream::~CMemoryDataOutputStream() { CHECK(active == this); active = 0; ++closes; }
void CMemoryDataOutputStream::SetPosition(unsigned long) { abort(); }
unsigned long CMemoryDataOutputStream::GetPosition() const { return GetLength(); }
void CMemoryDataOutputStream::Close() { abort(); }
void CMemoryDataOutputStream::Write(const void* p, long n) { CHECK(this == active && n >= 0); inner.Append(p,n); }
unsigned long CMemoryDataOutputStream::GetLength() const { CHECK(this == active); return inner.size; }
const void* CMemoryDataOutputStream::PeekData() const { CHECK(this == active); return inner.bytes; }
void CPersistContext::CheckCRC(const char* label) { CHECK(label && *label == 0); }
CPersistContext::CPersistContext(CDataOutputStream& os, bool binary) {
    CHECK(binary); Mode = MODE_SAVE_BINARY; Binary = true; PSaveStream = &os; PLoadStream = 0;
}
template<> void CPersistContext::Transfer<CCharString>(CCharString& value) {
    unsigned i = 0; while (i < 3 && &value != strings[i]) ++i;
    CHECK(i < 3 && PSaveStream == active); unsigned char c = StringByte(i);
    PSaveStream->Write(&c,1); ++stringCalls;
}
unsigned long CWorldMap::GetMapUID(long level) const {
    CHECK(this == &worldMap.Get() && level >= 0 && level < 3); ++mapCalls; return MapID(level);
}

namespace {
typedef std::pair<const unsigned __int64,Runtime::CPersistedDeadEntity> Value;
typedef std::_Rb_tree_node<Value> Node;
void Run(unsigned count, unsigned valid, unsigned payload, unsigned deadCount, unsigned persist) {
    Runtime instance;
    Runtime::CEntityScriptInfo records[3];
    // Original offsets from both PDB layouts and the retail writer. Borrow live records for this call.
    char* receiver = reinterpret_cast<char*>(&instance);
    PutPointer(receiver + 12, records);
    PutPointer(receiver + 16, records + count);
    PutPointer(receiver + 20, records + count);
    Buffer expected; expected.size = 0; expected.Word(count);
    unsigned validCount = 0;
    for (unsigned i = 0; i < count; ++i) {
        Runtime::CEntityScriptInfo& info = records[i];
        strings[i] = &info.Script;
        info.Valid = (valid & (1u << i)) != 0;
        info.UncompressedSize = 700 + i;
        unsigned n = (i + payload) % 5;
        unsigned char bytes[5];
        for (unsigned j = 0; j < n; ++j) {
            bytes[j] = (unsigned char)(j * 19 + 5 * i + 1);
            info.SaveData.push_back(bytes[j]);
        }
        if (info.Valid) {
            ++validCount; expected.Word(13 + n);
            expected.Word(MapID(i)); expected.Word(n); expected.Word(info.UncompressedSize);
            expected.Append(bytes, n); unsigned char token = StringByte(i); expected.Append(&token, 1);
        } else expected.Word(0);
    }
    std::_Rb_tree_node_base* header = 0;
    memcpy(&header, receiver + 24, sizeof header);
    CHECK(header && header->_M_left == header && header->_M_right == header);
    Slot<Node> nodes[4];
    unsigned deadValid = 0;
    for (unsigned j = 0; j < deadCount; ++j) if (persist & (1u << j)) ++deadValid;
    expected.Word(deadValid);
    for (unsigned k = 0; k < deadCount; ++k) {
        Node* node = &nodes[k].Get();
        node->_M_parent = k ? (std::_Rb_tree_node_base*)&nodes[k-1].Get() : header;
        node->_M_left = 0; node->_M_right = k+1 < deadCount ? &nodes[k+1].Get() : 0;
        node->_M_color = true;
        Runtime::CPersistedDeadEntity entry;
        entry.UID = ((unsigned __int64)(k ? 0x90000000ul : 0) << 32) | k;
        entry.GamePersistent = (persist & (1u << k)) != 0;
        entry.SectionNameCRC = 0x39102030ul + k;
        new (&node->_M_value_field) Value(entry.UID, entry);
        if (entry.GamePersistent) { expected.UID(entry.UID); expected.Word(entry.SectionNameCRC); }
    }
    if (deadCount) {
        header->_M_parent = header->_M_left = &nodes[0].Get();
        header->_M_right = &nodes[deadCount-1].Get();
    }
    Output out;
    CPersistContext ctx(out,true);
    opens = closes = mapCalls = stringCalls = 0;
    instance.SaveToGameStateBinary(ctx);
    CHECK(opens == count && closes == count && active == 0);
    CHECK(mapCalls == validCount && stringCalls == validCount);
    CHECK(out.stored.size == expected.size && memcmp(out.stored.bytes, expected.bytes, expected.size) == 0);
    header->_M_left = header->_M_right = header; header->_M_parent = 0;
    for (unsigned z = 0; z < deadCount; ++z) nodes[z].Get()._M_value_field.~Value();
    PutPointer(receiver + 12, 0); PutPointer(receiver + 16, 0); PutPointer(receiver + 20, 0);
}
}
int main() {
    const CWorldMap& (WorldCalls::*peek)() const = &WorldCalls::Peek;
    unsigned char member[sizeof peek]; memcpy(member, &peek, sizeof member);
    for (size_t k = sizeof(void*); k < sizeof member; ++k) CHECK(member[k] == 0);
    unsigned slot = 13;
#ifndef _MSC_VER
    // The Itanium C++ ABI represents a virtual pointer-to-member by vtable byte offset plus one.
    const CWorldMap& (CWorld::*worldMethod)() const = &CWorld::PeekWorldMap;
    ptrdiff_t offset = 0;
    memcpy(&offset, &worldMethod, sizeof offset);
    CHECK(offset > 0 && (offset - 1) % sizeof(void*) == 0);
    slot = (unsigned)(offset - 1) / sizeof(void*);
#endif
    CHECK(slot < sizeof worldVtable / sizeof *worldVtable);
    memcpy(worldVtable + slot, member, sizeof(void*));
    PutPointer(game.bytes + 0x24, world.bytes); PutPointer(world.bytes, worldVtable);
    unsigned cases = 0;
    for (unsigned s = 0; s <= 3; ++s)
        for (unsigned v = 0; v < (1u << s); ++v)
            for (unsigned p = 0; p < 5; ++p)
                for (unsigned d = 0; d <= 4; ++d)
                    for (unsigned m = 0; m < (1u << d); ++m) { Run(s,v,p,d,m); ++cases; }
    printf("00521620_TEST PASS (%u cases)\n",cases);
    return 0;
}
