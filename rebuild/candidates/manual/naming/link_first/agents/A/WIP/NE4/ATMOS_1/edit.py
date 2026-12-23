#!/usr/bin/env python3
"""edit.py : (tree root; the two new headers are on origin or are copied here from new/) the source edits of NE3_ATMOS_1"""
import glob,os,re,subprocess,sys,collections
H=os.path.dirname(os.path.abspath(__file__)); K='kit NE3_ATMOS_1, 2026-12-23'
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def inc(a): return '#include "../%s"\n'%row(a)[len('rebuild/'):]
def rdp(p): return open(p,newline='').read()
def rd(a): return rdp(row(a)).replace('\r\n','\n')
def wr(a,t): open(row(a),'w',newline='').write(t)
SELF=dict(l.rstrip('\n').split('\t') for l in open(H+'/oldself.tsv'))
def oldleaf(a): return SELF[a]       # rebuild/oracles/self_symbols.tsv before the kit
LEAF={}
def head(a,line,leaf,ident,was='',flags='/EHsc'):
    LEAF[a]=leaf; o=oldleaf(a); s=was or 'the self was %s.'%o
    return '// %s\n// Leaf: %s\n%s// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes.\n// Identity: %s\n// Naming (%s): %s\n'%(line,leaf,flags and '// Flags: %s\n'%flags,a.upper(),LEN[a],ident,K,s)
D='descriptive, libpk has no PDB or RTTI. '
SA='#include "libpk/CSoundAtmos.h"\n'; PI='#include "libpk/PKCProtectionInstance.h"\n'; LK='extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14\n'; GD='    PKCProtectionInstance lock(&g_lock_0143bb14);\n'
def headers():
    I='rebuild/include/'
    for n,d in(('LHA_CAtmos.h','engine/'),('CSoundAtmos.h','libpk/')):
        if not os.path.exists(I+d+n): open(I+d+n,'w',newline='').write(rdp(H+'/new/'+n))
    p=I+'libpk/CSoundAtmos.h'; t=rdp(p); x='#ifdef FABLE_RETAIL_LHA_CCHANNEL_MIXER\n    virtual LHA::CMixerConfiguration* GetMixerConfiguration();          // slot 2: 0x00C38400\n#else\n    virtual void* GetMixerConfiguration();                              // slot 2, as libpk/LHA_CChannel.h has it at present\n#endif\n'
    assert t.count(x)==1; open(p,'w',newline='').write(t.replace(x,x.split('\n')[1]+'\n'))
    keyed(I)
    p=I+'libpk/LHA_CChannel.h'; t=rdp(p); assert '\r' not in t
    x='    virtual void* GetMixerConfiguration() = 0;\n'; assert t.count(x)==1; t=t.replace(x,'    virtual CMixerConfiguration* GetMixerConfiguration() = 0;\n').replace('namespace LHA {\nclass CChannel {','#include "engine/LHA_CAtmosSystem.h"            // CMixerConfiguration\nnamespace LHA {\nclass CChannel {'); assert 'LHA_CAtmosSystem.h' in t
    open(p,'w',newline='').write(t)
    p=I+'libpk/CSoundSystemOwner.h'; t=rdp(p); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n'); i=t.index('struct PKCDeferredBank {'); j=t.index('};\nstruct CRequest_00c09110')+3
    t=t[:i]+'#ifndef FABLE_LIBPK_CSOUNDATMOS_H                                // libpk/CSoundAtmos.h has the class as its atmospheres see it\n'+t[i:j]+'#endif\n'+t[j:]; open(p,'w',newline='').write(t.replace('\n',nl))
    for n in('CEventScript.h','CConstraintRepeat_00c38470.h'):
        if os.path.exists(I+'libpk/'+n): os.remove(I+'libpk/'+n)
def keyed(I):    # the class between PKCTRList<T> and a concrete list: two of the three lists have no key, the third one takes several channels of one bank
    p=I+'libpk/PKCTRKeyedList.h'; t=rdp(p); assert '\r' not in t and 'PKCTRUnkeyedList' not in t and 'class PKCTRMultiKeyedList' in t
    open(p,'w',newline='').write(t+"""
#if defined(FABLE_RETAIL_PKCTRUNKEYEDLIST) && !defined(FABLE_LIBPK_PKCTRUNKEYEDLIST)
#define FABLE_LIBPK_PKCTRUNKEYEDLIST
// PKCTRUnkeyedList<T> -- the list whose items have no key: IsEqual and IsLess compare the addresses of the items, and the two key comparators only report "Error: Cannot resolve access
// to a key object in a list!" (PKCTRList.h, lines 39 and 44, says their assertion). Descriptive, like PKCTRKeyedList: libpk has no PDB or RTTI. Read in retail for the channels of an
// atmosphere: the tables 0x012B4670 (this class) and 0x012B46B8 (CSoundAtmosChannelList) hold the same functions but for slot 4, the deleting destructor (0x00C2CFC0 / 0x00C2D080).
template <class T>
class PKCTRUnkeyedList : public PKCTRList<T> {
public:
    explicit PKCTRUnkeyedList(PKCContainer_00c17b70* impl) : PKCTRList<T>(impl) { }
    virtual ~PKCTRUnkeyedList() { }
    virtual int IsEqual(const void* a, const void* b) const;            // slot 0
    virtual int IsLess(const void* a, const void* b) const;             // slot 1
    virtual int IsKeyEqual(const void* key, const void* item) const;    // slot 2
    virtual int IsKeyLess(const void* key, const void* item) const;     // slot 3
    virtual void TransferAllFrom(PKCTRList<T>* source);                 // slot 16, the last one: there is no FindByKey
};
#endif
""")
    p=I+'libpk/CSoundAtmos.h'; t=rdp(p)
    def rep(u,v):
        nonlocal t
        assert t.count(u)==1,u; t=t.replace(u,v)
    rep('#include "libpk/PKCTRList.h"\n','#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST\n#define FABLE_RETAIL_PKCTRUNKEYEDLIST\n#include "libpk/PKCTRKeyedList.h"                                     // and PKCTRList.h\n')
    CM="""    virtual int IsEqual(const void* a, const void* b) const;
    virtual int IsLess(const void* a, const void* b) const;
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
"""
    rep('class CSoundAtmosList : public PKCTRList<CSoundAtmos> {                 // table 0x012B29B0\npublic:\n    CSoundAtmosList();\n'+CM,'class CSoundAtmosList : public PKCTRUnkeyedList<CSoundAtmos> {          // table 0x012B29B0; its base has 0x012B2920\npublic:\n    CSoundAtmosList();\n')
    i=t.index('class CSoundAtmosBankChannelList'); j=t.index('    CSoundAtmosChannel* FindBankChannel',i)
    t=t[:i]+"""class CSoundAtmosBankChannelList : public PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank> {   // table 0x012B28D8, its base has 0x012B2968: every channel of the system, by bank
public:
    CSoundAtmosBankChannelList();
"""+t[j:]
    i=t.index('// The channels of one atmosphere, in no order'); j=t.index('    PKCTRRedblackTree m_tree; ',i)
    t=t[:i]+"""// The channels of one atmosphere, in no order but that of their addresses.
class CSoundAtmosChannelList : public PKCTRUnkeyedList<CSoundAtmosChannel> {   // table 0x012B46B8, 0x30 bytes; its base has 0x012B4670
public:
    CSoundAtmosChannelList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CSoundAtmosChannel>(&m_tree), m_tree(allocator) { }               // 0x00C2CFE0
    virtual ~CSoundAtmosChannelList() { }                               // 0x00C2D030
"""+t[j:]
    i=t.index('class CSoundAtmosChannel : public LHA::CChannel {'); j=t.index('};\n',i)+3; c=t[i:j]; t=t[:i].rstrip('\n')+'\n'+t[j:]      # the key's owner stands before the list that is sorted by it
    k='    CSoundAtmos* m_pAtmos; '; assert c.count(k)==1; c=c.replace(k,'    LHA::CBank* const& GetBank() const;                                 // the key of CSoundAtmosBankChannelList: the bank of its driver group; inline in the four comparators\n'+k)
    k='// The two lists of the atmosphere system.'; assert t.count(k)==1; t=t.replace(k,c+'\n'+k)
    open(p,'w',newline='').write(t)
def lists_final():      # the system's two lists as retail has them; their functions are rows of the next kit
    p='rebuild/include/libpk/CSoundAtmos.h'; t=rdp(p)
    def rep(u,v):
        nonlocal t
        assert t.count(u)==1,(u,t.count(u)); t=t.replace(u,v)
    c='    unsigned char m_container[0x28];                                    // +0x08 a PKCTRRedblackTree\n'; assert t.count(c)==2; t=t.replace(c,'    PKCTRRedblackTree m_tree;                                           // +0x08\n')
    rep('    CSoundAtmosList();\n','    CSoundAtmosList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CSoundAtmos>(&m_tree), m_tree(allocator) { }                             // 0x00C15900\n    virtual ~CSoundAtmosList() { }                                      // 0x00C15950\n')
    rep('    CSoundAtmosBankChannelList();\n','    CSoundAtmosBankChannelList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>(&m_tree), m_tree(allocator) { }     // 0x00C159A0\n    virtual ~CSoundAtmosBankChannelList() { }                           // 0x00C154F0\n')
    m=re.search(r'// The two lists of the atmosphere system\.[^\n]*\n',t); t=t.replace(m[0],'// The two lists of the atmosphere system.\n')
    rep('FABLE_STATIC_ASSERT(sizeof(CFlagOverride) == 12);\n','''#ifdef FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETBANK                          // for the comparators: the group's class
#include "libpk/CDriverGroup.h"
inline LHA::CBank* const& CSoundAtmosChannel::GetBank() const { return reinterpret_cast<LHA::CBank* const&>(m_pGroup->m_pBank); }      // the group calls the bank's class CScriptHost, which implements LHA::CBank
#endif
FABLE_STATIC_ASSERT(sizeof(CFlagOverride) == 12);
''')
    open(p,'w',newline='').write(t)
C_='CSoundAtmosChannel'
def lists():    # the forwarders and adapters of the two list instances: only the item class changes
    for a in open(H+'/rows_main.txt').read().split():
        if not a.startswith('00c15') or a=='00c15540': continue
        t=rd(a); o=oldleaf(a); isA='CEventScript' in o; old,new=('CEventScript','CSoundAtmos') if isA else ('CEvent',C_); assert old in o,(a,o)
        leaf=o.replace('VCEventScript@@','VCSoundAtmos@@').replace('UCEvent@@','VCSoundAtmosChannel@@'); LEAF[a]=leaf
        t=re.sub(r'\bstruct CEvent;','class CSoundAtmosChannel;',t); t=t.replace(o,leaf); t=re.sub(r'\b%s\b'%old,new,t)
        why='the item class was %s; the list holds the %s (libpk/CSoundAtmos.h).'%(old,'atmospheres of the system, objects of the table 0x012B46FC' if isA else 'channels of an atmosphere or of the system, objects of the table 0x012B53B0')
        t=t.replace('// Leaf: '+leaf+'\n','// Leaf: '+leaf+'\n// Naming (%s): %s\n'%(K,why),1); assert K in t,a; wr(a,t)
XF='''{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
'''
M='LHA::CMixerConfiguration'
def rows():
    TR='type records of FableWin.pdb and Ego_r.pdb'
    wr('00c15540',head('00c15540','PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::TransferAllFrom -- reserves room for both counts, then takes every channel out of the source and adds it here','?TransferAllFrom@?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@UAEXPAV?$PKCTRList@VCSoundAtmosChannel@@@@@Z',D+'Slot 16 of the tables 0x012B28D8 (the channels of the atmosphere system, member +0x40 of PKCDeferredBank) and 0x012B2968.',flags='')+SA+'\ntemplate <class T, class V, const V& (T::*Getter)() const>\nvoid PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)\n'+XF+'\ntemplate void PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::TransferAllFrom(PKCTRList<CSoundAtmosChannel>* source);\n')
    wr('00c2cdc0',head('00c2cdc0','PKCTRUnkeyedList<CSoundAtmosChannel>::TransferAllFrom -- reserves room for both counts, then takes every channel out of the source and adds it here','?TransferAllFrom@?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@UAEXPAV?$PKCTRList@VCSoundAtmosChannel@@@@@Z',D+'Slot 16 of the tables 0x012B46B8 (the channels of one atmosphere, member +0x08 of CSoundAtmos) and 0x012B4670.',flags='')+SA+'\ntemplate <class T>\nvoid PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>* source)\n'+XF+'\ntemplate void PKCTRUnkeyedList<CSoundAtmosChannel>::TransferAllFrom(PKCTRList<CSoundAtmosChannel>* source);\n')
    wr('00c14ad0',head('00c14ad0','PKCDeferredBank::DeleteBankChannels(LHA::CBank*) -- as long as the system still has a channel that plays a group of the bank, tells the channel\'s atmosphere to delete it','?DeleteBankChannels@PKCDeferredBank@@QAEXPAVCBank@LHA@@@Z',D+'The list at +0x40 (table 0x012B28D8) is keyed by the first word of a channel\'s driver group, the bank (comparators 0x00C155F0 and 0x00C15640; CDriverGroup\'s constructor 0x00C1E6D0). The only caller, 0x00C08940, passes the bank it is about to delete.',flags='')
      +SA+'''
void PKCDeferredBank::DeleteBankChannels(LHA::CBank* bank)
{
    for (CSoundAtmosChannel* channel = m_channels.FindBankChannel(bank); channel; channel = m_channels.FindBankChannel(bank))
        channel->m_pAtmos->DeleteChannel(channel);
}
''')
    for a,n,s,f,m,slot in(('00c2c590','SetGainFaderSend','SetMaskBit16','0x00C0AEE0','gain',0),('00c2c600','SetPitchFaderSend','SetMaskBit8','0x00C0AF00','pitch',1)):
        wr(a,head(a,'CFlagOverride::%s(unsigned int, bool) -- under the library\'s lock, sets or clears one fader\'s %s bit and marks the fader as set here'%(n,m),'?%s@CFlagOverride@@UAEXI_N@Z'%n,'%s, slot %d of LHA::CMixerConfiguration (%s); the class name is descriptive. Table 0x012B4630.'%(n,slot,TR))+SA+PI+LK+'void __fastcall %s(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);   // %s\n\nvoid CFlagOverride::%s(unsigned int fader, bool on)\n{\n%s    %s(fader, on, &m_%sValue, &m_%sMask);\n}\n'%(s,f,n,GD,s,m,m))
    wr('00c2c6b0',head('00c2c6b0','CFlagOverride::CFlagOverride() -- no fader is set yet: both masks and both values are 0','??0CFlagOverride@@QAE@XZ',D+'Stores the table 0x012B4630, whose slots are those of LHA::CMixerConfiguration.',was='the class now comes from libpk/CSoundAtmos.h; its base was CFlagOverrideBase, a model of this row.')
      +'// The unit also emits the deleting destructors 0x00C2C6E0 and 0x00C147B0: they are Option S thin rows of it (no home change: both are compiler-generated).\n'+SA+'''
CFlagOverride::CFlagOverride()
    : m_pitchMask(0), m_pitchValue(0), m_gainMask(0), m_gainValue(0)
{
}
''')
    def thin(a,p,line,leaf,ident,flags='/EHsc'): wr(a,head(a,line,leaf,ident,flags=flags)+'// Option S thin row (no home change): the unit of 0x%s emits this function.\n'%p.upper()+inc(p))
    G="::`scalar deleting destructor'(unsigned int) -- runs the destructor%s and frees the object when bit 0 of the flags is set"
    thin('00c2c6e0','00c2c6b0','CFlagOverride'+G%' 0x00C147D0','??_GCFlagOverride@@UAEPAXI@Z',D+'Slot 2 of the table 0x012B4630.')
    thin('00c147b0','00c2c6b0',M+G%'','??_GCMixerConfiguration@LHA@@UAEPAXI@Z','LHA::CMixerConfiguration (%s): slot 2 of its table 0x012B2828, whose other two slots are _purecall.'%TR)
    thin('00c147d0','00c2cbd0','CFlagOverride::~CFlagOverride() -- nothing to release: the store of the table 0x012B2828 of LHA::CMixerConfiguration is all that is left','??1CFlagOverride@@UAE@XZ',D+'Called by the deleting destructor 0x00C2C6E0 and by the unwind funclets of the constructors that build a CFlagOverride.')
    thin('00c2c700','00c2cbd0','LHA::CAtmos::~CAtmos() -- stores the table 0x012B463C and nothing else','??1CAtmos@LHA@@UAE@XZ','LHA::CAtmos (%s). Called by the unwind funclets 0x012139DB and 0x01213A0B of the constructor and destructor of CSoundAtmos.'%TR)
    thin('00c2c710','00c2cbd0','LHA::CAtmos'+G%'','??_GCAtmos@LHA@@UAEPAXI@Z','LHA::CAtmos (%s): slot 7 of its table 0x012B463C, whose other seven slots are _purecall.'%TR)
    def meth(a,line,leaf,slot,body,extra=''): wr(a,head(a,line,leaf,'slot %d of LHA::CAtmos (%s), here table 0x012B46FC; the class name CSoundAtmos is descriptive.'%(slot,TR))+SA+PI+LK+extra+'\n'+body)
    wr('00c2c730',head('00c2c730','CSoundAtmos::GetMixerConfiguration() -- the mixer settings at +0x38','?GetMixerConfiguration@CSoundAtmos@@UAEPAVCMixerConfiguration@LHA@@XZ','slot 5 of LHA::CAtmos (%s), here table 0x012B46FC; the class name CSoundAtmos is descriptive.'%TR,flags='')+SA+'\nLHA::CMixerConfiguration* CSoundAtmos::GetMixerConfiguration()\n{\n    return &m_mixer;\n}\n')
    meth('00c2c750','CSoundAtmos::DeleteMe() -- under the library\'s lock, the system deletes this atmosphere','?DeleteMe@CSoundAtmos@@UAEXXZ',0,'void CSoundAtmos::DeleteMe()\n{\n%s    m_pSystem->DeleteAtmos(this);\n}\n'%GD)
    meth('00c2c7e0','CSoundAtmos::NewChannel(LHA::CBank&, unsigned int, float) -- makes a channel that plays a group of a bank and lets both parts of the system know; 0 when the bank has no such group','?NewChannel@CSoundAtmos@@UAEPAVCChannel@LHA@@AAVCBank@3@IM@Z',1,'''LHA::CChannel* CSoundAtmos::NewChannel(LHA::CBank& bank, unsigned int number, float gain)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CScriptHost* host = reinterpret_cast<CScriptHost*>(&bank);
    if (!host)
        return 0;
    CDriverGroup* group = host->FindGroup(number);
    if (!group)
        return 0;
    CSoundAtmosChannel* channel = new CSoundAtmosChannel(this, group, gain);
    reinterpret_cast<CDispatcherA_00c2c7e0*>(m_pSystem->m_pResources)->Register(reinterpret_cast<CEvent_00c2c7e0*>(channel));
    reinterpret_cast<CDispatcherB_00c2c7e0*>(m_pSystem->m_pInstances)->Register(reinterpret_cast<CEvent_00c2c7e0*>(channel));
    return channel;
}
''','''void* __cdecl operator new(unsigned int size);
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#include "libpk/CScriptHost.h"                    // the bank's class (it implements LHA::CBank): FindGroup 0x00C0E950
struct CEvent_00c2c7e0;                           // the channel, as the two rows below call it
struct CDispatcherA_00c2c7e0 { void Register(CEvent_00c2c7e0* channel); };   // 0x00C2A7F0, a member of the map system
struct CDispatcherB_00c2c7e0 { void Register(CEvent_00c2c7e0* channel); };   // 0x00C2BCF0, a member of the instance registry
''')
    wr('00c2c8f0',head('00c2c8f0','CSoundAtmos::DeleteChannel(LHA::CChannel*) -- under the library\'s lock, takes the channel out of both parts of the system and deletes it','?DeleteChannel@CSoundAtmos@@QAEXPAVCChannel@LHA@@@Z',D+'Not virtual. Callers: CSoundAtmosChannel::DeleteMe 0x00C38410, the destructor 0x00C2CC60 and PKCDeferredBank::DeleteBankChannels 0x00C14AD0; the channel is deleted through slot 3, ~CChannel in the LHA::CChannel type record.')+SA+PI+LK+'''struct CEvent_00c2c8f0;                           // the channel, as the two rows below call it
struct CAgentA_00c2c8f0 { void Handle(CEvent_00c2c8f0* channel); };          // 0x00C2A840, a member of the map system
struct CAgentB_00c2c8f0 { void Handle(CEvent_00c2c8f0* channel); };          // 0x00C2BD40, a member of the instance registry

void CSoundAtmos::DeleteChannel(LHA::CChannel* channel)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    reinterpret_cast<CAgentA_00c2c8f0*>(m_pSystem->m_pResources)->Handle(reinterpret_cast<CEvent_00c2c8f0*>(channel));
    reinterpret_cast<CAgentB_00c2c8f0*>(m_pSystem->m_pInstances)->Handle(reinterpret_cast<CEvent_00c2c8f0*>(channel));
    delete channel;
}
''')
    meth('00c2c970','CSoundAtmos::GetChannelCount() -- under the library\'s lock, the count of the channel list','?GetChannelCount@CSoundAtmos@@UAEIXZ',3,'unsigned int CSoundAtmos::GetChannelCount()\n{\n%s    return m_channels.GetCount();\n}\n'%GD)
    meth('00c2c9d0','CSoundAtmos::GetChannel(unsigned int) -- under the library\'s lock, one channel of the list by its index','?GetChannel@CSoundAtmos@@UAEPAVCChannel@LHA@@I@Z',4,'LHA::CChannel* CSoundAtmos::GetChannel(unsigned int index)\n{\n%s    return m_channels.GetItemByIndex(index);\n}\n'%GD)
    meth('00c2ca40','CSoundAtmos::AddToMapSystem(unsigned int, float, float, float, float, float) -- under the library\'s lock, hands itself and the values to the map system; the last value goes second','?AddToMapSystem@CSoundAtmos@@UAEHIMMMMM@Z',6,'int CSoundAtmos::AddToMapSystem(unsigned int id, float a, float b, float c, float d, float e)\n{\n%s    return static_cast<CEventFactory_00c2ca40*>(static_cast<void*>(m_pSystem->m_pResources))->Create(this, id, e, a, b, c, d);\n}\n'%GD,
      'struct CEventFactory_00c2ca40 { int Create(CSoundAtmos* atmos, unsigned int id, float e, float a, float b, float c, float d); };   // 0x00C2A490, a member of the map system\n')
    meth('00c2cad0','CSoundAtmos::Play(unsigned int, float, const LHA::CVector&, bool, bool) -- under the library\'s lock, takes the next event handle and starts an instance at a copy of the position','?Play@CSoundAtmos@@UAEHIMABVCVector@LHA@@_N1@Z',2,'''int CSoundAtmos::Play(unsigned int id, float gain, const LHA::CVector& position, bool a, bool b)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    LHA::CVector local(position);
    long handle = m_pSystem->m_pSoundSystem->EventManager->m_nextId++;
    return static_cast<CFactory_00c2cad0*>(static_cast<void*>(m_pSystem->m_pInstances))->Create(this, handle, id, gain, &local, a, b);
}
''','''#include "libpk/CSoundSystemOwner.h"              // CSoundSystem, CSoundEventManager
#include "engine/LHA_CEventPlayOptions.h"         // LHA::CVector
struct CFactory_00c2cad0 { int Create(CSoundAtmos* atmos, long handle, unsigned int id, float gain, const LHA::CVector* position, bool a, bool b); };   // 0x00C2BB10, a member of the instance registry
''')
    wr('00c2cbd0',head('00c2cbd0','CSoundAtmos::CSoundAtmos(PKCDeferredBank*) -- an atmosphere without channels that no fader setting changes; adds itself to the system\'s list','??0CSoundAtmos@@QAE@PAVPKCDeferredBank@@@Z',D+'Stores the table 0x012B46FC, the implementation of LHA::CAtmos (%s). PKCDeferredBank\'s member 0x00C14C40 (LHA::CAtmosSystem::NewAtmos) makes it.'%TR)
      +'// The unit also emits the inline destructors and the deleting destructors of the class, its bases and its members: they are thin rows of it.\n'+SA+'''
CSoundAtmos::CSoundAtmos(PKCDeferredBank* system)
    : m_pSystem(system), m_channels(0)
{
    m_pSystem->m_atmospheres.Add(this);
}
''')
    wr('00c2cc60',head('00c2cc60','CSoundAtmos::~CSoundAtmos() -- deletes the channels that are left, then takes itself out of the system\'s list','??1CSoundAtmos@@UAE@XZ',D+'Called by the deleting destructor 0x00C2D0A0, slot 7 of the table 0x012B46FC.')+SA+'''
CSoundAtmos::~CSoundAtmos()
{
    CSoundAtmosChannel* channel;
    while ((channel = m_channels.GetFirst()) != 0)
        DeleteChannel(channel);
    m_pSystem->m_atmospheres.Remove(this);
}
''')
    thin('00c2d0a0','00c2cbd0','CSoundAtmos'+G%' 0x00C2CC60','??_GCSoundAtmos@@UAEPAXI@Z','slot 7 of LHA::CAtmos (%s), here table 0x012B46FC; the class name CSoundAtmos is descriptive.'%TR)
    thin('00c2cd90','00c2cbd0','PKCTRUnkeyedList<CSoundAtmosChannel>::~PKCTRUnkeyedList() -- nothing to release: the store of the root table 0x012B1AB0 is all that is left','??1?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@UAE@XZ',D+'Called by the deleting destructor 0x00C2CFC0, slot 4 of the table 0x012B4670, and by the unwind funclets 0x012139E3, 0x01213A29, 0x01213A80 and 0x01213AA0 of the functions that build or destroy the channel list.')
    thin('00c2d030','00c2cbd0','CSoundAtmosChannelList::~CSoundAtmosChannelList() -- destroys the tree at +8; the store of the root table 0x012B1AB0 is what is left of the base destructors','??1CSoundAtmosChannelList@@UAE@XZ',D+'Called by the deleting destructor 0x00C2D080, slot 4 of the table 0x012B46B8, and by the unwind funclets 0x012139EB and 0x01213A13; inline in the destructor 0x00C2CC60 of the atmosphere.')
    thin('00c2d080','00c2cbd0','CSoundAtmosChannelList'+G%' 0x00C2D030','??_GCSoundAtmosChannelList@@UAEPAXI@Z',D+'Slot 4 of the table 0x012B46B8.')
    wr('00c2cfe0',head('00c2cfe0','CSoundAtmosChannelList::CSoundAtmosChannelList(PKCTRAllocator*) -- the channels of one atmosphere: hands the base the address of the tree at +8, then builds the tree with the allocator','??0CSoundAtmosChannelList@@QAE@PAUPKCTRAllocator@@@Z',D+'Stores the table 0x012B46B8. The constructor 0x00C2CBD0 of the atmosphere has the same code inline; nothing calls this copy.')+SA+'''
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the inline constructor out of line. File-local; never called.
void EmitCSoundAtmosChannelList()
{
    CSoundAtmosChannelList list(0);
}
}
''')
    def ch(a,line,leaf,slot,body,flags='/EHsc'): wr(a,head(a,line,leaf,'slot %d of LHA::CChannel (%s), here table 0x012B53B0; the class name CSoundAtmosChannel is descriptive.'%(slot,TR),flags=flags)+SA+(PI+LK if flags else '')+'\n'+body)
    ch('00c38400','CSoundAtmosChannel::GetMixerConfiguration() -- the mixer settings at +0x40','?GetMixerConfiguration@CSoundAtmosChannel@@UAEPAVCMixerConfiguration@LHA@@XZ',2,'LHA::CMixerConfiguration* CSoundAtmosChannel::GetMixerConfiguration()\n{\n    return &m_mixer;\n}\n','')
    ch('00c38410','CSoundAtmosChannel::DeleteMe() -- under the library\'s lock, the atmosphere deletes this channel','?DeleteMe@CSoundAtmosChannel@@UAEXXZ',0,'void CSoundAtmosChannel::DeleteMe()\n{\n%s    m_pAtmos->DeleteChannel(this);\n}\n'%GD)
    ch('00c38600','CSoundAtmosChannel::SetGain(float, float) -- under the library\'s lock, lets the gain move to a new value within a time','?SetGain@CSoundAtmosChannel@@UAEXMM@Z',1,'void CSoundAtmosChannel::SetGain(float gain, float time)\n{\n%s    m_gain.SetTarget(gain, 0.0f, time);\n}\n'%GD)
    wr('00c38470',head('00c38470','CSoundAtmosChannel::~CSoundAtmosChannel() -- takes the channel out of the system\'s list (+0x40) and out of its atmosphere\'s list (+8)','??1CSoundAtmosChannel@@UAE@XZ',D+'Called by the deleting destructor 0x00C38680, slot 3 of the table 0x012B53B0.')+SA+'''
CSoundAtmosChannel::~CSoundAtmosChannel()
{
    m_pAtmos->m_pSystem->m_channels.Remove(this);
    m_pAtmos->m_channels.Remove(this);
}
''')
    wr('00c38570',head('00c38570','CSoundAtmosChannel::CSoundAtmosChannel(CSoundAtmos*, CDriverGroup*, float) -- a channel that plays a group of drivers with a gain; adds itself to its atmosphere\'s list (+8) and to the system\'s (+0x40)','??0CSoundAtmosChannel@@QAE@PAVCSoundAtmos@@PAUCDriverGroup@@M@Z',D+'Stores the table 0x012B53B0, the implementation of LHA::CChannel (%s). CSoundAtmos::NewChannel 0x00C2C7E0 makes it.'%TR)
      +'// The unit also emits the deleting destructor 0x00C38680, an Option S thin row of it (no home change: it is compiler-generated).\n#define FABLE_RETAIL_FLAG_OVERRIDE_DESTRUCTOR_DECLARED\n'+SA+'''
CSoundAtmosChannel::CSoundAtmosChannel(CSoundAtmos* atmos, CDriverGroup* group, float gain)
    : m_pAtmos(atmos), m_pGroup(group)
{
    m_gain.SetImmediate(gain);
    m_pAtmos->m_channels.Add(this);
    m_pAtmos->m_pSystem->m_channels.Add(this);
}
''')
    thin('00c38680','00c38570','CSoundAtmosChannel'+G%' 0x00C38470','??_GCSoundAtmosChannel@@UAEPAXI@Z','slot 3 of LHA::CChannel (%s), here table 0x012B53B0; the class name CSoundAtmosChannel is descriptive.'%TR)
def callers():
    a='00c08940'; t=rd(a); x='struct COptionalHandler_00c08940 { void Handle(CEvent_00c08940* event); };   // 0x00C14AD0\n\n'; assert t.count(x)==1
    t=t.replace(x,'').replace('#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23\n','#include "libpk/CSoundAtmos.h"      // the atmosphere system at +0x64 (%s; was COptionalHandler_00c08940, a model of this row)\n#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23\n'%K,1)
    for u,v in(('    COptionalHandler_00c08940* m_pOptional;   // +0x64\n','    PKCDeferredBank* m_pAtmosSystem;       // +0x64\n'),('    if (m_pOptional)\n        m_pOptional->Handle(event);\n','    if (m_pAtmosSystem)\n        m_pAtmosSystem->DeleteBankChannels(reinterpret_cast<LHA::CBank*>(event));\n')): assert t.count(u)==1,u; t=t.replace(u,v)
    LEAF[a]=oldleaf(a); wr(a,t)
NAME={'00c153a0':'PKCTRList<CSoundAtmosChannel>::ForEach','00c15450':'PKCTRList<CSoundAtmos>::ForEach'}
def funclets():     # comments and Leaf lines that name the parent
    for l in open(H+'/funclets.tsv'):
        f,p=l.split(); g=glob.glob('rebuild/src/compiled/01/21/*_%s.cpp'%f)[0]; t=rdp(g); s=t; o=OLD[p]
        if p in LEAF: t=t.replace(o,LEAF[p])
        for u,v in(('CEventScript::CEventScript','CSoundAtmos::CSoundAtmos'),('~CScriptRoot','LHA::~CAtmos'),('~CEventContainer','~CSoundAtmosChannelList'),('PKCTRList<CEvent>','PKCTRUnkeyedList<CSoundAtmosChannel>'),('script-root interface','atmosphere interface'),('event container','channel list')): t=t.replace(u,v)
        t=re.sub(r'(#include "[^"]*)|\bCEventScript\b',lambda m:m[0] if m[1] else 'CSoundAtmos',t); t=re.sub(r'(#include "[^"]*)|\bCEventContainer\b',lambda m:m[0] if m[1] else 'CSoundAtmosChannelList',t)
        z=NAME.get(p) or re.search(r"^// (.+?)(?:\(| --)",rd(p),re.M)[1]      # the parent's own first line names it
        t=re.sub(r'(EH unwind funclet @ 0x[0-9A-F]{8} of )\S+( \(parent @)',lambda m:m[1]+z+m[2],t)
        if t!=s: open(g,'w',newline='').write(t)
if __name__=='__main__':
    LEN=collections.defaultdict(int)
    if os.path.exists(H+'/len.tsv'): LEN.update((l.split('\t')[0],int(l.split('\t')[1])) for l in open(H+'/len.tsv'))
    OLD={a:oldleaf(a) for a in open(H+'/rows_main.txt').read().split()}
    headers(); lists_final(); lists(); rows(); callers(); funclets()
    open(H+'/leaf.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(LEAF.items()))); print(len(LEAF),'rows; missing:',set(OLD)-set(LEAF))
    if os.path.exists(H+'/tests.py'): subprocess.run([sys.executable,H+'/tests.py'],check=True)
