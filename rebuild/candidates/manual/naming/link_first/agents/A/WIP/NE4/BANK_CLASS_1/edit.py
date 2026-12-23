#!/usr/bin/env python3
"""edit.py : (tree root, after NE3_ATMOS_2) the source edits of NE3_BANK_CLASS_1: CScriptHost, CUnprovenPKObject_00c099f0 and the other models of table 0x012B25A8 become CStreamSoundBank"""
import glob,os,re,subprocess
H=os.path.dirname(os.path.abspath(__file__)); K='kit NE3_BANK_CLASS_1, 2026-12-23'
def rd(p): return open(p,newline='').read().replace('\r\n','\n')
def wrp(p,t): open(p,'w',newline='').write(t)
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def sub(p,*q):
    t=rd(p)
    for u,v in q: assert t.count(u)==1,(p,u,t.count(u)); t=t.replace(u,v)
    wrp(p,t)
INC='rebuild/include/libpk/'
def headers():
    p='rebuild/include/engine/CString.h'; f=rd(p); u='    CString& __fastcall operator<<(const unsigned short* text); // Native C0DF20 wide appender.\n'; assert f.count(u)==1; wrp(p,f.replace(u,'    CString& __fastcall operator<<(const void* pointer);       // 0x00C0DF20: appends the pointer itself with "%p"\n'))
    p=INC+'CBankProcessor.h'; f=rd(p); u=' CBankProcessor(CBankData*,void*,CLoadLog*);~CBankProcessor();\n'; assert f.count(u)==1; wrp(p,f.replace(u,' CBankProcessor(CBankData*,class CStreamSoundBank*,CLoadLog*);~CBankProcessor();\n'))
    p=INC+'CAudioFormat.h'; f=rd(p); u='    unsigned long SamplesToBytes(unsigned long samples);\n'; assert f.count(u)==1
    wrp(p,f.replace(u,'''#ifdef FABLE_RETAIL_CAUDIOFORMAT_CTOR            // CBankProcessor::AddSample 0x00C2E190 stores the codec before the channels
    CAudioFormat(unsigned long length, unsigned short channels, unsigned long sampleRate)
    {
        m_length = length;
        m_loopStart = 0;
        m_loopEnd = 0;
        m_codec = 0;
        m_channels = channels;
        m_sampleRate = sampleRate;
    }
#endif
'''+u))
    old=rd(INC+'CScriptHost.h'); i=old.index('struct CLoadMessage {'); j=old.index('#ifdef FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS\n// NE3 opt-in'); log=old[i:j]
    s=log.index('#ifdef FABLE_RETAIL_SOUND_BANK_API_PASS33'); e=log.index('#endif\n',s)+7                  # nobody set that opt-in
    b=log[s:e]; log=log.replace(b,b[b.index('#else\n')+6:-7])
    u=' CNamedSet* CriteriaTriggers;void* NumberTriggers;unsigned long Chunk;\n'; assert log.count(u)==1 and log.count('class CNamedSet;\n')==1
    log=log.replace(u,' SBankRequest() : CriteriaTriggers(0), NumberTriggers(0), Chunk(0x1000) { }\n CItemDispatcher* CriteriaTriggers;CItemDispatcher* NumberTriggers;unsigned long Chunk;\n').replace('class CNamedSet;\n','struct CItemDispatcher;\n')
    p=INC+'CStreamSoundBank.h'; t=rd(p)
    a='#ifdef FABLE_RETAIL_BANK_LISTS\n'; assert t.count(a)==1
    t=t.replace(a,'''#ifdef FABLE_RETAIL_BANK_CLASS            // the class itself, with the lists and the load log
#define FABLE_RETAIL_BANK_LISTS
#define FABLE_RETAIL_BANK_LOAD_LOG
#endif
#ifdef FABLE_RETAIL_BANK_LISTS
''')
    i=t.index('struct CBufferedSample {'); j=t.index('struct CDeferredTrigger {'); t=t[:i]+t[j:]                      # libpk/CCustomDriver.h has the class now
    u='// Descriptive keyed lookup, native FindByKey slot17,20-byte native prefix.\n'; assert t.count(u)==1
    cls='''#ifdef FABLE_RETAIL_BANK_LOAD_LOG
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/CSegmentFile.h"
#include "rebuild_abi.h"
// What the bank's load chain (0x00C17640 and the functions below it) works with: the log, the request and one line of a .lut bank's lookup table. From libpk/CScriptHost.h, which
// this header replaces (%s). Descriptive names (no PDB or RTTI for libpk).
%slong __fastcall ReadBankInfoCount(CSegmentFile* file);                  // 0x00C16E10
#endif
#ifdef FABLE_RETAIL_BANK_CLASS
#include "libpk/CItemList.h"
#include "libpk/CPtrArray.h"
#include "engine/LHA_CBank.h"
// The sound bank: LHA::CBank (class records of Ego_r.pdb and FableWin.pdb; its seven slots) on a bank file, table 0x012B25A8, 0xA4 bytes. The class name is the one that the event
// manager's functions have for it (CSoundEventManager::PlayEvent 0x00C12E50 receives it as LHA::CBank&); it was CScriptHost, CUnprovenPKObject_00c099f0, CVtable_012b25a8 and
// others here. The names of the slots are the interface's, the other member names are descriptive.
struct CSoundSystem;
struct CAudioFormat;
class CStreamSoundBank : public LHA::CBank {
public:
    CStreamSoundBank(CSoundSystem* system);                             // 0x00C0EDF0
    virtual void DeleteMe();                                            // slot 0: 0x00C0E970
    virtual unsigned int GetAudioDriverCount();                         // slot 1: 0x00C0E980
    virtual LHA::CDriver* GetAudioDriver(unsigned int index);           // slot 2: 0x00C0EB70
    virtual void RemoveDeferredTriggerTable();                          // slot 3: 0x00C0EA10
    virtual int GetDeferredTriggerParams(unsigned int key, unsigned int& offset, unsigned int& size);   // slot 4: 0x00C0E6B0
    virtual bool SetBinaryLocation(const unsigned short* path);         // slot 5: 0x00C0E600
    virtual ~CStreamSoundBank();                                        // slot 6: 0x00C0FFA0, destructor 0x00C0ECE0
    CSample* CreateSample(const CAudioFormat* format, unsigned long dataOffset);            // 0x00C0E700
    CSample* CreateMemorySample(const CAudioFormat& format, void* data, unsigned int containsRiffEncoding);        // 0x00C0E770
    CSample* CreateBufferedSample(const CAudioFormat* format, unsigned long position, long headerSize, long compressed);       // 0x00C0E7E0
    CDriver* CreateDriver(CSample* sample, const CSoundPlayParameters& params);             // 0x00C0E870
    CDriverGroup* CreateGroup(unsigned long number);                    // 0x00C0E8E0
    CDriverGroup* FindGroup(unsigned long number);                      // 0x00C0E950
    CDriver* GetDriver(unsigned long index);                            // 0x00C0EA70
    void DeleteDriver(CDriver* driver);                                 // 0x00C0EAD0
    void DeleteAllDrivers();                                            // 0x00C0EAF0
    void DeleteGroup(CDriverGroup* group);                              // 0x00C0EB20
    void DeleteAllGroups();                                             // 0x00C0EB40
    void DeleteSample(CSample* sample);                                 // 0x00C0EC10: with the drivers that play it
    void DeleteAllSamples();                                            // 0x00C0EC60
    void DeleteUnreferencedSamples();                                   // 0x00C0EC90
    void AddDeferredTrigger(unsigned long key, unsigned long offset, unsigned long size);   // 0x00C0E9E0
    unsigned long GetAlignment() const;                                 // 0x00C0E6E0: the block size of the bank file
    void Lock();                                                        // 0x00C0E5E0
    void Unlock();                                                      // 0x00C0E5C0
    CStreamBlockReader* m_pStream;                                      // +0x04 the open file of a .lug or .lut bank
    CSoundSystem* m_pSystem;                                            // +0x08
    CItemDispatcher m_items;                                            // +0x0C the bank's own event triggers
    CPtrArray<CSample*> m_samples;                                      // +0x2C
    CBufferedSampleList m_bufferedSamples;                              // +0x38
    long m_bDeferred;                                                   // +0x48 a .lut bank: its samples come with the trigger that asks for them
    long m_highestPriority;                                             // +0x4C
    CDriverList m_drivers;                                              // +0x50
    CDeferredTriggerList m_deferredTriggers;                            // +0x60
    long m_70;                                                          // +0x70 -1; no landed function reads it
    CDriverGroupList m_groups;                                          // +0x74
};
FABLE_STATIC_ASSERT(sizeof(CStreamSoundBank)==0xa4);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_samples)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_bDeferred)==0x48);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_drivers)==0x50);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_groups)==0x74);
#else
'''%(K,log)
    t=t.replace(u,cls+u); assert t.endswith(' CStreamBankLookup m_drivers;\n};\n#endif\n'); t=t[:-7]+'#endif // FABLE_RETAIL_BANK_CLASS\n#endif\n'
    wrp(p,t); os.remove(INC+'CScriptHost.h')
    import sys; sys.path.insert(0,H); import hdr2; hdr2.samples(rd,wrp,sub,INC)
    for h in 'CCustomDriver CDriverGroup CSoundSystemVisitors PKCCustomDrivers CSoundAtmos'.split():
        t=rd(INC+h+'.h'); t=t.replace('libpk/CScriptHost.h with FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS','libpk/CStreamSoundBank.h with FABLE_RETAIL_BANK_CLASS'); wrp(INC+h+'.h',re.sub(r'\bCScriptHost\b','CStreamSoundBank',t))
    p=INC+'CBankProcessor.h'; t=rd(p); t=t.replace('#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23\n','#define FABLE_RETAIL_BANK_LOAD_LOG\n').replace('libpk/CScriptHost.h','libpk/CStreamSoundBank.h').replace(' (needs FABLE_RETAIL_CSCRIPTHOST_CREATESAMPLE)',''); wrp(p,re.sub(r'\bCScriptHost\b','CStreamSoundBank',t).replace('#ifdef FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS\n','').replace('unsigned long group);     // 00C2E5A0\n#endif\n','unsigned long group);     // 0x00C2E5A0\n'))
    sub('rebuild/include/engine/LHA_CBank.h',('    virtual ~CBank();\n','#ifdef FABLE_RETAIL_LHA_CBANK_DTOR_INLINE                  // the unit of the implementation\'s destructor 0x00C0ECE0 has it inline\n    virtual ~CBank() { }\n#else\n    virtual ~CBank();                                      // 0x00C0E580\n#endif\n'))
    sub(INC+'CItem.h',('    void RunAllItems();                             // 0x00C10400\n','    void RunAllItems();                             // 0x00C10400\n    void Lock();                                    // 0x00C10100: before a bank is loaded, the lists become trees\n    void Unlock();                                  // 0x00C100F0: after it\n'))
    sub(INC+'CSoundSystemVisitors.h',('#endif // FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H','''// The visitor that a sound bank sends over its drivers (%s). DESCRIPTIVE like the others.
//   vtable 0x012B2238  CDriverVisitor         slot 0 _purecall, slot 1 0x00C0F010
//   vtable 0x012B2240  CFindDriverByIndex     slot 0 0x00C0EFE0, slot 1 0x00C0F4B0   sent by CStreamSoundBank::GetDriver 0x00C0EA70
struct CDriver;
struct CDriverVisitor {
    virtual void Visit(CDriver* driver) = 0;
    virtual ~CDriverVisitor() { }
};
struct CFindDriverByIndex : public CDriverVisitor {            // 0x10 bytes
    CFindDriverByIndex(unsigned long index) : m_count(0), m_index(index), m_pFound(0) { }
    virtual void Visit(CDriver* driver);
    virtual ~CFindDriverByIndex() { }                          // 0x00C0F000
    unsigned long m_count;                                     // +0x04 the drivers seen so far
    unsigned long m_index;                                     // +0x08
    CDriver* m_pFound;                                         // +0x0C
};
#endif // FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H'''%K))
    sub(INC+'CSoundEventManager.h',(' void Shutdown();                                        // 0x00C123B0 (landed spelling; table slot 19)\n',' void Shutdown();                                        // 0x00C123B0 (landed spelling; table slot 19)\n#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK\n void ReleaseBank(class CStreamSoundBank* bank);         // 0x00C12140\n#endif\n'))
    p=INC+'CSoundSystemOwner.h'; t=rd(p); i=t.index('class CUnprovenListItem_012b1c00;'); j=t.index('namespace LHA { class CMixer; class CEventTriggers; }')
    t=t[:i]+'''// The sound system's banks (table 0x012B1C98, 0x30 bytes): a list without a key in a tree of its own. Descriptive names (no PDB or RTTI for libpk).
class CStreamSoundBank;
class CSoundSystemList : public PKCTRUnkeyedList<CStreamSoundBank> {
public:
    CSoundSystemList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CStreamSoundBank>(&m_tree), m_tree(allocator) { }      // 0x00C0A660
    virtual ~CSoundSystemList() { }                                  // 0x00C0A160
    PKCTRRedblackTree m_tree;                                        // +0x08
};

'''+t[j:]
    for u,v in (('#include "libpk/PKCTRRedblackTree.h"\n','#define FABLE_RETAIL_PKCTRUNKEYEDLIST\n#include "libpk/PKCTRKeyedList.h"\n#include "libpk/PKCTRRedblackTree.h"\n'),('#include "libpk/PKCCustomDrivers.h"\n','#include "libpk/PKCCustomDrivers.h"\n#include "libpk/CItemList.h"\n'),
        ('    void ProcessAll();\n','    void DeleteBank(CStreamSoundBank* bank);                         // 0x00C08940 (descriptive, libpk has no PDB)\n    void DeleteAllBanks();                                           // 0x00C08A00 (descriptive, libpk has no PDB)\n'),
        ('    CVtable_012b1c98 Tree;\n','    CSoundSystemList m_banks;                                        // +0x04\n'),('    CLockPair_00c10100 Locks;\n','    CItemDispatcher m_items;                                         // +0x3C the event triggers of all banks\n'),('offsetof(CSoundSystem,Locks)','offsetof(CSoundSystem,m_items)')):
        assert t.count(u)==1,(u,t.count(u)); t=t.replace(u,v)
    i=t.index('class CLockPair_00c10100 {'); j=t.index('struct CProcessor_00c09110 {'); t=t[:i]+t[j:]; wrp(p,t)
# old member -> new member, on a bank
MEM=dict(Payload='m_pStream',Owner='m_pSystem',Deferred='m_bDeferred',HighestPriority='m_highestPriority',Drivers='m_drivers',Groups='m_groups',Samples='m_samples',
 QueueEvent='AddDeferredTrigger',DeleteAllScripts='DeleteAllDrivers',ClearAll='DeleteAllSamples',DestroyOwner='DeleteSample',PurgeUnreferencedOwners='DeleteUnreferencedSamples',
 Post='DeleteMe',GetEventCount='GetAudioDriverCount',GetEventByIndex='GetAudioDriver',ClearEvents='RemoveDeferredTriggerTable',GetQueuedEvent='GetDeferredTriggerParams',TryActivate='SetBinaryLocation')
def code(p):
    """a user of the class: the token, the include and the opt-ins; members only where MEMF names the file"""
    t=rd(p); o=t
    t=t.replace('#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23\n','#define FABLE_RETAIL_BANK_CLASS\n').replace('libpk/CScriptHost.h','libpk/CStreamSoundBank.h')
    t=re.sub(r'#define FABLE_RETAIL_(SCRIPT_HOST_DRIVER_GROUPS|CSCRIPTHOST_CREATESAMPLE)\n','',t)
    t=t.replace('#define FABLE_RETAIL_CSTREAMSOUNDBANK_SAMPLE_ARRAY\n','#define FABLE_RETAIL_BANK_CLASS\n')
    t=re.sub(r'\bCScriptHost\b','CStreamSoundBank',t).replace('VCScriptHost@@','VCStreamSoundBank@@')
    if re.search(r'_00c2e(190|2b0|5a0)\.cpp$|_00c2e2b0_test\.cpp$',p) and 'BANK_CLASS' not in t: t=t.replace('#define FABLE_RETAIL_BANK_','#define FABLE_RETAIL_BANK_CLASS\n#define FABLE_RETAIL_BANK_',1)       # they call the bank's members
    if p.endswith('_00c2e190.cpp'):
        i=t.index('struct CAudioFormat {'); j=t.index('void CBankProcessor::AddSample('); t=t[:i]+t[j:]; t=t.replace('struct CAudioFormat;\n','#define FABLE_RETAIL_CAUDIOFORMAT_CTOR\n')
    if re.search(r'_00c2e(0c0|140)\.cpp$',p): t=t.replace('class CBankData;\n','struct CBankData;\n').replace('PAVCBankData@@','PAUCBankData@@')       # one spelling of the constructor, that of the shared header
    n=t.count('#define FABLE_RETAIL_BANK_CLASS\n')
    if n and t.index('#define FABLE_RETAIL_BANK_CLASS\n')>t.index('#include'):                                 # the opt-in goes before the first header
        t=t.replace('#define FABLE_RETAIL_BANK_CLASS\n',''); i=re.search(r'^#(include|define)',t,re.M).start(); t=t[:i]+'#define FABLE_RETAIL_BANK_CLASS\n'+t[i:]
    if t!=o: wrp(p,t)
    return t!=o
KEEPNAME={'00c091a0'}
OLD=dict(l.rstrip('\n').split('\t')[:2] for l in open(H+'/oldself.tsv')); LEN=dict((l.split('\t')[0],int(l.split('\t')[1])) for l in open(H+'/len.tsv')) if os.path.exists(H+'/len.tsv') else {}; FLAG=dict(l.rstrip('\n').split('\t') for l in open(H+'/flags.tsv'))
def hand():
    exec(open(H+'/spec.py').read(),globals())
    for a,leaf,fl,line,ident,opt,inc,body in HAND:
        fl=FLAG[a] if fl is None else fl
        if opt=='THIN':
            q=row(inc); body='// Option S thin row (no home change): the unit of 0x%s emits this function.\n#include "../src/compiled/%s"\n'%(inc.upper(),q[len('rebuild/src/compiled/'):]); opt=[]; inc=None
        d='' if inc is None else ''.join(x+'\n' if ' ' in x else '#define FABLE_RETAIL_%s\n'%x for x in ([] if a in NOBANK else ['BANK_CLASS'])+opt); i='' if inc is None else ''.join('#include "%s"\n'%x for x in ([] if a in NOBANK else [SB])+inc)
        nm='' if OLD.get(a)==leaf else '// Naming (%s): the self was %s.\n'%(K,OLD.get(a))
        wrp(row(a),'// %s\n// Leaf: %s\n%s// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes.\n// Identity: %s\n%s%s%s\n%s'%(line,leaf,'// Flags: %s\n'%fl if fl else '',a.upper(),LEN.get(a,0),ident,nm,d,i,body))
def chain():
    """the six functions of the load chain have one text: that of 0x00C17400"""
    src=rd(row('00c17400')); b=src[src.index('#define'):]
    b=b.replace('CriteriaTriggers=settings->CriteriaTriggers','CriteriaTriggers=reinterpret_cast<CNamedSet*>(settings->CriteriaTriggers)'); u='#include "libpk/PKCAutoFile.h"\n'
    v='<<"Could not open "<<path;return;}'; assert b.count(v)==1; b=b.replace(v,v+'        // retail\'s own slip: the operator for pointers takes the path, the message shows an address')
    for a,leaf,line,ident in CHAIN:
        nm='' if OLD.get(a)==leaf else '// Naming (%s): the self was %s.\n'%(K,OLD.get(a))
        wrp(row(a),'// %s\n// Leaf: %s\n// Flags: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes.\n// Identity: %s\n// Unit: the text of the whole load chain, the same in the rows 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C174A0 and 0x00C17640: the compiler gives the file-local\n//   functions private conventions that depend on their callers and callees.\n%s%s'%(line,leaf,FLAG[a],a.upper(),LEN.get(a,0),ident,nm,b))
def mem(p):
    a=re.search(r'_(0[0-9a-f]{7})(_test)?\.cpp$',p)[1]; t=rd(p); o=t
    for u,v in MEM.items():
        if a in KEEPNAME and u=='PurgeUnreferencedOwners': continue
        t='\n'.join(l if l.startswith('//') and not l.startswith('// Leaf') else re.sub(r'\b%s\b'%u,v,l) for l in t.split('\n'))
    t=re.sub(r'(?<!//)\bSampleCount\b','m_samples.m_count',t); t=re.sub(r'\bm_samples\[','m_samples.m_data[',t)
    if t!=o: wrp(p,t)
def users():
    r=subprocess.run(['grep','-rlE',r'CScriptHost|libpk/CScriptHost\.h','rebuild/src','rebuild/tests'],capture_output=True,text=True).stdout.split()
    return sorted(r)
if __name__=='__main__':
    U=users(); headers()
    for p in U:
        code(p); mem(p)
    hand(); chain()
    p=row('00c165a0'); sub(p,('new CStreamSoundBank(m_pSource)','new CStreamSoundBank(static_cast<CSoundSystem*>(m_pSource))'))
    p=glob.glob('rebuild/tests/*/*/*_00c2c7e0_test.cpp')[0]; sub(p,('*reinterpret_cast<V*>(this->GetItemByIndex(i)->m_pGroup) == bank','*reinterpret_cast<V*>(reinterpret_cast<CSoundAtmosChannel*>(this->GetItemByIndex(i))->m_pGroup) == bank'))      # the class of the bank brings other keyed lists into this unit
    p=row('00c091a0'); sub(p,('    Tree.ForEach(','    m_banks.ForEach('))
    p=row('00c09380'); wrp(p,rd(p).replace('ProcessAll','DeleteAllBanks'))
    print(len(U),'files')
