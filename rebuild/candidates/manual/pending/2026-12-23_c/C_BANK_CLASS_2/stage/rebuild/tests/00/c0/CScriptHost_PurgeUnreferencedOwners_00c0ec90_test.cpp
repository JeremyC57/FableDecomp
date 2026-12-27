// Behaviour test for 0x00C0EC90: while the bank's +0x48 is set, the samples without a reference are deleted, the first one first; the others keep their order. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c0/CScriptHost_PurgeUnreferencedOwners_00c0ec90.cpp"
static char g_log[512]; static void Log(const char* what) { std::strcat(g_log, what); std::strcat(g_log, " "); }
static int Said(const char* what) { int same = !std::strcmp(g_log, what); if (!same) std::printf("[%s] ", g_log); g_log[0] = 0; return same; }
static char* g_base = 0; static void At(const char* what, const void* where) { char s[64]; std::sprintf(s, "%s:%lx", what, (unsigned long)((const char*)where - g_base)); Log(s); }
static const void* g_a[8]; static long g_n[8]; static int g_nLocks = 0; static void* g_freed = 0; static int g_nFreed = 0; static size_t g_size = 0; static long g_mode[4]; static int g_nMode = 0; static void* g_allocator = &g_base;
void* __cdecl operator new(size_t size) { g_size = size; return std::calloc(1, size); }
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
PKCTRMorphable::PKCTRMorphable(long mode) { Implementation = reinterpret_cast<PKCContainer_00c17b70*>(std::calloc(1, 0x80)); g_mode[g_nMode++ & 3] = mode; }
struct SBox { void* items[16]; long count; };
#define THEBOX (reinterpret_cast<SBox*>(Implementation))
PKCTRMorphable::~PKCTRMorphable() { At("~list", this); }
int PKCTRMorphable::IsArray() { return 0; }  int PKCTRMorphable::IsTree() { return 0; }  void PKCTRMorphable::MorphToArray(void* owner) { At("array", owner); }  void PKCTRMorphable::MorphToTree(void* owner) { At("tree", owner); }  void PKCTRMorphable::Reserve(long) { }
void PKCTRMorphable::Add(void*, void* item) { THEBOX->items[THEBOX->count++] = item; }
void PKCTRMorphable::Remove(void*, void* item)
{
    for (long i = 0; i < THEBOX->count; ++i)
        if (THEBOX->items[i] == item) { for (long j = i + 1; j < THEBOX->count; ++j) THEBOX->items[j - 1] = THEBOX->items[j]; --THEBOX->count; return; }
}
void* PKCTRMorphable::Find(void*, const void*) { return 0; }  void* PKCTRMorphable::FindByKey(void*, const void*) { return 0; }  void* PKCTRMorphable::GetItemByIndex(long index) { return index < THEBOX->count ? THEBOX->items[index] : 0; }
long PKCTRMorphable::GetCount() { return THEBOX->count; }  void* PKCTRMorphable::GetFirst() { return THEBOX->count ? THEBOX->items[0] : 0; }  void* PKCTRMorphable::GetLast() { return 0; }
void PKCTRMorphable::ForEach(void* visitor) { for (long i = 0; i < THEBOX->count; ++i) { } }
PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { g_allocator = allocator; PAllocator = reinterpret_cast<PKCTRAllocator*>(std::calloc(1, 0x80)); }
PKCTRRedblackTree::~PKCTRRedblackTree() { At("~list", this); }
int PKCTRRedblackTree::IsArray() { return 0; }  int PKCTRRedblackTree::IsTree() { return 0; }  void PKCTRRedblackTree::MorphToArray(void* owner) { At("array", owner); }  void PKCTRRedblackTree::MorphToTree(void* owner) { At("tree", owner); }  void PKCTRRedblackTree::Reserve(long) { }
void PKCTRRedblackTree::Add(void*, void* item) { (reinterpret_cast<SBox*>(PAllocator))->items[(reinterpret_cast<SBox*>(PAllocator))->count++] = item; }
void PKCTRRedblackTree::Remove(void*, void* item)
{
    for (long i = 0; i < (reinterpret_cast<SBox*>(PAllocator))->count; ++i)
        if ((reinterpret_cast<SBox*>(PAllocator))->items[i] == item) { for (long j = i + 1; j < (reinterpret_cast<SBox*>(PAllocator))->count; ++j) (reinterpret_cast<SBox*>(PAllocator))->items[j - 1] = (reinterpret_cast<SBox*>(PAllocator))->items[j]; --(reinterpret_cast<SBox*>(PAllocator))->count; return; }
}
void* PKCTRRedblackTree::Find(void*, const void*) { return 0; }  void* PKCTRRedblackTree::FindByKey(void*, const void*) { return 0; }  void* PKCTRRedblackTree::GetItemByIndex(long index) { return index < (reinterpret_cast<SBox*>(PAllocator))->count ? (reinterpret_cast<SBox*>(PAllocator))->items[index] : 0; }
long PKCTRRedblackTree::GetCount() { return (reinterpret_cast<SBox*>(PAllocator))->count; }  void* PKCTRRedblackTree::GetFirst() { return (reinterpret_cast<SBox*>(PAllocator))->count ? (reinterpret_cast<SBox*>(PAllocator))->items[0] : 0; }  void* PKCTRRedblackTree::GetLast() { return 0; }
void PKCTRRedblackTree::ForEach(void* visitor) { for (long i = 0; i < (reinterpret_cast<SBox*>(PAllocator))->count; ++i) { } }
template <class T> void PKCTRList<T>::MorphToArray() { m_pImpl->MorphToArray(this); }
template <class T> void PKCTRList<T>::MorphToTree() { m_pImpl->MorphToTree(this); }
template <class T> T* PKCTRList<T>::Find(const T*) { return 0; }
template <class T> void PKCTRList<T>::Remove(T* item) { m_pImpl->Remove(this, item); }
template <class T> void PKCTRList<T>::Add(T* item) { m_pImpl->Add(this, item); }
template <class T> void PKCTRList<T>::ForEach(void* visitor) { m_pImpl->ForEach(visitor); }
template <class T> T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }
template <class T> T* PKCTRList<T>::GetLast() { return static_cast<T*>(m_pImpl->GetLast()); }
template <class T> T* PKCTRList<T>::GetItemByIndex(long index) { return static_cast<T*>(m_pImpl->GetItemByIndex(index)); }
template <class T> void PKCTRList<T>::Reserve(long count) { m_pImpl->Reserve(count); }
template <class T> long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key) { for (long i = 0; i < this->GetCount(); ++i) if (!std::memcmp(&(this->GetItemByIndex(i)->*Getter)(), &key, sizeof(V))) return this->GetItemByIndex(i);  return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key) { for (long i = 0; i < this->GetCount(); ++i) if (!std::memcmp(&(this->GetItemByIndex(i)->*Getter)(), &key, sizeof(V))) return this->GetItemByIndex(i);  return 0; }

void CStreamSoundBank::RemoveDeferredTriggerTable() { }
static CSample* g_deleted[8]; static int g_nDeleted = 0;
bool CSample::IsUnreferenced() const { return m_references == 0; }
void CStreamSoundBank::DeleteSample(CSample* sample)    // the real one deletes the sample's drivers and the sample, whose destructor leaves the array
{
    g_deleted[g_nDeleted++] = sample;
    for (unsigned long i = 0; i < (unsigned long)m_samples.m_count; ++i)
        if (m_samples.m_data[i] == sample) { for (unsigned long j = i + 1; j < (unsigned long)m_samples.m_count; ++j) m_samples.m_data[j - 1] = m_samples.m_data[j]; --m_samples.m_count; return; }
}
CStreamSoundBank::CStreamSoundBank(CSoundSystem* system) : m_bufferedSamples(1), m_drivers(1), m_deferredTriggers(1), m_groups(0) { Log("bank"); m_pStream = 0; m_pSystem = system; }
CStreamSoundBank::~CStreamSoundBank() { At("~bank", this); }
void CStreamSoundBank::DeleteMe() { }
unsigned int CStreamSoundBank::GetAudioDriverCount() { return 0; }
LHA::CDriver* CStreamSoundBank::GetAudioDriver(unsigned int) { return 0; }
int CStreamSoundBank::GetDeferredTriggerParams(unsigned int, unsigned int&, unsigned int&) { return 0; }
bool CStreamSoundBank::SetBinaryLocation(const unsigned short*) { return false; }
void CStreamSoundBank::DeleteAllGroups() { At("groups", this); }
void CStreamSoundBank::DeleteAllDrivers() { At("drivers", this); }
void CStreamSoundBank::DeleteAllSamples() { At("samples", this); }
CDriver* CStreamSoundBank::GetDriver(unsigned long index) { Log("driver"); return m_drivers.GetItemByIndex((long)index); }
unsigned long CStreamSoundBank::GetAlignment() const { Log("alignment"); return 0x300; }
void CStreamSoundBank::Lock() { Log("bank.Lock"); }
void CStreamSoundBank::Unlock() { Log("bank.Unlock"); }
CItemDispatcher::CItemDispatcher() : m_items(7), m_names(7) { At("items", this); g_nMode = 0; }
CItemDispatcher::~CItemDispatcher() { At("~items", this); }
CSample::CSample(CStreamSoundBank* bank, const CAudioFormat& format) { Log("sample"); m_pHost = bank; g_a[7] = &format; }
CSample::~CSample() { Log("~sample"); }
long CSample::ReadIntoBuffer(CSoundEventManager*, CStreamBuffer*) { return 0; }
long CSample::GetHeaderSize() { return 0; }
long CSample::GetStreamPosition() { return 0; }
CStreamedSample::CStreamedSample(CStreamSoundBank* bank, unsigned long position, const CAudioFormat& format) : CSample(bank, format), m_position(position) { Log("streamed"); }
CStreamedSample::~CStreamedSample() { Log("~CStreamedSample"); }
long CStreamedSample::ReadIntoBuffer(CSoundEventManager*, CStreamBuffer*) { return 0; }
long CStreamedSample::CopyData(void*) { return 0; }
long CStreamedSample::IsStreamed() { return 0; }
long CStreamedSample::IsCompressed() { return 0; }
long CStreamedSample::GetStreamPosition() { return 0; }
CBufferedSample::CBufferedSample(CStreamSoundBank* bank, unsigned long position, long headerSize, long compressed, const CAudioFormat& format) : CSample(bank, format), m_compressed(compressed), m_headerSize(headerSize), m_position(position) { Log("buffered"); }
CBufferedSample::~CBufferedSample() { Log("~CBufferedSample"); }
long CBufferedSample::CopyData(void*) { return 0; }
long CBufferedSample::IsStreamed() { return 0; }
long CBufferedSample::IsCompressed() { return 0; }
long CBufferedSample::GetHeaderSize() { return 0; }
long CBufferedSample::GetStreamPosition() { return 0; }
unsigned long CStreamedSample::GetAlignedPosition() { return 0x1a00; }
unsigned long CStreamedSample::GetFirstBlock() { return 11; }
unsigned long CStreamedSample::GetBlockCount() { return 22; }
unsigned long CStreamedSample::GetReadLength() { return 33; }
CSoundPlayParameters::CSoundPlayParameters() { }
CDriver::CDriver(CSample* sample, const CSoundPlayParameters& params) : m_pSample(sample) { Log("play"); g_a[6] = &params; }
CDriver::~CDriver() { }
int CDriver::CalculateNumBytesToHold16BitData() { return 0; }
int CDriver::SyncLoad16BitData(void*, unsigned int&, unsigned int&) { return 0; }
int CDriver::GetNumChannels() { return 0; }
int CDriver::GetSampleRate() { return 0; }
float CDriver::GetApproxDurationInSecs() { return 0; }
LHA::CBank::~CBank() { }
static CStreamSoundBank* NewBank()      // a bank as its members see it: the lists are built, the rest is zero
{
    CStreamSoundBank* bank = static_cast<CStreamSoundBank*>(std::calloc(1, sizeof(CStreamSoundBank))); g_base = (char*)bank;
    new (&bank->m_bufferedSamples) CBufferedSampleList(1); new (&bank->m_drivers) CDriverList(1); new (&bank->m_deferredTriggers) CDeferredTriggerList(1); new (&bank->m_groups) CDriverGroupList(0); g_nMode = 0;
    return bank;
}
static CDriver* AddDriver(CStreamSoundBank* bank) { CDriver* driver = static_cast<CDriver*>(std::calloc(1, sizeof(CDriver))); bank->m_drivers.Add(driver); return driver; }
static int Check()
{
    CStreamSoundBank* bank = NewBank(); CSample* sample[5]; CSample* array[5];
    for (int i = 0; i < 5; ++i) { sample[i] = array[i] = static_cast<CSample*>(std::calloc(1, sizeof(CSample))); sample[i]->m_references = (unsigned short)(i == 1 || i == 4); }
    bank->m_samples.m_data = array; bank->m_samples.m_count = 5; bank->m_bDeferred = 0;
    bank->DeleteUnreferencedSamples();                  // the flag is off
    if (g_nDeleted != 0 || bank->m_samples.m_count != 5) return 1;
    bank->m_bDeferred = 1;
    bank->DeleteUnreferencedSamples();
    if (g_nDeleted != 3 || bank->m_samples.m_count != 2 || array[0] != sample[1] || array[1] != sample[4]) return 2;
    if (g_deleted[0] != sample[0] || g_deleted[1] != sample[2] || g_deleted[2] != sample[3]) return 3;
    bank->DeleteUnreferencedSamples();                  // nothing left to delete
    if (g_nDeleted != 3) return 4;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c0ec90 FAIL step %d\n", step); return 1; }
    std::printf("00c0ec90_TEST PASS\n");
    return 0;
}
