#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_LOADFROMFILE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ2DVECTOR
#define FABLE_RETAIL_CDATAINPUTSTREAM_LOADGAME_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#include "engine/CRegion.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDataInputStream.h"

#include "engine/CRegionDef.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_LOADGAME_PASS24
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CDataInputStream.h"
#include "engine/CArray.h"
#include "fable_string.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>



namespace {
struct StringRecord {
    const CCharString* owner;
    char text[96];
};
StringRecord strings[32];
unsigned char serialized[1024];
unsigned int streamLength;
unsigned int firstChunk;
unsigned int splits;
bool valid = true;

StringRecord& lookup(const CCharString* object, bool create)
{
    for (unsigned int i = 0; i < 32; ++i) {
        if (strings[i].owner == object)
            return strings[i];
    }
    if (create) {
        for (unsigned int i = 0; i < 32; ++i) {
            if (!strings[i].owner) {
                strings[i].owner = object;
                strings[i].text[0] = 0;
                return strings[i];
            }
        }
    }
    abort();
}
}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataInputStream::CDataInputStream()
    : StreamPos(0), StreamSize(streamLength), CurrentSourcePtr(serialized),
      SourceChunkStreamPos(0), SourceChunkBytesRemaining(firstChunk) {}
void CDataInputStream::Close() {}
void CDataInputStream::SetPosition(unsigned long) { abort(); }
void CDataInputStream::ReadCompressed(void*,long) { abort(); }
void CDataInputStream::ReadZlibCompressed(void*,long) { abort(); }
CCharString CDataInputStream::ReadNullTerminatedString() { abort(); }
CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); }
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&,long&) { abort(); }
bool CDataInputStream::NeedsBufferedRead(long) { abort(); }
void CDataInputStream::InternalReadUnbuffered(unsigned char*,long) { abort(); }
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* dst, long n)
{
    if (n < 0 || StreamPos + n > streamLength) abort();
    memcpy(dst, serialized + StreamPos, n);
    StreamPos += n;
    CurrentSourcePtr = serialized + StreamPos;
    SourceChunkStreamPos = StreamPos;
    SourceChunkBytesRemaining = streamLength - StreamPos;
    ++splits;
}
CCharString::CCharString(const char* text, long count) : PStringData(0)
{
    StringRecord& item = lookup(this, true);
    if (count != -1 || strlen(text) >= sizeof(item.text)) abort();
    strcpy(item.text, text);
}
CCharString::CCharString(const CCharString& rhs) : PStringData(0)
{
    strcpy(lookup(this, true).text, lookup(&rhs, false).text);
}
CCharString::~CCharString() { lookup(this, false).owner = 0; }


CCharString::CCharString() : PStringData(0) { lookup(this, true); }
const CCharString& CCharString::operator=(const CCharString& rhs)
{
    if (this != &rhs) strcpy(lookup(this, false).text, lookup(&rhs, false).text);
    return *this;
}
#ifndef FABLE_FIXTURE_REAL_REGION_READERS
CCharString CDataInputStream::ReadPresizedString()
{
    const unsigned long length = ReadULONG();
    char bytes[96];
    if (length >= sizeof(bytes)) abort();
    if (length) Read(bytes, length);
    bytes[length] = 0;
    return CCharString(bytes, -1);
}
C2DVector CDataInputStream::Read2DVector()
{
    C2DVector v;
    v.X = ReadFloat(); v.Y = ReadFloat();
    return v;
}
#endif
CGameDefinitionManager::CGameDefinitionManager() {}
CGameDefinitionManager::~CGameDefinitionManager() {}
void CGameDefinitionManager::InitAndCompile() { abort(); }
CDefinitionManager::~CDefinitionManager() {}
void CIVCountedPointeeBase::Delete() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::UnloadResource() { abort(); }
CResource::CResource() {}
CResource::~CResource() {}
CFailedAllocationHandler::~CFailedAllocationHandler() {}
CResourceList::~CResourceList() {}
bool CResourceList::HandleFailedAllocation(unsigned long) { abort(); }
CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get()
{
    static CGameDefinitionManager manager;
    return manager;
}
static unsigned int definitions;
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& name) const
{
    return !strcmp(lookup(&name, false).text, "REGION_DEF") ? 7 : 0;
}
template<> bool CDefinitionManager::GetDef<CRegionDef>(long index, CDefPointer<const CRegionDef>* ptr) const
{
    if (index != 7 || !ptr) abort();
    ++definitions;
    return true;
}
template void std::vector<long>::resize(unsigned int,const long&);
static C2DVector exitLocations[2];
static unsigned int exitWrites;
namespace std {
template<> C2DVector& map<CCharString,C2DVector>::operator[](const CCharString& key)
{
    ++exitWrites;
    return exitLocations[!strcmp(lookup(&key, false).text, "east") ? 0 : 1];
}
}
CRegion::CRegion() {}
CRegion::~CRegion() {}
