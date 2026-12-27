// Behaviour test for 0x00C2CBD0: a new atmosphere knows its system, has a list without channels and mixer settings, and is in the system's list; the steps, their order and the system read last; with exceptions also the unwinding. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"
static char g_log[512]; static void Log(const char* what) { std::strcat(g_log, what); std::strcat(g_log, " "); }
static int Said(const char* what) { int same = !std::strcmp(g_log, what); g_log[0] = 0; return same; }
static const void* g_a[8]; static float g_f[6]; static long g_n[4]; static int g_nLocks = 0;
int PKCContainer_00c17b70::IsArray() { return 0; }  int PKCContainer_00c17b70::IsTree() { return 0; }  void PKCContainer_00c17b70::MorphToArray(void*) { }  void PKCContainer_00c17b70::MorphToTree(void*) { }  void PKCContainer_00c17b70::Reserve(long) { }
void PKCContainer_00c17b70::Add(void*, void*) { }  void PKCContainer_00c17b70::Remove(void*, void*) { }  void* PKCContainer_00c17b70::Find(void*, const void*) { return 0; }  void* PKCContainer_00c17b70::FindByKey(void*, const void*) { return 0; }
void* PKCContainer_00c17b70::GetItemByIndex(long) { return 0; }  long PKCContainer_00c17b70::GetCount() { return 0; }  void* PKCContainer_00c17b70::GetFirst() { return 0; }  void* PKCContainer_00c17b70::GetLast() { return 0; }  void PKCContainer_00c17b70::ForEach(void*) { }
PKCContainer_00c17b70::~PKCContainer_00c17b70() { }
static void* g_freed = 0; static int g_nFreed = 0; static int g_nTrees = 0; static void* g_treeDead = 0; static void* g_allocator = 0; static long g_nRoom = -1;
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
struct SBox { void* items[8]; long count; };
#define BOX (reinterpret_cast<SBox*>(PAllocator))
// The constructor's three steps: 1 the tree of the channel list, 2 the mixer settings, 3 the system's list. A step can give the atmosphere another system, and in a build with exceptions it can throw.
static CSoundAtmos* g_active = 0; static PKCDeferredBank* g_newSystem[3]; static int g_throwAt = 0; static char g_steps[8];
static void Step(int number)
{
    if (!g_active) return;
    std::strcat(g_steps, number == 1 ? "1" : number == 2 ? "2" : "3"); if (number < 3 && g_newSystem[number]) g_active->m_pSystem = g_newSystem[number];
#ifdef _CPPUNWIND
    if (g_throwAt == number) throw number;
#endif
}
PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { g_allocator = allocator; PAllocator = reinterpret_cast<PKCTRAllocator*>(std::calloc(1, sizeof(SBox))); ++g_nTrees; Step(1); }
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
template <class T> void PKCTRList<T>::Add(T* item) { m_pImpl->Add(this, item); Step(3); }
template <class T> void PKCTRList<T>::ForEach(void* visitor) { m_pImpl->ForEach(visitor); }
template <class T> T* PKCTRList<T>::GetFirst() { return static_cast<T*>(m_pImpl->GetFirst()); }
template <class T> T* PKCTRList<T>::GetLast() { return static_cast<T*>(m_pImpl->GetLast()); }
template <class T> T* PKCTRList<T>::GetItemByIndex(long index) { return static_cast<T*>(m_pImpl->GetItemByIndex(index)); }
template <class T> void PKCTRList<T>::Reserve(long count) { m_pImpl->Reserve(count); }
template <class T> long PKCTRList<T>::GetCount() { return m_pImpl->GetCount(); }
void CRampedParam::SetImmediate(float value) { Log("SetImmediate"); g_a[0] = this; m_value = value; }
void CRampedParam::SetTarget(float target, float rate, float time) { Log("SetTarget"); g_a[0] = this; g_f[0] = target; g_f[1] = rate; g_f[2] = time; }
CFlagOverride::CFlagOverride() { Log("flags"); m_pitchMask = m_pitchValue = m_gainMask = m_gainValue = 0x5a5a; Step(2); }
void CFlagOverride::SetGainFaderSend(unsigned int, bool) { }
void CFlagOverride::SetPitchFaderSend(unsigned int, bool) { }
void PKCDeferredBank::DeleteAtmos(LHA::CAtmos* atmos) { Log("DeleteAtmos"); g_a[0] = this; g_a[1] = atmos; }
CSoundAtmos::~CSoundAtmos() { Log("~atmos"); }
void CSoundAtmos::DeleteMe() { }
LHA::CChannel* CSoundAtmos::NewChannel(LHA::CBank&, unsigned int, float) { return 0; }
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
    Log("Find"); for (long i = 0; i < this->GetCount(); ++i) if (*reinterpret_cast<V*>(this->GetItemByIndex(i)->m_pGroup) == bank) return this->GetItemByIndex(i);
    return 0;
}
static PKCDeferredBank* NewSystem()      // the system as far as an atmosphere sees it: its two lists and the pointers
{
    PKCDeferredBank* system = static_cast<PKCDeferredBank*>(std::calloc(1, sizeof(PKCDeferredBank))); new (&system->m_atmospheres) CSoundAtmosList(0); new (&system->m_channels) CSoundAtmosBankChannelList(0);
    return system;
}
static int Check()
{
    PKCDeferredBank* system = NewSystem(); g_allocator = system; g_log[0] = 0; g_nFreed = 0; int trees = g_nTrees; CSoundAtmos* atmos = new CSoundAtmos(system);
    if (atmos->m_pSystem != system || !Said("flags ") || g_nTrees != trees + 1 || g_allocator != 0 || atmos->m_channels.GetCount() != 0 || atmos->m_mixer.m_gainMask != 0x5a5a) return 1;
    if (system->m_atmospheres.GetCount() != 1 || system->m_atmospheres.GetFirst() != atmos || system->m_channels.GetCount() != 0) return 2;
    CSoundAtmos* second = new CSoundAtmos(system); if (system->m_atmospheres.GetCount() != 2 || system->m_atmospheres.GetItemByIndex(1) != second) return 3;
    for (int which = 0; which < 4; ++which)      // the constructor reads its system anew for the last step, and writes nothing outside the object
    {
        static double room[(sizeof(CSoundAtmos) + 47) / 8]; unsigned char* raw = reinterpret_cast<unsigned char*>(room); std::memset(raw, 0x31 + 17 * which, sizeof(room));
        PKCDeferredBank* systems[3] = { NewSystem(), NewSystem(), NewSystem() }; g_newSystem[1] = which & 1 ? systems[1] : 0; g_newSystem[2] = which & 2 ? systems[2] : 0; int last = which & 2 ? 2 : which & 1;
        g_active = reinterpret_cast<CSoundAtmos*>(raw + 16); g_steps[0] = 0; ::new (raw + 16) CSoundAtmos(systems[0]);
        if (std::strcmp(g_steps, "123") || g_active->m_pSystem != systems[last]) return 4;
        for (int i = 0; i < 3; ++i) if (systems[i]->m_atmospheres.GetCount() != (i == last) || (i == last && systems[i]->m_atmospheres.GetFirst() != g_active)) return 5;
        for (int j = 0; j < 16; ++j) if (raw[j] != 0x31 + 17 * which || raw[16 + sizeof(CSoundAtmos) + j] != 0x31 + 17 * which) return 6;
        g_active = 0;
    }
    g_newSystem[1] = g_newSystem[2] = 0;
#ifdef _CPPUNWIND
    for (g_throwAt = 1; g_throwAt < 4; ++g_throwAt)      // a step that throws: what is built already goes, the atmosphere itself is not destroyed
    {
        static double room[sizeof(CSoundAtmos) / 8 + 1]; PKCDeferredBank* own = NewSystem(); int caught = 0; trees = g_nTrees; g_log[0] = 0; g_steps[0] = 0; g_active = reinterpret_cast<CSoundAtmos*>(room);
        try { ::new (room) CSoundAtmos(own); } catch (int number) { caught = number; }
        if (caught != g_throwAt || std::strcmp(g_steps, g_throwAt == 1 ? "1" : g_throwAt == 2 ? "12" : "123") || std::strstr(g_log, "~atmos")) return 7;
        if (g_nTrees != trees + (g_throwAt == 1)) return 8;      // a tree whose own constructor throws has no destructor run
        g_active = 0;
    }
#endif
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c2cbd0 FAIL step %d\n", step); return 1; }
    std::printf("00c2cbd0_TEST PASS\n");
    return 0;
}
