"""tests.py : (tree root, after edit.py's sources) tests that run the rows' own code; the shared parts come from ATMOS_1/tests.py"""
import os,re,glob
EE=os.path.dirname(os.path.abspath(__file__)); t=open(EE+'/../ATMOS_1/tests.py').read(); t=t[:t.index('listrows(); atmos()')].replace("AA=os.path.dirname(os.path.abspath(__file__));","AA=EE;"); exec(t)
REGS='''static CResourceEntry g_entry; static int g_nFound = 0;
void CResourceRegistry::ReleaseByKey(unsigned long handle) { Log("release"); g_a[0] = this; g_n[0] = (long)handle; }  void CResourceRegistry::ReleaseOwnerEntries(void* owner) { Log("maps"); g_a[0] = this; g_a[1] = owner; }
bool CResourceRegistry::HasEntry(unsigned long handle) { Log("has"); g_a[0] = this; g_n[0] = (long)handle; return handle == 7; }  void CInstanceRegistry::DestroyOwnerInstances(void* owner) { Log("playing"); g_a[2] = this; g_a[3] = owner; }
'''
SETV='void CResourceRegistry::SetEntryValue(unsigned long handle, float gain) { Log("gain"); g_a[0] = this; g_n[0] = (long)handle; g_f[0] = gain; }\n'
NS='    PKCDeferredBank* system = NewSystem(); CResourceRegistry* maps = static_cast<CResourceRegistry*>(std::malloc(sizeof(CResourceRegistry))); std::memset(maps, 0x55, sizeof(CResourceRegistry)); system->m_pResources = maps; system->m_pInstances = static_cast<CInstanceRegistry*>(std::malloc(4)); static unsigned char before[sizeof(CResourceRegistry)]; std::memcpy(before, maps, sizeof(before)); g_log[0] = 0;\n'
SAME='std::memcmp(before, maps, sizeof(before)) == 0'
def B(a,what,chk,pre=REGS+SETV): A(a,what,NS+chk,pre)
Q='system->PKCDeferredBank::'
def tests():
    B('00c14b20','UpdateMaps sets the flag at +4 of the map system, under the lock, and nothing else.','    maps->m_bDirty = false; before[4] = 1; %sUpdateMaps(); if (!Said("( ) ") || !(%s)) return 1;\n'%(Q,SAME))
    for a,n,f in(('00c14b50','MuteMaps','m_bMuted'),('00c14bc0','FreezeMaps','m_bFrozen')):
        o={'m_bMuted':0xcc,'m_bFrozen':0xcd}[f]
        B(a,'%s stores a new state and marks the maps as changed; the state it already has changes nothing.'%n,'''    maps->%s = false; maps->m_bDirty = false; before[%d] = 0; before[4] = 0; %s%s(false); if (!Said("( ) ") || !(%s)) return 1;
    before[%d] = 1; before[4] = 1; %s%s(true); if (!Said("( ) ") || !(%s)) return 2;
    maps->m_bDirty = false; before[4] = 0; %s%s(true); if (!Said("( ) ") || !(%s)) return 3;
    before[%d] = 0; before[4] = 1; %s%s(false); if (!Said("( ) ") || !(%s)) return 4;
'''%(f,o,Q,n,SAME,o,Q,n,SAME,Q,n,SAME,o,Q,n,SAME))
    B('00c14930','the flag at +0xce of the map system takes the value, and nothing else changes.','    before[0xce] = 1; %sSetMapSFXRangeOverrides(true); if (!Said("( ) ") || !(%s)) return 1;\n    before[0xce] = 0; %sSetMapSFXRangeOverrides(false); if (!Said("( ) ") || !(%s)) return 2;\n'%(Q,SAME,Q,SAME))
    B('00c14820','the time goes to +0xc8 of the map system, and nothing else changes.','    float time = 2.5f; std::memcpy(before + 0xc8, &time, 4); %sSetMapBlendTime(time); if (!Said("( ) ") || !(%s)) return 1;\n'%(Q,SAME))
    B('00c148c0','the handle and the gain go to the map system, under the lock.','    %sSetMapHandleGain(0x80000003UL, 0.75f); if (!Said("( gain ) ") || g_a[0] != maps || g_n[0] != (long)0x80000003UL || g_f[0] != 0.75f) return 1;\n'%Q)
    B('00c14970','the map system is asked for the handle, under the lock, and its answer comes back.','    if (%sIsMapHandleActive(7) != true || !Said("( has ) ") || g_a[0] != maps || g_n[0] != 7) return 1;\n    if (%sIsMapHandleActive(8) != false || !Said("( has ) ") || g_n[0] != 8) return 2;\n'%(Q,Q))
    B('00c149e0','the map system releases the handle, under the lock.','    %sRemoveMapHandle(9); if (!Said("( release ) ") || g_a[0] != maps || g_n[0] != 9) return 1;\n'%Q)
    for a,n,o in(('00c14860','SetSFXDampingDistance',0x9c),('00c14890','SetSFXDampingWeight',0xa0)):
        B(a,'the value goes to +0x%x of the system, under the lock, and nothing else changes.'%o,'    static unsigned char mine[sizeof(PKCDeferredBank)]; float value = 2.5f; std::memcpy(mine, system, sizeof(mine)); std::memcpy(mine + 0x%x, &value, 4);\n    %s%s(value); if (!Said("( ) ") || std::memcmp(mine, system, sizeof(mine)) != 0) return 1;\n'%(o,Q,n))
    for a,n,o in(('00c147f0','GetGeneralMixerConfiguration',0x78),('00c14800','GetAmbientMixerConfiguration',0x84),('00c14810','GetSFXMixerConfiguration',0x90)):
        B(a,'the settings are the member at +0x%x.'%o,'    if (reinterpret_cast<char*>(%s%s()) != reinterpret_cast<char*>(system) + 0x%x || g_log[0]) return 1;\n'%(Q,n,o))
    B('00c14c30','DeleteMe goes to the sound system at +4.','    static long owner[2]; system->m_pSoundSystem = reinterpret_cast<CSoundSystem*>(owner); %sDeleteMe(); if (!Said("delete ") || g_a[4] != owner) return 1;\n'%Q,REGS+SETV+'void CSoundSystem::DeleteAtmosSystem() { Log("delete"); g_a[4] = this; }\n')
    B('00c14c40','a new atmosphere of 0x44 bytes that knows this system.','    LHA::CAtmos* atmos = %sNewAtmos(); if (!atmos || static_cast<CSoundAtmos*>(atmos)->m_pSystem != system || !Said("flags ") || g_size != 0x44) return 1;\n    LHA::CAtmos* other = %sNewAtmos(); if (!other || other == atmos) return 2;\n'%(Q,Q),REGS+SETV+'static unsigned int g_size = 0; void* __cdecl operator new(unsigned int size) { g_size = size; return std::calloc(1, size); }\n')
    B('00c14ca0','the count of the list at +0x10, under the lock.','    if (%sGetAtmosCount() != 0 || !Said("( ) ")) return 1;\n    CSoundAtmos* one = new CSoundAtmos(system); CSoundAtmos* two = new CSoundAtmos(system); system->m_atmospheres.Add(one); system->m_atmospheres.Add(two); g_log[0] = 0;\n    if (%sGetAtmosCount() != 2 || !Said("( ) ")) return 2;\n'%(Q,Q))
    B('00c14d00','the atmosphere at that place of the list at +0x10, under the lock.','    CSoundAtmos* one = new CSoundAtmos(system); CSoundAtmos* two = new CSoundAtmos(system); system->m_atmospheres.Add(one); system->m_atmospheres.Add(two); g_log[0] = 0;\n    if (%sGetAtmos(0) != one || !Said("( ) ") || %sGetAtmos(1) != two || !Said("( ) ") || %sGetAtmos(2) != 0 || !Said("( ) ")) return 1;\n'%(Q,Q,Q))
    B('00c14a50','the map system lets go of the atmosphere first, then what plays, then the atmosphere is deleted.','    CSoundAtmos* atmos = new CSoundAtmos(system); g_log[0] = 0; g_nFreed = 0; %sDeleteAtmos(atmos);\n    if (!Said("maps playing ~atmos ") || g_a[0] != maps || g_a[1] != atmos || g_a[2] != system->m_pInstances || g_a[3] != atmos || g_nFreed != 1 || g_freed != atmos) return 1;\n'%Q)
    A('00c2a300','the entry that the list at +0x68 finds for the handle gets the gain at +0x160; without an entry nothing is written.','''    CResourceRegistry* maps = static_cast<CResourceRegistry*>(std::calloc(1, sizeof(CResourceRegistry))); new (&maps->m_byHandle) SIndex; std::memset(&g_entry, 0x55, sizeof(g_entry)); static CResourceEntry was; was = g_entry;
    maps->SetEntryValue(8, 0.5f); if (g_nFound != 1 || g_key != 8 || std::memcmp(&was, &g_entry, sizeof(was)) != 0) return 1;
    maps->SetEntryValue(7, 0.25f); was.m_gain = 0.25f; if (g_nFound != 2 || g_key != 7 || std::memcmp(&was, &g_entry, sizeof(was)) != 0 || reinterpret_cast<char*>(&g_entry.m_gain) - reinterpret_cast<char*>(&g_entry) != 0x160) return 2;
''',REGS+'''static unsigned long g_key = 0; typedef PKCTRKeyedList<CResourceEntry, unsigned long, &CResourceEntry::GetHandle> TIndex;
struct SIndex : public TIndex {
    SIndex() : TIndex(0) { }
    virtual CResourceEntry* FindByKey(const unsigned long& key) { ++g_nFound; g_key = key; return key == 7 ? &g_entry : 0; }
};
'''+''.join('template <class T, class K, const K& (T::*Getter)() const> int PKCTRKeyedList<T, K, Getter>::%s(const void*, const void*) const { return 0; }\n'%n for n in('IsEqual','IsLess','IsKeyEqual','IsKeyLess'))
      +'template <class T, class K, const K& (T::*Getter)() const> void PKCTRKeyedList<T, K, Getter>::TransferAllFrom(PKCTRList<T>*) { }\ntemplate <class T, class K, const K& (T::*Getter)() const> T* PKCTRKeyedList<T, K, Getter>::FindByKey(const K&) { return 0; }\n')
    A('00c088d0','the system at +0x64 is deleted through its slot 17 and the pointer cleared, under the lock; without one nothing happens.','''    CSoundSystem* sound = static_cast<CSoundSystem*>(std::calloc(1, sizeof(CSoundSystem))); sound->DeleteAtmosSystem(); if (!Said("( ) ") || g_nFreed) return 1;
    LHA::CAtmosSystem* system = new SSystem; reinterpret_cast<LHA::CAtmosSystem**>(sound)[0x64 / 4] = system; sound->DeleteAtmosSystem();
    if (!Said("( ~system ) ") || g_nFreed != 1 || g_freed != system || sound->Atmos != 0) return 2;
''','''struct SSystem : public LHA::CAtmosSystem {
    virtual void UpdateMaps() { }  virtual void MuteMaps(bool) { }  virtual void FreezeMaps(bool) { }  virtual void SetMapSFXRangeOverrides(bool) { }  virtual void SetMapHandleGain(unsigned int, float) { }  virtual bool IsMapHandleActive(unsigned int) { return false; }
    virtual void RemoveMapHandle(unsigned int) { }  virtual void SetMapBlendTime(float) { }  virtual void SetSFXDampingDistance(float) { }  virtual void SetSFXDampingWeight(float) { }  virtual void DeleteMe() { }
    virtual LHA::CMixerConfiguration* GetGeneralMixerConfiguration() { return 0; }  virtual LHA::CMixerConfiguration* GetAmbientMixerConfiguration() { return 0; }  virtual LHA::CMixerConfiguration* GetSFXMixerConfiguration() { return 0; }
    virtual LHA::CAtmos* NewAtmos() { return 0; }  virtual unsigned int GetAtmosCount() { return 0; }  virtual LHA::CAtmos* GetAtmos(unsigned int) { return 0; }  virtual ~SSystem() { Log("~system"); }
};
''')
tests()
for a,t in O.items(): open(t_(a),'w',newline='').write(t)
FN=[l.split() for l in open(EE+'/funclets.tsv')]
for f,p in FN: open(t_(f),'w',newline='').write(O[p].replace('// Behaviour test for 0x%s:'%p.upper(),'// Behaviour test for the unwind funclet 0x%s, through its parent 0x%s:'%(f.upper(),p.upper())).replace('printf("%s FAIL'%p,'printf("%s FAIL'%f).replace('printf("%s\\n")'%pat(p),'printf("%s\\n")'%pat(f)))
print(len(O),'tests,',len(FN),'of funclets; none for',sorted(set(LF)-set(O)))
