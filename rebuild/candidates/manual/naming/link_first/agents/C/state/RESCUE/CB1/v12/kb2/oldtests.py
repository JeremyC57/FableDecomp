# oldtests.py: the tests of 0x00C0EB40 and 0x00C0EC90 on the rows' own code and the bank's shared classes, with the stand-ins of the test of 0x00C0EA10; the cases are those of the old tests
import glob,os
X=os.environ['L']+'/v12/kb2/new/rebuild/tests/00/c0/'; B=open(X+'CScriptHost_ClearEvents_00c0ea10_test.cpp',encoding='latin-1',newline='').read()
def one(t,a,b): assert t.count(a)==1,(t.count(a),a[:60]); return t.replace(a,b)
i=B.index('static int Check()'); j=B.index('int main()')
VT='CStreamSoundBank::CStreamSoundBank(CSoundSystem* system)'
G='void CStreamSoundBank::RemoveDeferredTriggerTable() { }\n'
def make(a,first,src,cut,extra,check):
    t=B[:i]+check+B[j:]; t=t.replace('00c0ea10',a); t=t[t.index('\n')+1:]
    t=one(t,'#include "../src/compiled/00/c0/CScriptHost_ClearEvents_%s.cpp"'%a,'#include "../src/compiled/00/c0/%s"'%src)
    for c in cut: t=one(t,c,'')
    t=one(t,VT,extra+VT); p=glob.glob(X+'*_%s_test.cpp'%a)[0]; os.remove(p); open(p,'w',encoding='latin-1',newline='').write(first+'\n'+t); print(a,len(t))
make('00c0eb40','// Behaviour test for 0x00C0EB40: the first group of the bank is deleted until its list is empty; an empty list deletes nothing. It runs the row\'s own code.',
 'CScriptHost_DeleteAllWatchers_00c0eb40.cpp',['void CStreamSoundBank::DeleteAllGroups() { At("groups", this); }\n'],
 G+'static CDriverGroup* g_deleted[8]; static int g_nDeleted = 0;\nvoid CStreamSoundBank::DeleteGroup(CDriverGroup* group) { m_groups.Remove(group); g_deleted[g_nDeleted++] = group; }     // the real one runs the destructor, which leaves the list\n',
'''static int Check()
{
    CStreamSoundBank* bank = NewBank(); CDriverGroup* group[3];
    bank->DeleteAllGroups();
    if (g_nDeleted != 0) return 1;
    for (int i = 0; i < 3; ++i) { group[i] = static_cast<CDriverGroup*>(std::calloc(1, sizeof(CDriverGroup))); bank->m_groups.Add(group[i]); }
    AddDriver(bank);
    bank->DeleteAllGroups();
    if (g_nDeleted != 3 || bank->m_groups.GetCount() != 0) return 2;
    if (g_deleted[0] != group[0] || g_deleted[1] != group[1] || g_deleted[2] != group[2]) return 3;
    if (bank->m_drivers.GetCount() != 1) return 4;      // the other lists stay
    return 0;
}
''')
make('00c0ec90','// Behaviour test for 0x00C0EC90: while the bank\'s +0x48 is set, the samples without a reference are deleted, the first one first; the others keep their order. It runs the row\'s own code.',
 'CScriptHost_PurgeUnreferencedOwners_00c0ec90.cpp',[],
 G+'''static CSample* g_deleted[8]; static int g_nDeleted = 0;
bool CSample::IsUnreferenced() const { return m_references == 0; }
void CStreamSoundBank::DeleteSample(CSample* sample)    // the real one deletes the sample's drivers and the sample, whose destructor leaves the array
{
    g_deleted[g_nDeleted++] = sample;
    for (unsigned long i = 0; i < (unsigned long)m_samples.m_count; ++i)
        if (m_samples.m_data[i] == sample) { for (unsigned long j = i + 1; j < (unsigned long)m_samples.m_count; ++j) m_samples.m_data[j - 1] = m_samples.m_data[j]; --m_samples.m_count; return; }
}
''',
'''static int Check()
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
''')
