// Behaviour test for 0x00C2A300: the entry that the list at +0x68 finds for the handle gets the gain at +0x160; without an entry nothing is written. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c2/CResourceRegistry_SetEntryValue_00c2a300.cpp"
#include "libpk/CResourceRegistry.h"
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
static CResourceWorld g_entry; static int g_nFound = 0;
void CResourceRegistry::ReleaseByKey(unsigned long handle) { Log("release"); g_a[0] = this; g_n[0] = (long)handle; }  void CResourceRegistry::ReleaseOwnerEntries(void* owner) { Log("maps"); g_a[0] = this; g_a[1] = owner; }
bool CResourceRegistry::HasEntry(unsigned long handle) { Log("has"); g_a[0] = this; g_n[0] = (long)handle; return handle == 7; }  void CInstanceRegistry::DestroyOwnerInstances(void* owner) { Log("playing"); g_a[2] = this; g_a[3] = owner; }
static unsigned long g_key = 0; typedef PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle> TIndex;
struct SIndex : public TIndex {
    SIndex() : TIndex(0) { }
    virtual CResourceWorld* FindByKey(const unsigned long& key) { ++g_nFound; g_key = key; return key == 7 ? &g_entry : 0; }
};
template <class T, class K, const K& (T::*Getter)() const> int PKCTRKeyedList<T, K, Getter>::IsEqual(const void*, const void*) const { return 0; }
template <class T, class K, const K& (T::*Getter)() const> int PKCTRKeyedList<T, K, Getter>::IsLess(const void*, const void*) const { return 0; }
template <class T, class K, const K& (T::*Getter)() const> int PKCTRKeyedList<T, K, Getter>::IsKeyEqual(const void*, const void*) const { return 0; }
template <class T, class K, const K& (T::*Getter)() const> int PKCTRKeyedList<T, K, Getter>::IsKeyLess(const void*, const void*) const { return 0; }
template <class T, class K, const K& (T::*Getter)() const> void PKCTRKeyedList<T, K, Getter>::TransferAllFrom(PKCTRList<T>*) { }
template <class T, class K, const K& (T::*Getter)() const> T* PKCTRKeyedList<T, K, Getter>::FindByKey(const K&) { return 0; }
static int Check()
{
    CResourceRegistry* maps = static_cast<CResourceRegistry*>(std::calloc(1, sizeof(CResourceRegistry))); new (&maps->m_byHandle) SIndex; std::memset(&g_entry, 0x55, sizeof(g_entry)); static CResourceWorld was; was = g_entry;
    maps->SetEntryValue(8, 0.5f); if (g_nFound != 1 || g_key != 8 || std::memcmp(&was, &g_entry, sizeof(was)) != 0) return 1;
    maps->SetEntryValue(7, 0.25f); was.m_gain = 0.25f; if (g_nFound != 2 || g_key != 7 || std::memcmp(&was, &g_entry, sizeof(was)) != 0 || reinterpret_cast<char*>(&g_entry.m_gain) - reinterpret_cast<char*>(&g_entry) != 0x160) return 2;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c2a300 FAIL step %d\n", step); return 1; }
    std::printf("00c2a300_TEST PASS\n");
    return 0;
}
