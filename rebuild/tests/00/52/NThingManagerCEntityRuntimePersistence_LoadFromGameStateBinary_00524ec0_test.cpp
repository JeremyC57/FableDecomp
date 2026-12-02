// Leaf: ?LoadFromGameStateBinary@CEntityRuntimePersistence@NThingManager@@QAEXAAVCPersistContext@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_MAPNUMBERFROMMAPUID
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_LOADSCRIPT
#include "fable_assert.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CPersistTraits.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#define FABLE_RETAIL_ENTITY_LOAD_BINARY_PASS30
#include "engine/NThingManager_CEntityRuntimePersistence.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

typedef NThingManager::CEntityRuntimePersistence Runtime;
namespace {
void Check(bool ok, int line) { if (!ok) { printf("persistent entity check failed at %d\n",line); exit(1); } }
#define CHECK(expr) Check((expr),__LINE__)
template<class T> union Slot { double alignment; unsigned char bytes[sizeof(T)]; T& get() { return *reinterpret_cast<T*>(bytes); } };
Slot<CMainGameComponent> game;
Slot<CWorld> world;
Slot<CWorldMap> worldMap;
Slot<CMapInfo> maps[3];
void* worldTable[15];
struct WorldCalls {
    const CWorldMap& Peek() const { CHECK(this==static_cast<const void*>(world.bytes)); return worldMap.get(); }
};
void PutPointer(void* address,const void* value) { memcpy(address,&value,sizeof value); }
struct Block { unsigned char bytes[600]; unsigned n;
    void Add(const void* value,unsigned size) { CHECK(n+size<=sizeof bytes); if(size)memcpy(bytes+n,value,size);n+=size; }
    void U32(unsigned long value) { CHECK(sizeof value==4); Add(&value,4); }
    void U64(unsigned __int64 value) { Add(&value,8); }
};
Runtime* receiver;
const unsigned char* opening;
unsigned long openingSize;
struct Call { long level; unsigned long size, expanded; unsigned char bytes[7],token; };
Call expected[5],actual[5]; unsigned expectedScripts, saves,scripts,clearCount,contextCount, remaps,expectedRemaps;
struct Dead { unsigned __int64 uid; unsigned long crc; };
Dead seen[6],wanted[6]; unsigned inserted,expectedDead;
unsigned char currentToken; const CCharString* transferred;
}
CMainGameComponent* CMainGameComponent::PMainGameComponent=&game.get();
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataInputStream::CDataInputStream():StreamPos(0),StreamSize(0),CurrentSourcePtr(0),SourceChunkStreamPos(0),SourceChunkBytesRemaining(0) {}
void CDataInputStream::SetPosition(unsigned long pos) {
    CHECK(opening && pos<=openingSize); StreamPos=pos; StreamSize=openingSize; CurrentSourcePtr=opening+pos;
    SourceChunkStreamPos=0; SourceChunkBytesRemaining=openingSize-pos;
}
void CDataInputStream::SetPositionAssumeWithinSourceChunk(unsigned long pos) {
    CHECK(pos<=(unsigned long)StreamSize); CurrentSourcePtr+=((long)pos-(long)StreamPos);
    SourceChunkBytesRemaining+=(long)StreamPos-(long)pos; StreamPos=pos;
}
void CMemoryDataInputStream::OpenMemorySource(const void* start,unsigned long size) {
    CHECK(start!=0 && size>0); StreamSource=static_cast<const unsigned char*>(start); opening=StreamSource; openingSize=size;SetPosition(0);
}
void CDataInputStream::Close() {}
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { abort(); }
bool CDataInputStream::NeedsBufferedRead(long) { abort(); return false; }
void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) { abort(); }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*,long) { abort(); }
void CDataInputStream::ReadZlibCompressed(void*,long) { abort(); }
void CDataInputStream::ReadCompressed(void*,long) { abort(); }
CCharString CDataInputStream::ReadNullTerminatedString() { abort(); return CCharString(); }
CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); return CWideString(); }
void CMemoryDataInputStream::ReadCompressed(void*,long) { abort(); }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { abort(); return CCharString(); }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { abort(); return CWideString(); }
CWideString::CWideString() {}
CWideString::~CWideString() {}
CCharString::CCharString() {}
CCharString::~CCharString() {}
CPersistContext::CPersistContext(CMemoryDataInputStream& stream,bool binary)
{
    CHECK(binary);Mode=MODE_LOAD_BINARY;Binary=true;PLoadStream=&stream;PSaveStream=0;++contextCount;
}
void CPersistContext::CheckCRC(const char* name) { CHECK(name && !*name); }
template<> void CPersistContext::Transfer<CCharString>(CCharString& value) {
    const unsigned char* p=GetPLoadStream()->ReadConstData(1); CHECK(p!=0);currentToken=*p;transferred=&value;
}
void CDataOutputStream::WriteSLONG(long) { abort(); }
void CDataOutputStream::WriteUHUGE(unsigned __int64) { abort(); }
long CWorldMap::GetMapNumberFromMapUID(unsigned long uid) const {
    CHECK(this==&worldMap.get());++remaps; return uid==9?2:uid==10?-1:0;
}
void Runtime::Clear() { CHECK(this==receiver);++clearCount; }
void Runtime::SetGamePersistentSaveDataCompressed(long level,const void* bytes,unsigned long size,unsigned long expanded) {
    CHECK(this==receiver&&saves==scripts&&saves<5&&size<=7);
    Call& v=actual[saves++];v.level=level;v.size=size;v.expanded=expanded;CHECK((size!=0)==(bytes!=0)); if(size)memcpy(v.bytes,bytes,size);
}
void Runtime::SetGamePersistentScript(long level,const CCharString& script) {
    CHECK(this==receiver&&saves==scripts+1&&transferred==&script&&actual[scripts].level==level); actual[scripts++].token=currentToken;transferred=0;
}
typedef std::pair<const unsigned __int64,Runtime::CPersistedDeadEntity> DeadValue;
typedef std::_Rb_tree<unsigned __int64,DeadValue,std::_Select1st<DeadValue>,std::less<unsigned __int64>,std::allocator<DeadValue> > DeadTree;
template<>
std::pair<DeadTree::iterator,bool> DeadTree::insert_unique(const DeadValue& v) {
    CHECK(inserted<6&&v.first==v.second.UID&&v.second.GamePersistent);seen[inserted].uid=v.first;seen[inserted++].crc=v.second.SectionNameCRC;
    return std::pair<iterator,bool>(iterator(),true);
}
namespace {
void AddScript(Block& outer,unsigned long level,unsigned amount,unsigned token) {
    Block local;local.n=0;
    Call& exp=expected[expectedScripts++]; exp.level=level==9?2:level;exp.size=amount;exp.expanded=50+amount;exp.token=(unsigned char)token;
    if(level>=3)++expectedRemaps;
    local.U32(level);local.U32(amount);local.U32(exp.expanded);
    for(unsigned j=0;j<amount;++j)exp.bytes[j]=(unsigned char)(j*17+token);
    local.Add(exp.bytes,amount);local.Add(&exp.token,1);outer.U32(local.n);outer.Add(local.bytes,local.n);
}
void Run(unsigned shape,unsigned level,unsigned amount,unsigned deaths) {
    expectedScripts=saves=scripts=clearCount=contextCount=remaps=expectedRemaps=inserted=expectedDead=0;transferred=0;
    Block b;b.n=0;b.U32(shape==0?0:shape==1?0xfffffffful:shape==2?1:3);
    if(shape==2)AddScript(b,level,amount,7);
    if(shape==3){ b.U32(0); b.U32(0xfffffffful); AddScript(b,level,amount,90); }
    if(shape==4){ AddScript(b,level,amount,71); b.U32(0); AddScript(b,1,7-amount,130); }
    b.U32(deaths);
    for(unsigned k=0;k<deaths;++k) {
        const unsigned __int64 id=k==0?0:k==1?(((unsigned __int64)0x12345678ul<<32)|1ul):k==2?9:(((unsigned __int64)0x12345678ul<<32)|1ul);
        const unsigned long crc=0x6f000000ul+k;b.U64(id);b.U32(crc);
        if(id) {wanted[expectedDead].uid=id;wanted[expectedDead++].crc=crc;}
    }
    CMemoryDataInputStream stream;stream.OpenMemorySource(b.bytes,b.n);
    CPersistContext input(stream,true);
    Runtime instance;receiver=&instance;instance.LoadFromGameStateBinary(input);
    CHECK(clearCount==1&&contextCount==1+expectedScripts&&stream.GetPosition()==b.n);
    CHECK(saves==expectedScripts&&scripts==expectedScripts&&remaps==expectedRemaps&&inserted==expectedDead);
    for(unsigned i=0;i<expectedScripts;++i){const Call& e=expected[i];const Call& v=actual[i];
        CHECK(v.level==e.level&&v.size==e.size&&v.expanded==e.expanded&&v.token==e.token&&memcmp(v.bytes,e.bytes,e.size)==0);}
    for(unsigned j=0;j<expectedDead;++j)CHECK(seen[j].uid==wanted[j].uid&&seen[j].crc==wanted[j].crc);
}
}
int main() {
    const CWorldMap& (WorldCalls::*method)()const=&WorldCalls::Peek;
    unsigned char member[sizeof method]; memcpy(member, &method, sizeof member);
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
    CHECK(slot < sizeof worldTable / sizeof *worldTable);
    memcpy(worldTable + slot, member, sizeof(void*));
    PutPointer(game.bytes+0x24,world.bytes);PutPointer(world.bytes,worldTable);
    PutPointer(worldMap.bytes+0x20,maps);PutPointer(worldMap.bytes+0x24,maps+3);PutPointer(worldMap.bytes+0x28,maps+3);
    const unsigned levels[]={0,2,3,9,10,0xfffffffful};
    unsigned count=0;for(unsigned s=0;s!=5;++s)for(unsigned l=0;l!=6;++l)for(unsigned n=0;n!=8;++n)for(unsigned d=0;d!=5;++d){Run(s,levels[l],n,d);++count;}
    printf("00524ec0_TEST PASS (%u cases)\n",count);return 0;
}
