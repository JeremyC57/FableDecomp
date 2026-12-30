exec(open('SCRATCH/lanes/CD2/n3/edit1.py').read().split('# a member of the same name')[0])
H=B+'include/libpk/'; TH='SCRATCH/lanes/CD2/tree/rebuild/include/libpk/'
# headers
t=R(H+'CInstanceManager.h') if os.path.exists(H+'CInstanceManager.h') else R(TH+'CInstanceManager.h')
if 'FABLE_RETAIL_CINSTANCEMANAGER_STATE' not in t:
    t=sub(t,'    SBufferedReaderSegment m_segment;                // +0x000\n','''#ifdef FABLE_RETAIL_CINSTANCEMANAGER_STATE           // opt-in, declarations only
    bool StartIdleInstances();                                            // 0x00C2D160
    void StopAll();                                                       // 0x00C2D2D0
    int GetCurrentInfo(long* a, long* b, long* c);                        // 0x00C2D420
#endif
    SBufferedReaderSegment m_segment;                // +0x000
''')
W(H+'CInstanceManager.h',t)
t=R(TH+'PKCDefaultFileManager.h'); t=sub(t,'    virtual ~PKCDefaultFileManager();\n','''    virtual ~PKCDefaultFileManager();
#ifdef FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR
    PKCDefaultFileManager(unsigned long unitSize);                     // 0x00C1AC40
#endif
'''); W(H+'PKCDefaultFileManager.h',t)
t=R(TH+'PKCAutoFile.h'); i=t.index('struct CBankData;'); j=t.index('FABLE_STATIC_ASSERT(sizeof(PKCAutoFile)'); W(H+'PKCAutoFile.h',t[:i]+t[j:])
t=R(H+'CSoundSystemOwner.h'); t=sub(t,'#include "libpk/CItemList.h"\n','''#include "libpk/CItemList.h"
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR
#include "libpk/PKCFileManager.h"
#include "libpk/PKCDefaultFileManager.h"
#include "libpk/CForwardingAudioFile.h"
''')
i=t.index('struct CProcessor_00c09110 {'); j=t.index('struct CSoundSystemSetup {'); t=t[:i]+t[j:]
i=t.index('struct CSBAgents : CProcessor_00c09110 {'); j=t.index('#include "libpk/PKCEventTriggers.h"',i); t=t[:i].rstrip('\n')+'\n'+t[j:]
t=sub(t,'    int    AgentCount;      // +0x14\n','    PKCFileManager* FileManager;   // +0x14 the game\'s own file manager, or none\n'); t=sub(t,'    int    RangeMin;        // +0x1c\n    int    RangeMax;        // +0x20\n','    float  RangeMin;        // +0x1c\n    float  RangeMax;        // +0x20\n')
t=sub(t,'    CProcessor_00c09110* Loader;\n','    PKCFileManager* Loader;\n'); W(H+'CSoundSystemOwner.h',t)
# rows
ed('00c094a0',('    if (record->AgentCount)\n        Loader = new CSBAgents(record->AgentCount);\n    else\n        Loader = new CSBDefaultAgents(1);','    if (record->FileManager)\n        Loader = new CForwardingFileManager(record->FileManager);\n    else\n        Loader = new PKCDefaultFileManager(1);'),
 (' -- the CSBAgents / CSBDefaultAgents names below are the earlier landing\'s)',')'))
ed('00c1ac40',('m_80(0), m_pOwner(owner)','m_80(0), m_unitSize(unitSize)'))
p=P('00c17640'); t=R(p); i=t.index('{if(Pointer){delete Pointer;Pointer=0;}}\n'); j=t.index('static void __stdcall ReadMetadataBank('); t=t[:i]+t[j:]
t=sub(t,'\nPKSerialiseLoad<CBankData>(static_cast<IRemoteSource*>(file)));\n if(!data.Pointer)','\n PKCAutoDelete<CBankData> data(PKSerialiseLoad<CBankData>(static_cast<IRemoteSource*>(file)));\n if(data.IsNull())')
t=sub(t,'#include "libpk/PKCAutoFile.h"\n','#include "libpk/PKCAutoFile.h"\n#include "libpk/PKCAutoDelete.h"\n'); W(p,t)
print('edit2 ok')
# place of the comment; the assert keeps its number (pin_asserts.py)
import re as _r
_I='SCRATCH/lanes/CD2/n3/st/rebuild/include/libpk/'
_t=open(_I+'CSoundEventGroup.h',newline='').read(); _a='    long IsActive() const;                                                    // 0x00C20840'
assert _t.count(_a)==1; open(_I+'CSoundEventGroup.h','w',newline='').write(_t.replace(_a,'    long IsActive() const;                                              // 0x00C20840'))
_t=open(_I+'PKCAutoFile.h',newline='').read(); _n=_r.search(r'FABLE_STATIC_ASSERT_AT\(\d+, ',open('SCRATCH/lanes/CD2/d4/hh/new/libpk/PKCAutoFile.h').read())[0]
_a='FABLE_STATIC_ASSERT(sizeof(PKCAutoFile)==4);'; assert _t.count(_a)==1; open(_I+'PKCAutoFile.h','w',newline='').write(_t.replace(_a,_n+'sizeof(PKCAutoFile)==4);'))
# the test of 00c12880 takes the const form of IsActive
import glob as _g
_f=_g.glob('SCRATCH/lanes/CD2/n3/st/rebuild/tests/00/c1/*_00c12880_test.cpp')[0]; _t=open(_f,newline='').read(); _a='long CSoundEvent::IsActive() { return'
assert _t.count(_a)==1; open(_f,'w',newline='').write(_t.replace(_a,'long CSoundEvent::IsActive() const { return'))
