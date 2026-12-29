// Behaviour test for 0x00C2CAD0: each call takes the next handle of the event manager and passes a copy of the position; the answer comes back. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c2/unattributed_CreateInstance00c2cad0_00c2cad0.cpp"
static char g_log[512]; static void Log(const char* what) { std::strcat(g_log, what); std::strcat(g_log, " "); }
static int Said(const char* what) { int same = !std::strcmp(g_log, what); g_log[0] = 0; return same; }
static const void* g_a[8]; static float g_f[6]; static long g_n[4]; static int g_nLocks = 0;
PKCCriticalSection::PKCCriticalSection() { }  PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_soundSystemLock;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { m_pSection = section; m_tick = 0; if (section == &g_soundSystemLock) { Log("("); ++g_nLocks; } }
PKCProtectionInstance::~PKCProtectionInstance() { Log(")"); --g_nLocks; }
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
static void* g_freed = 0; static int g_nFreed = 0; static int g_nTrees = 0; static void* g_treeDead = 0; static void* g_allocator = 0; static long g_nRoom = -1;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
struct SBox { void* items[8]; long count; };
#define BOX (reinterpret_cast<SBox*>(PAllocator))
PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { g_allocator = allocator; PAllocator = reinterpret_cast<PKCTRAllocator*>(std::calloc(1, sizeof(SBox))); ++g_nTrees; }
PKCTRRedblackTree::~PKCTRRedblackTree() { g_treeDead = this; --g_nTrees; }
int PKCTRRedblackTree::IsArray() { return 0; }  int PKCTRRedblackTree::IsTree() { return 1; }  void PKCTRRedblackTree::MorphToArray(void*) { }  void PKCTRRedblackTree::MorphToTree(void*) { }
void PKCTRRedblackTree::Reserve(long count) { g_nRoom = count; }  void PKCTRRedblackTree::Add(void*, void* item) { BOX->items[BOX->count++] = item; }
void PKCTRRedblackTree::Remove(void*, void* item)
{
    for (long i = 0; i < BOX->count; ++i)
        if (BOX->items[i] == item) { for (long j = i + 1; j < BOX->count; ++j) BOX->items[j - 1] = BOX->items[j]; --BOX->count; return; }
}
void* PKCTRRedblackTree::Find(void*, const void*) { return 0; }  void* PKCTRRedblackTree::FindByKey(void*, const void*) { return 0; }
void* PKCTRRedblackTree::GetItemByIndex(long index) { return index >= 0 && index < BOX->count ? BOX->items[index] : 0; }  long PKCTRRedblackTree::GetCount() { return BOX->count; }
void* PKCTRRedblackTree::GetFirst() { return BOX->count ? BOX->items[0] : 0; }  void* PKCTRRedblackTree::GetLast() { return 0; }  void PKCTRRedblackTree::ForEach(void*) { }
template <class T> void PKCTRList<T>::MorphToArray() { }
template <class T> void PKCTRList<T>::MorphToTree() { }
template <class T> T* PKCTRList<T>::Find(const T*) { return 0; }
template <class T> void PKCTRList<T>::Remove(T* item) { m_pImpl->Remove(this, item); }
template <class T> void PKCTRList<T>::Add(T* item) { m_pImpl->Add(this, item); }
template <class T> void PKCTRList<T>::ForEach(void* visitor) { m_pImpl->ForEach(visitor); }
template <class T> T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }
template <class T> T* PKCTRList<T>::GetLast() { return static_cast<T*>(m_pImpl->GetLast()); }
template <class T> T* PKCTRList<T>::GetItemByIndex(long index) { return static_cast<T*>(m_pImpl->GetItemByIndex(index)); }
template <class T> void PKCTRList<T>::Reserve(long count) { m_pImpl->Reserve(count); }
template <class T> long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }
void CRampedParam::SetImmediate(float value) { Log("SetImmediate"); g_a[0] = this; m_value = value; }
void CRampedParam::SetTarget(float target, float rate, float time) { Log("SetTarget"); g_a[0] = this; g_f[0] = target; g_f[1] = rate; g_f[2] = time; }
CFlagOverride::CFlagOverride() { Log("flags"); m_pitchMask = m_pitchValue = m_gainMask = m_gainValue = 0x5a5a; }
void CFlagOverride::SetGainFaderSend(unsigned int, bool) { }
void CFlagOverride::SetPitchFaderSend(unsigned int, bool) { }
void PKCDeferredBank::DeleteAtmos(LHA::CAtmos* atmos) { Log("DeleteAtmos"); g_a[0] = this; g_a[1] = atmos; }
CSoundAtmos::CSoundAtmos(PKCDeferredBank* system) : m_pSystem(system), m_channels(0) { }
CSoundAtmos::~CSoundAtmos() { Log("~atmos"); }
void CSoundAtmos::DeleteMe() { }
LHA::CChannel* CSoundAtmos::NewChannel(LHA::CBank&, unsigned int, float) { return 0; }
unsigned int CSoundAtmos::GetChannelCount() { return 0; }
LHA::CChannel* CSoundAtmos::GetChannel(unsigned int) { return 0; }
LHA::CMixerConfiguration* CSoundAtmos::GetMixerConfiguration() { return 0; }
int CSoundAtmos::AddToMapSystem(unsigned int, float, float, float, float, float) { return 0; }
void CSoundAtmos::DeleteChannel(LHA::CChannel* channel) { Log("DeleteChannel"); g_a[0] = this; g_a[1] = channel; m_channels.Remove(static_cast<CSoundAtmosChannel*>(channel)); if (m_pSystem) m_pSystem->m_channels.Remove(static_cast<CSoundAtmosChannel*>(channel)); }
CSoundAtmosChannel::CSoundAtmosChannel(CSoundAtmos* atmos, CDriverGroup* group, float gain) : m_pAtmos(atmos), m_pGroup(group) { Log("channel"); g_f[0] = gain; }
CSoundAtmosChannel::~CSoundAtmosChannel() { Log("~channel"); }
void CSoundAtmosChannel::DeleteMe() { }
void CSoundAtmosChannel::SetGain(float, float) { }
LHA::CMixerConfiguration* CSoundAtmosChannel::GetMixerConfiguration() { return 0; }
template <class T> void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class V, const V& (T::*Getter)() const> void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }
template <class T> int PKCTRUnkeyedList<T>::IsEqual(const void*, const void*) const { return 0; }
template <class T> int PKCTRUnkeyedList<T>::IsLess(const void*, const void*) const { return 0; }
template <class T> int PKCTRUnkeyedList<T>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T> int PKCTRUnkeyedList<T>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T, class V, const V& (T::*Getter)() const> int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void*, const void*) const { return 0; }
static void* GroupOf(CSoundAtmosChannel* channel) { return channel->m_pGroup; }     // only a channel has a group
static void* GroupOf(void*) { return 0; }
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& bank)
{
    Log("Find"); for (long i = 0; i < this->GetCount(); ++i) if (GroupOf(this->GetItemByIndex(i)) && *reinterpret_cast<V*>(GroupOf(this->GetItemByIndex(i))) == bank) return this->GetItemByIndex(i);
    return 0;
}
static PKCDeferredBank* NewSystem()      // the system as far as an atmosphere sees it: its two lists and the pointers
{
    PKCDeferredBank* system = static_cast<PKCDeferredBank*>(std::calloc(1, sizeof(PKCDeferredBank))); new (&system->m_atmospheres) CSoundAtmosList(0); new (&system->m_channels) CSoundAtmosBankChannelList(0);
    return system;
}
long CInstanceRegistry::CreateInstance(CSoundAtmos* atmos, long handle, long id, float gain, const LHA::CVector* position, bool a, bool b) { Log("play"); g_a[0] = this; g_a[1] = atmos; g_a[2] = position; g_n[0] = handle; g_n[1] = (long)id; g_n[2] = a; g_n[3] = b; g_f[0] = gain; g_f[1] = position->X; g_f[2] = position->Y; g_f[3] = position->Z; return 78; }
static int Check()
{
    PKCDeferredBank* system = NewSystem(); CSoundAtmos* atmos = new CSoundAtmos(system); g_log[0] = 0; g_nFreed = 0; static int part; system->m_pInstances = reinterpret_cast<CInstanceRegistry*>(&part);
    static char sound[0x84], events[0x890]; *reinterpret_cast<void**>(sound + 0x38) = events; *reinterpret_cast<long*>(events + 0x88c) = 41; system->m_pSoundSystem = reinterpret_cast<CSoundSystem*>(sound);
    LHA::CVector place; place.X = 1.5f; place.Y = -2.0f; place.Z = 3.0f;
    if (atmos->CSoundAtmos::Play(6, 0.5f, place, true, false) != 78 || !Said("( play ) ") || g_a[0] != &part || g_a[1] != atmos || g_n[0] != 41 || g_n[1] != 6 || g_n[2] != 1 || g_n[3] != 0) return 1;
    if (g_f[0] != 0.5f || g_f[1] != 1.5f || g_f[2] != -2.0f || g_f[3] != 3.0f || g_a[2] == &place) return 2;
    atmos->CSoundAtmos::Play(6, 0.5f, place, false, true); if (g_n[0] != 42 || g_n[2] != 0 || g_n[3] != 1 || *reinterpret_cast<long*>(events + 0x88c) != 43) return 3;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c2cad0 FAIL step %d\n", step); return 1; }
    std::printf("00c2cad0_TEST PASS\n");
    return 0;
}
