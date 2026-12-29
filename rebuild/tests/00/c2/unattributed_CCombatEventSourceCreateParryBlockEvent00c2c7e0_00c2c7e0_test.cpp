// Behaviour test for 0x00C2C7E0: no bank or an unknown group gives 0 and makes nothing; a known one gives a new channel that both parts of the system hear of, under the lock. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c2/unattributed_CCombatEventSourceCreateParryBlockEvent00c2c7e0_00c2c7e0.cpp"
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
int CSoundAtmos::Play(unsigned int, float, const LHA::CVector&, bool, bool) { return 0; }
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
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& bank)
{
    Log("Find"); for (long i = 0; i < this->GetCount(); ++i) if (*reinterpret_cast<V*>(reinterpret_cast<CSoundAtmosChannel*>(this->GetItemByIndex(i))->m_pGroup) == bank) return this->GetItemByIndex(i);
    return 0;
}
static PKCDeferredBank* NewSystem()      // the system as far as an atmosphere sees it: its two lists and the pointers
{
    PKCDeferredBank* system = static_cast<PKCDeferredBank*>(std::calloc(1, sizeof(PKCDeferredBank))); new (&system->m_atmospheres) CSoundAtmosList(0); new (&system->m_channels) CSoundAtmosBankChannelList(0);
    return system;
}
static int g_noMemory = 0; void* __cdecl operator new(unsigned int size) { return g_noMemory ? 0 : std::malloc(size); }
static CDriverGroup* g_group = 0; CDriverGroup* CStreamSoundBank::FindGroup(unsigned long number) { Log("FindGroup"); g_a[2] = this; g_n[0] = (long)number; return g_group; }
void CDispatcherA_00c2c7e0::Register(CEvent_00c2c7e0* channel) { Log("first"); g_a[3] = this; g_a[4] = channel; }  void CDispatcherB_00c2c7e0::Register(CEvent_00c2c7e0* channel) { Log("second"); g_a[5] = this; g_a[6] = channel; }
static int Check()
{
    PKCDeferredBank* system = NewSystem(); CSoundAtmos* atmos = new CSoundAtmos(system); g_log[0] = 0; g_nFreed = 0; static int bank, first, second; system->m_pResources = reinterpret_cast<CResourceRegistry*>(&first); system->m_pInstances = reinterpret_cast<CInstanceRegistry*>(&second);
    if (atmos->CSoundAtmos::NewChannel(*static_cast<LHA::CBank*>(0), 3, 2.5f) != 0 || !Said("( ) ")) return 1;
    if (atmos->CSoundAtmos::NewChannel(*reinterpret_cast<LHA::CBank*>(&bank), 3, 2.5f) != 0 || !Said("( FindGroup ) ") || g_a[2] != &bank || g_n[0] != 3) return 2;
    static int group; g_group = reinterpret_cast<CDriverGroup*>(&group);
    CSoundAtmosChannel* channel = static_cast<CSoundAtmosChannel*>(atmos->CSoundAtmos::NewChannel(*reinterpret_cast<LHA::CBank*>(&bank), 4, 2.5f));
    if (!channel || !Said("( FindGroup flags channel first second ) ") || g_n[0] != 4 || g_a[3] != &first || g_a[4] != channel || g_a[5] != &second || g_a[6] != channel) return 3;
    if (channel->m_pAtmos != atmos || channel->m_pGroup != g_group || g_f[0] != 2.5f) return 4;
    g_noMemory = 1; g_a[4] = g_a[6] = atmos; channel = static_cast<CSoundAtmosChannel*>(atmos->CSoundAtmos::NewChannel(*reinterpret_cast<LHA::CBank*>(&bank), 5, 2.5f)); g_noMemory = 0;
    if (channel || !Said("( FindGroup first second ) ") || g_a[4] != 0 || g_a[6] != 0) return 5;      // without memory both parts are still asked, with no channel
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c2c7e0 FAIL step %d\n", step); return 1; }
    std::printf("00c2c7e0_TEST PASS\n");
    return 0;
}
