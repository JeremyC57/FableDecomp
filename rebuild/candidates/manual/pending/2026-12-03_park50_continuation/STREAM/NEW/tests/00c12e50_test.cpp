// Behaviour test for 0x00C12E50 CSoundEventManager::PlayEvent (R-WFM4-1 form): the row's defines and shared headers, the row body
// pasted verbatim below, and instrumented stubs for every external it calls (lock guard, bank lookups, StartEvent, block helpers,
// handle allocation, pool lock / unlock / pointer, the pooled request's ctor / Activate / block getters / Release / dtor, the voice
// parameters' Load and the stream reader). No test-local class: every object is the real header class.
// Flags: /EHsc
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
#include <new>
#include "libpk/CSoundEventManager.h"
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
#include "engine/LHA_CEventPlayOptions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
extern PKCCriticalSection g_settingsLock;        // 0x0143BB14

// ---- the row body, verbatim ----
int CSoundEventManager::PlayEvent(LHA::CBank& source, unsigned int position, unsigned int size, const LHA::CEventPlayOptions& settings)
{
    PKCProtectionInstance lock(&g_settingsLock);
    CStreamSoundBank& bank = static_cast<CStreamSoundBank&>(source);
    if (bank.m_pStream == 0)
        return -1;
    void* sample = bank.m_samples.FindByKey(&position);
    if (sample) {
        CDriver* driver = static_cast<CDriver*>(bank.m_drivers.FindByKey(&sample));
        if (driver) {
            CPKVoiceParams params;
            params.Load(settings);
            CSoundEvent* entry = StartEvent(driver, 0, &params, 0);
            if (entry)
                return entry->Index;
            return -1;
        }
    }
    long padding = bank.m_padding;
    unsigned long offset = GetStreamBlockOffset(bank.m_pStream, position);
    long tail = GetStreamBlockTail(bank.m_pStream, position, size);
    long handle = m_events.AllocateHandle(this, tail + offset + size, padding);
    if (handle < 0)
        return -1;
    m_events.Pool.Lock(handle);
    CPooledResource* request = new CPooledResource;
    long id = m_nextId++;
    request->m_id = id;
    request->m_handle = handle;
    request->m_flag = 0;
    request->m_pBank = &bank;
    request->m_offset = offset;
    request->m_tail = tail;
    request->m_size = size;
    request->m_key = position;
    request->m_padding = padding;
    request->m_params.Load(settings);
    request->Activate(this);
    if (!bank.m_pStream->Read(request->GetFirstBlock(), request->GetBlockCount(), offset + size,
                               m_events.Pool.GetPointerFromHandle(handle), request, StreamOwner)) {
        m_events.Pool.Unlock(handle);
        request->Release(this);
        delete request;
        return -1;
    }
    return id;
}

// ---- fixture state ----
static char g_log[512];
static int g_fail;
static void Log(const char* s) { strcat(g_log, s); }
static void Check(int ok, const char* what, int line) { if (!ok) { printf("FAIL line %d: %s (log %s)\n", line, what, g_log); g_fail = 1; } }
#define CHECK(x) Check((x) ? 1 : 0, #x, __LINE__)

PKCCriticalSection g_settingsLock;
static PKCCriticalSection g_otherLock;
static int g_depth;
static CSoundEventManager* g_manager;
static CStreamSoundBank* g_bank;
static CStreamBlockReader* g_stream;
static CSoundEvent* g_resident;
static const LHA::CEventPlayOptions* g_options;
static CPooledResource* g_request;
static void* g_sampleToken = (void*)0x5a17;
static CDriver* g_driverToken = (CDriver*)0xd17e;
static int g_haveSample, g_haveDriver, g_startEventResult, g_allocResult, g_readResult;
static unsigned long g_offset, g_firstBlock, g_blockCount;
static long g_tail;
static unsigned char g_buffer[64];
static long g_lockedHandle, g_unlockedHandle;
static CPKVoiceParams* g_loadedInto[2];
static int g_loads, g_created, g_destroyed, g_released;
static unsigned long g_readArgs[3];
static void* g_readBuffer; static CPooledResource* g_readRequest; static long g_readOwner;
static long g_allocBytes, g_allocPadding;
static int g_released_state;

PKCCriticalSection::PKCCriticalSection() {}
PKCCriticalSection::~PKCCriticalSection() {}
void PKCCriticalSection::Enter() {}
void PKCCriticalSection::Leave() {}
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0)
{ CHECK(section == &g_settingsLock); CHECK(g_depth == 0); ++g_depth; Log("L"); }
PKCProtectionInstance::~PKCProtectionInstance() { CHECK(m_pSection == &g_settingsLock); --g_depth; Log("U"); }

// lists: constructed normally, container work never reached
template <class T> void PKCTRList<T>::MorphToArray() { abort(); }
template <class T> void PKCTRList<T>::MorphToTree() { abort(); }
template <class T> T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template <class T> void PKCTRList<T>::Remove(T*) { abort(); }
template <class T> void PKCTRList<T>::Add(T*) { abort(); }
template <class T> void PKCTRList<T>::ForEach(void*) { abort(); }
template <class T> T* PKCTRList<T>::GetFirst() { abort(); return 0; }
template <class T> T* PKCTRList<T>::GetLast() { abort(); return 0; }
template <class T> T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template <class T> void PKCTRList<T>::Reserve(long) { abort(); }
template <class T> long PKCTRList<T>::GetCount() { abort(); return 0; }
CStreamBankLookup::CStreamBankLookup() : PKCTRList<void>(0) {}
int CStreamBankLookup::IsEqual(const void*, const void*) const { abort(); return 0; }
int CStreamBankLookup::IsLess(const void*, const void*) const { abort(); return 0; }
int CStreamBankLookup::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
int CStreamBankLookup::IsKeyLess(const void*, const void*) const { abort(); return 0; }
void CStreamBankLookup::TransferAllFrom(CStreamBankLookup*) { abort(); }
void* CStreamBankLookup::FindByKey(const void* key)
{
    CHECK(g_depth == 1);
    if (this == &g_bank->m_samples) { Log("S"); CHECK(*(const unsigned int*)key == 0x1234); return g_haveSample ? g_sampleToken : 0; }
    CHECK(this == &g_bank->m_drivers); Log("D"); CHECK(*(void* const*)key == g_sampleToken);
    return g_haveDriver ? (void*)g_driverToken : 0;
}
CSoundEventList::CSoundEventList() : PKCTRList<CSoundEvent>(0) {}
int CSoundEventList::IsEqual(const void*, const void*) const { abort(); return 0; }
int CSoundEventList::IsLess(const void*, const void*) const { abort(); return 0; }
int CSoundEventList::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
int CSoundEventList::IsKeyLess(const void*, const void*) const { abort(); return 0; }
void CSoundEventList::TransferAllFrom(CSoundEventList*) { abort(); }
CSoundEvent* CSoundEventList::FindByKey(const CSampleRef*) { abort(); return 0; }
CSoundEventSet::CSoundEventSet() : PKCTRList<CPooledResource>(0) {}
int CSoundEventSet::IsEqual(const void*, const void*) const { abort(); return 0; }
int CSoundEventSet::IsLess(const void*, const void*) const { abort(); return 0; }
int CSoundEventSet::IsKeyEqual(const void*, const void*) const { abort(); return 0; }
int CSoundEventSet::IsKeyLess(const void*, const void*) const { abort(); return 0; }
long CSoundEventSet::AllocateHandle(CSoundEventManager* manager, long bytes, long padding)
{ CHECK(g_depth == 1); CHECK(this == &g_manager->m_events); CHECK(manager == g_manager); g_allocBytes = bytes; g_allocPadding = padding; Log("A"); return g_allocResult; }
void CHandleBasedMemoryPool_012b4098::MoveResource(void*, long, void*, void*, unsigned long) { abort(); }
int CHandleBasedMemoryPool_012b4098::CanMoveResource(void*, long) { abort(); return 0; }
void CHandleBasedMemoryPool_012b4098::ValidateResource(void*) { abort(); }
void CHandleBasedMemoryPool_012b4098::Lock(long handle) { CHECK(this == &g_manager->m_events.Pool); g_lockedHandle = handle; Log("K"); }
void CHandleBasedMemoryPool_012b4098::Unlock(long handle) { CHECK(this == &g_manager->m_events.Pool); g_unlockedHandle = handle; Log("k"); }
void* CHandleBasedMemoryPool_012b4098::GetPointerFromHandle(long handle) { CHECK(this == &g_manager->m_events.Pool); CHECK(handle == g_lockedHandle); Log("P"); return g_buffer; }

// manager slots other than PlayEvent are never reached
void CSoundEventManager::AddToWorld(void*) { abort(); }
void CSoundEventManager::SetMember888(long) { abort(); }
void CSoundEventManager::EnableHRTFHemisphereMirroring(bool) { abort(); }
void CSoundEventManager::SetMember7cc(long) { abort(); }
void* CSoundEventManager::GetWorldSelection() { abort(); return 0; }
void* CSoundEventManager::FindInWorld(void*) { abort(); return 0; }
void CSoundEventManager::SetMember884(unsigned char) { abort(); }
void CSoundEventManager::SetWorldGain(float) { abort(); }
float CSoundEventManager::GetWorldGain() { abort(); return 0; }
int CSoundEventManager::SetOutputConfig(LHA::CEngine::EOutputConfigs) { abort(); return 0; }
int CSoundEventManager::IsWorldRunning() { abort(); return 0; }
long CSoundEventManager::SetWorldState(void*) { abort(); return 0; }
void CSoundEventManager::SetListenerFrame(const CSoundPosition*, const CSoundPosition*, const CSoundPosition*) { abort(); }
void CSoundEventManager::SetListenerPosition(const CSoundPosition*) { abort(); }
CSoundEvent* CSoundEventManager::StartEvent(CDriver* driver, long flags, const CPKVoiceParams* voice, long* eventId)
{
    CHECK(g_depth == 1); CHECK(this == g_manager); CHECK(driver == g_driverToken); CHECK(flags == 0); CHECK(eventId == 0);
    CHECK(g_loads == 1 && voice == g_loadedInto[0]); Log("E");
    return g_startEventResult ? g_resident : 0;
}

long* CSoundEvent::GetIndexSlot() { abort(); return 0; }
void CSoundEvent::ResetLevel(CSoundEventManager*) { abort(); }
void CSoundEvent::SetUserGain(CSoundEventManager*, float) { abort(); }
void CSoundEvent::SetPlaybackParameter(CSoundEventManager*, float) { abort(); }
void CSoundEvent::ResetPlaybackState(CSoundEventManager*) { abort(); }
void CSoundEvent::Set3DPosition(CSoundEventManager*, const CSoundPosition&) { abort(); }
void CSoundEvent::SetPositionParameters(CSoundEventManager*, float, float) { abort(); }
void CSoundEvent::ApplyPan(CSoundEventManager*, float) { abort(); }
bool CSoundEvent::GetPositionFlag(CSoundEventManager*) { abort(); return false; }

LHA::CBank::~CBank() {}
CStreamSoundBank::~CStreamSoundBank() {}
void CStreamSoundBank::DeleteMe() { abort(); }
unsigned int CStreamSoundBank::GetAudioDriverCount() { abort(); return 0; }
LHA::CDriver* CStreamSoundBank::GetAudioDriver(unsigned int) { abort(); return 0; }
void CStreamSoundBank::RemoveDeferredTriggerTable() { abort(); }
int CStreamSoundBank::GetDeferredTriggerParams(unsigned int, unsigned int&, unsigned int&) { abort(); return 0; }
bool CStreamSoundBank::SetBinaryLocation(const unsigned short*) { abort(); return false; }
LHA::CEventPlayOptions::CEventPlayOptions() {}

CPKVoiceParams::CPKVoiceParams() { memset(this, 0, sizeof(*this)); Log("C"); }
void CPKVoiceParams::Load(const LHA::CEventPlayOptions& options)
{ CHECK(g_depth == 1); CHECK(&options == g_options); if (g_loads < 2) g_loadedInto[g_loads] = this; ++g_loads; Log("O"); }

void CStreamBlockReader::Close() { abort(); }
unsigned long CStreamBlockReader::GetBlockSize() { abort(); return 0; }
bool CStreamBlockReader::Read(unsigned long first, unsigned long count, unsigned long bytes, void* buffer, CPooledResource* request, long owner)
{
    CHECK(g_depth == 1); CHECK(this == g_stream); g_readArgs[0] = first; g_readArgs[1] = count; g_readArgs[2] = bytes;
    g_readBuffer = buffer; g_readRequest = request; g_readOwner = owner; Log("R"); return g_readResult != 0;
}
unsigned long __fastcall GetStreamBlockOffset(CStreamBlockReader* stream, unsigned long position)
{ CHECK(stream == g_stream); CHECK(position == 0x1234); Log("o"); return g_offset; }
long __fastcall GetStreamBlockTail(CStreamBlockReader* stream, long position, long size)
{ CHECK(stream == g_stream); CHECK(position == 0x1234); CHECK(size == 0x300); Log("t"); return g_tail; }

long* CPooledResource::GetIndexSlot() { abort(); return 0; }
void CPooledResource::ResetLevel(CSoundEventManager*) { abort(); }
void CPooledResource::SetUserGain(CSoundEventManager*, float) { abort(); }
void CPooledResource::SetPlaybackParameter(CSoundEventManager*, float) { abort(); }
void CPooledResource::ResetPlaybackState(CSoundEventManager*) { abort(); }
void CPooledResource::Set3DPosition(CSoundEventManager*, const CSoundPosition&) { abort(); }
void CPooledResource::SetPositionParameters(CSoundEventManager*, float, float) { abort(); }
void CPooledResource::ApplyPan(CSoundEventManager*, float) { abort(); }
bool CPooledResource::GetPositionFlag(CSoundEventManager*) { abort(); return false; }
CPooledResource::CPooledResource() : m_handle(0), m_id(0), m_offset(0), m_tail(0), m_state(0), m_flag(0x77)
{ CHECK(g_depth == 1); g_request = this; ++g_created; Log("N"); }
CPooledResource::~CPooledResource() { CHECK(this == g_request); ++g_destroyed; Log("X"); }
void CPooledResource::Activate(CSoundEventManager* manager)
{
    CHECK(g_depth == 1); CHECK(manager == g_manager); CHECK(this == g_request);
    // every field is written before the request is activated
    CHECK(m_id == 41); CHECK(m_handle == 9); CHECK(m_flag == 0); CHECK(m_pBank == g_bank); CHECK(m_offset == g_offset);
    CHECK(m_tail == (unsigned long)g_tail); CHECK(m_size == 0x300); CHECK(m_key == 0x1234); CHECK(m_padding == 0x2c);
    CHECK(g_loads == 1 && g_loadedInto[0] == &m_params);
    m_state = 1; Log("V");
}
unsigned long CPooledResource::GetFirstBlock() { CHECK(this == g_request && m_state == 1); Log("F"); return g_firstBlock; }
unsigned long CPooledResource::GetBlockCount() { CHECK(this == g_request && m_state == 1); Log("B"); return g_blockCount; }
void CPooledResource::Release(CSoundEventManager* manager) { CHECK(manager == g_manager && this == g_request); g_released_state = m_state; ++g_released; Log("Z"); }

static CSoundEventManager s_manager;
static CStreamSoundBank s_bank;
static CStreamBlockReader s_stream;
static CSoundEvent s_resident;
static LHA::CEventPlayOptions s_options;

static int Run(int stream, int sample, int driver, int startOk, long alloc, int readOk)
{
    g_log[0] = 0; g_depth = 0; g_loads = g_created = g_destroyed = g_released = 0; g_loadedInto[0] = g_loadedInto[1] = 0;
    g_request = 0; g_lockedHandle = g_unlockedHandle = -7; g_readRequest = 0; g_released_state = -1;
    g_manager = &s_manager; g_bank = &s_bank; g_stream = &s_stream; g_resident = &s_resident; g_options = &s_options;
    g_haveSample = sample; g_haveDriver = driver; g_startEventResult = startOk; g_allocResult = alloc; g_readResult = readOk;
    g_offset = 0x34; g_tail = 0x4c; g_firstBlock = 0x91; g_blockCount = 3;
    s_bank.m_pStream = stream ? &s_stream : 0; s_bank.m_padding = 0x2c; s_resident.Index = 1729;
    s_manager.m_nextId = 41; s_manager.StreamOwner = 0x0e;
    int result = s_manager.PlayEvent(s_bank, 0x1234, 0x300, s_options);
    CHECK(g_depth == 0);
    return result;
}

int main()
{
    CHECK(offsetof(CStreamSoundBank, m_pStream) == 4); CHECK(offsetof(CStreamSoundBank, m_samples) == 0x38);
    CHECK(offsetof(CStreamSoundBank, m_padding) == 0x4c); CHECK(offsetof(CStreamSoundBank, m_drivers) == 0x50);
    CHECK(offsetof(CSoundEventManager, m_events) == 0x2c); CHECK(offsetof(CSoundEventManager, StreamOwner) == 0x7b8);
    CHECK(offsetof(CSoundEventManager, m_nextId) == 0x88c); CHECK(sizeof(CPooledResource) == 0x78);

    // 1. no stream: -1 under the lock, nothing else
    CHECK(Run(0, 1, 1, 1, 9, 1) == -1); CHECK(strcmp(g_log, "LU") == 0);
    // 2. resident sample with a driver: voice params loaded on the stack, StartEvent, event index returned
    CHECK(Run(1, 1, 1, 1, 9, 1) == 1729); CHECK(strcmp(g_log, "LSDCOEU") == 0); CHECK(g_created == 0 && s_manager.m_nextId == 41);
    CHECK(g_loadedInto[0] != 0);   // a stack CPKVoiceParams, not a pooled request (none was created)
    // 3. StartEvent refuses: -1, no stream fallback
    CHECK(Run(1, 1, 1, 0, 9, 1) == -1); CHECK(strcmp(g_log, "LSDCOEU") == 0); CHECK(g_created == 0);
    // 4. sample without a driver, and no sample at all: the streamed path; handle refused -> -1, nothing allocated
    CHECK(Run(1, 1, 0, 1, -1, 1) == -1); CHECK(strcmp(g_log, "LSDotAU") == 0); CHECK(g_created == 0 && s_manager.m_nextId == 41);
    CHECK(g_allocBytes == 0x4c + 0x34 + 0x300 && g_allocPadding == 0x2c);
    CHECK(Run(1, 0, 0, 1, -1, 1) == -1); CHECK(strcmp(g_log, "LSotAU") == 0);
    // 5. streamed read accepted: returns the new id, the request stays live, locked and activated. Retail evaluates the reader
    //    arguments right to left: pool pointer 0x00C1307C, block count 0x00C13095, first block 0x00C1309D, then Read (slot 1).
    //    "CN": the request constructor (stub) builds its embedded CPKVoiceParams first, as 0x00C266E0 does.
    CHECK(Run(1, 0, 0, 1, 9, 1) == 41); CHECK(strcmp(g_log, "LSotAKCNOVPBFRU") == 0);
    CHECK(s_manager.m_nextId == 42 && g_lockedHandle == 9 && g_unlockedHandle == -7);
    CHECK(g_created == 1 && g_destroyed == 0 && g_released == 0);
    CHECK(g_readArgs[0] == 0x91 && g_readArgs[1] == 3 && g_readArgs[2] == 0x34 + 0x300);
    CHECK(g_readBuffer == g_buffer && g_readRequest == g_request && g_readOwner == 0x0e);
    CHECK(g_request->m_state == 1 && g_request->m_id == 41);
    delete g_request;
    // 6. streamed read refused: unlock, release (still active), delete, -1; the id is still consumed
    CHECK(Run(1, 1, 0, 1, 9, 0) == -1); CHECK(strcmp(g_log, "LSDotAKCNOVPBFRkZXU") == 0);
    CHECK(s_manager.m_nextId == 42 && g_unlockedHandle == 9 && g_released == 1 && g_released_state == 1 && g_destroyed == 1);

    if (g_fail) { puts("00c12e50 FAIL"); return 1; }
    puts("00c12e50_TEST PASS");
    return 0;
}
