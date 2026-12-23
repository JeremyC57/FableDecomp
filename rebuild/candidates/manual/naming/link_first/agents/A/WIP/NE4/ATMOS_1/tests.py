"""tests.py : (tree root, after edit.py's sources) tests that run the rows' own code; shared parts from ITEM_LISTS_1/tests.py and BANK_LISTS_1/tests.py"""
import os,re,glob
AA=os.path.dirname(os.path.abspath(__file__)); src=open(AA+'/../ITEM_LISTS_1/tests.py').read(); exec(src[:src.index("VIS='static void")])
b=open(AA+'/../BANK_LISTS_1/tests.py').read(); exec(b[b.index("REC='''"):b.index("def base():")])
NEWPAT.update(l.rstrip('\n').split('\t') for l in open(AA+'/newpat.tsv'))
O={}; LF=dict(l.rstrip('\n').split('\t') for l in open(AA+'/leaf.tsv'))
# --- the forwarders, constructors and adapters of PKCTRList<CSoundAtmos> and PKCTRList<CSoundAtmosChannel>
VISD='template <class T> void PKCTRItemAdapter<T>::Visit(void* item) { m_value->Visit(*static_cast<T**>(item)); }\n'
FO=[l for l in PURE.split('\n')]
def listrows():
    by={n:(c,x) for n,c,x in FWD.values()}; by['Remove']=('list->TList::Remove(&item);','slot != 6 || box.a != list || box.b != &item')
    for a,s in LF.items():
        if not a.startswith('00c15') or a=='00c15540': continue
        X='CSoundAtmosChannel' if 'VCSoundAtmosChannel@@' in s else 'CSoundAtmos'; m=re.match(r'\?(\w+)@',s); n=m[1] if m else s[:4]; L_='PKCTRList<%s>'%X
        cls='class %s { public: long w[3]; };\n'%X; sl='typedef %s TList;\nstruct SList : public TList { explicit SList(PKCContainer_00c17b70* impl) : TList(impl) { }  '%L_+PURE+' };\n'
        dt='' if 'PKCTRList<T>::~PKCTRList' in text(a) or 'FABLE_RETAIL_PKCTRLIST_DTOR' not in text(a) else 'template <class T> PKCTRList<T>::~PKCTRList() { ++g_nBase; }\n'
        g='static int g_nBase = 0; '
        if 'PKCTRItemAdapter' in s or n=='ForEach':
            spec=n=='ForEach'       # an explicit specialisation: the generic forwarder must not be defined for it, the other slots are
            body='static int g_nVisits = 0; static void* g_seen = 0; static void* g_freed = 0; static int g_nFreed = 0;\nvoid __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }\n'+cls+('' if n=='Visit' else VISD)+'typedef PKCTRItemAdapter<%s> TAdapter;\nstruct SVisitor : public PKCTRItemVisitor<%s> { virtual void Visit(%s* item) { ++g_nVisits; g_seen = item; } };\n'%(X,X,X)
            if spec: body+=IFACE+lines(a)+'''struct SBoxOne : public PKCContainer_00c17b70 { void* entry; int calls; SBoxOne() : entry(0), calls(0) { }  virtual void ForEach(void* v) { ++calls; static_cast<CVtable_012b1c90*>(v)->Visit(&entry); } };
'''+sl+'''static int Check()
{
    static %s item; static SBoxOne box; box.entry = &item; static SList front(&box); TList* list = &front; static SVisitor visitor;
    list->TList::ForEach(static_cast<PKCTRItemVisitor<%s>*>(&visitor));
    if (box.calls != 1 || g_nVisits != 1 || g_seen != &item || g_nFreed) return 1;
    return 0;
}
'''%(X,X)
            else:
                act={'Visit':'    adapter->TAdapter::Visit(&entries[1]); if (g_nVisits != 1 || g_seen != &items[1]) return 1;\n    adapter->TAdapter::Visit(&entries[0]); if (g_nVisits != 2 || g_seen != &items[0] || g_nFreed) return 2;\n',
                 '??1?':'    void* own = raw[0]; adapter->TAdapter::~TAdapter(); if (raw[0] == own || raw[0] == 0 || raw[1] != &visitor || raw[2] != raw || g_nFreed) return 1;\n',
                 '??_G':'    void* own = raw[0]; CVtable_012b1c90* base = adapter; base->~CVtable_012b1c90(); if (raw[0] == own || g_nFreed || raw[2] != raw) return 1;\n    base = new (raw) TAdapter(static_cast<PKCTRItemVisitor<%s>*>(&visitor)); delete base; if (g_nFreed != 1 || g_freed != raw) return 2;\n'%X}[n]
                body+='''static int Check()
{
    static %s items[2]; static %s* entries[2] = { &items[0], &items[1] }; static SVisitor visitor; static void* raw[3]; raw[2] = raw;
    TAdapter* adapter = new (raw) TAdapter(static_cast<PKCTRItemVisitor<%s>*>(&visitor));
%s    return 0;
}
'''%(X,X,X,act)
            what={'ForEach':'ForEach sends an adapter through the container, and the caller\'s visitor gets the item itself.','Visit':'the adapter hands the visitor the item, not the container\'s entry.','??1?':'the adapter\'s destructor leaves the table of its base behind and touches nothing else.','??_G':'through slot 1 the adapter\'s destructor runs, and the block is freed only when it is deleted.'}[n]
            O[a]=T(a,'%s: %s'%(L_,what),body); continue
        if n in by:
            call,bad=(z.replace('CDeferredTrigger',X) for z in by[n]); O[a]=T(a,'%s::%s makes one call, of the slot of the same name of the container at +4, with the arguments in order, and hands its answer back.'%(L_,n),
              IFACE+cls+g+dt+lines(a)+REC+sl+'static int Check()\n{\n    static CRecorder box; static %s item, other; box.give = &other; static SList front(&box); TList* list = &front;\n    %s\n    if (box.%s) return 1;\n    return 0;\n}\n'%(X,call,bad)); continue
        if n=='??0?': chk='    static void* raw[3]; raw[2] = raw; raw[1] = 0; new (raw) SList(reinterpret_cast<PKCContainer_00c17b70*>(&raw[2]));\n    if (raw[1] != &raw[2] || raw[2] != raw || raw[0] == 0 || g_nFreed) return 1;\n    return 0;\n'; what='the constructor keeps the container it is given at +4 and calls nothing on it.'
        elif n=='??1?': chk='    static void* raw[3]; raw[2] = raw; new (raw) SList(reinterpret_cast<PKCContainer_00c17b70*>(raw)); void* own = raw[0]; reinterpret_cast<TList*>(raw)->TList::~TList();\n    if (raw[0] == own || raw[0] == 0 || raw[1] != raw || raw[2] != raw || g_nFreed) return 1;\n    return 0;\n'; what='the destructor leaves another class table behind and touches nothing else.'
        else: chk='''    static void* raw[3]; raw[2] = raw; CTypedListBase* list = new (raw) SBare; void* own = raw[0]; list->~CTypedListBase();
    if (g_nBase != 1 || raw[0] == own || raw[2] != raw || g_nFreed) return 1;
    static void* other[2]; list = new (other) SBare; delete list;
    if (g_nBase != 2 || g_nFreed != 1 || g_freed != other) return 2;
    return 0;
'''; what='through slot 4 the destructor runs, and the object is freed only when it is deleted.'
        O[a]=T(a,'%s: %s'%(L_,what),IFACE+cls+g+dt+lines(a)+'static void* g_freed = 0; static int g_nFreed = 0;\nvoid __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }\n'+sl+'struct __declspec(novtable) SBare : public TList { SBare() : TList(0) { }  '+PURE+' };      // keeps the table its base stored\nstatic int Check()\n{\n'+chk+'}\n')
# --- the atmosphere classes: everything the rows call is defined here unless the row defines it, and writes down what it was asked
TREE='''static void* g_freed = 0; static int g_nFreed = 0; static int g_nTrees = 0; static void* g_treeDead = 0; static void* g_allocator = 0; static long g_nRoom = -1;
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
'''
ST='''static char g_log[512]; static void Log(const char* what) { std::strcat(g_log, what); std::strcat(g_log, " "); }
static int Said(const char* what) { int same = !std::strcmp(g_log, what); g_log[0] = 0; return same; }
static const void* g_a[8]; static float g_f[6]; static long g_n[4]; static int g_nLocks = 0;
'''
LOCK='''PKCCriticalSection::PKCCriticalSection() { }  PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_lock_0143bb14;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { m_pSection = section; m_tick = 0; if (section == &g_lock_0143bb14) { Log("("); ++g_nLocks; } }
PKCProtectionInstance::~PKCProtectionInstance() { Log(")"); --g_nLocks; }
'''
CM=''.join('%s int %s::%s(const void*, const void*) const { return 0; }\n'%(h,c,n) for h,c in(('template <class T>','PKCTRUnkeyedList<T>'),('template <class T, class V, const V& (T::*Getter)() const>','PKCTRMultiKeyedList<T, V, Getter>')) for n in('IsEqual','IsLess','IsKeyEqual','IsKeyLess'))
DEF=[('CRampedParam::SetImmediate','void CRampedParam::SetImmediate(float value) { Log("SetImmediate"); g_a[0] = this; m_value = value; }'),('CRampedParam::SetTarget','void CRampedParam::SetTarget(float target, float rate, float time) { Log("SetTarget"); g_a[0] = this; g_f[0] = target; g_f[1] = rate; g_f[2] = time; }'),
('CFlagOverride::CFlagOverride','CFlagOverride::CFlagOverride() { Log("flags"); m_pitchMask = m_pitchValue = m_gainMask = m_gainValue = 0x5a5a; }'),('CFlagOverride::SetGainFaderSend','void CFlagOverride::SetGainFaderSend(unsigned int, bool) { }'),('CFlagOverride::SetPitchFaderSend','void CFlagOverride::SetPitchFaderSend(unsigned int, bool) { }'),
('PKCDeferredBank::DeleteAtmos','void PKCDeferredBank::DeleteAtmos(LHA::CAtmos* atmos) { Log("DeleteAtmos"); g_a[0] = this; g_a[1] = atmos; }'),
('CSoundAtmos::CSoundAtmos','CSoundAtmos::CSoundAtmos(PKCDeferredBank* system) : m_pSystem(system), m_channels(0) { }'),('CSoundAtmos::~CSoundAtmos','CSoundAtmos::~CSoundAtmos() { Log("~atmos"); }'),('CSoundAtmos::DeleteMe','void CSoundAtmos::DeleteMe() { }'),('CSoundAtmos::NewChannel','LHA::CChannel* CSoundAtmos::NewChannel(LHA::CBank&, unsigned int, float) { return 0; }'),
('CSoundAtmos::Play','int CSoundAtmos::Play(unsigned int, float, const LHA::CVector&, bool, bool) { return 0; }'),('CSoundAtmos::GetChannelCount','unsigned int CSoundAtmos::GetChannelCount() { return 0; }'),('CSoundAtmos::GetChannel','LHA::CChannel* CSoundAtmos::GetChannel(unsigned int) { return 0; }'),('CSoundAtmos::GetMixerConfiguration','LHA::CMixerConfiguration* CSoundAtmos::GetMixerConfiguration() { return 0; }'),
('CSoundAtmos::AddToMapSystem','int CSoundAtmos::AddToMapSystem(unsigned int, float, float, float, float, float) { return 0; }'),('CSoundAtmos::DeleteChannel','void CSoundAtmos::DeleteChannel(LHA::CChannel* channel) { Log("DeleteChannel"); g_a[0] = this; g_a[1] = channel; m_channels.Remove(static_cast<CSoundAtmosChannel*>(channel)); if (m_pSystem) m_pSystem->m_channels.Remove(static_cast<CSoundAtmosChannel*>(channel)); }'),
('CSoundAtmosChannel::CSoundAtmosChannel','CSoundAtmosChannel::CSoundAtmosChannel(CSoundAtmos* atmos, CDriverGroup* group, float gain) : m_pAtmos(atmos), m_pGroup(group) { Log("channel"); g_f[0] = gain; }'),('CSoundAtmosChannel::~CSoundAtmosChannel','CSoundAtmosChannel::~CSoundAtmosChannel() { Log("~channel"); }'),('CSoundAtmosChannel::DeleteMe','void CSoundAtmosChannel::DeleteMe() { }'),('CSoundAtmosChannel::SetGain','void CSoundAtmosChannel::SetGain(float, float) { }'),('CSoundAtmosChannel::GetMixerConfiguration','LHA::CMixerConfiguration* CSoundAtmosChannel::GetMixerConfiguration() { return 0; }'),
('PKCTRUnkeyedList<T>::TransferAllFrom','template <class T> void PKCTRUnkeyedList<T>::TransferAllFrom(PKCTRList<T>*) { }'),('PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom','template <class T, class V, const V& (T::*Getter)() const> void PKCTRMultiKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>*) { }')]
SYS=CM+'''CSoundAtmosList::CSoundAtmosList() : PKCTRUnkeyedList<CSoundAtmos>(new (m_container) PKCTRRedblackTree(0)) { }
CSoundAtmosBankChannelList::CSoundAtmosBankChannelList() : PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>(new (m_container) PKCTRRedblackTree(0)) { }
template <class T, class V, const V& (T::*Getter)() const> T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& bank)
{
    Log("Find"); for (long i = 0; i < this->GetCount(); ++i) if (*reinterpret_cast<V*>(this->GetItemByIndex(i)->m_pGroup) == bank) return this->GetItemByIndex(i);
    return 0;
}
static PKCDeferredBank* NewSystem()      // the system as far as an atmosphere sees it: its two lists and the pointers
{
    PKCDeferredBank* system = static_cast<PKCDeferredBank*>(std::calloc(1, sizeof(PKCDeferredBank))); new (&system->m_atmospheres) CSoundAtmosList; new (&system->m_channels) CSoundAtmosBankChannelList;
    return system;
}
'''
def fixture(a,sysm=True):
    s=text(a); has=lambda n: n+'(' in s
    t=ST+(LOCK if 'PKCProtectionInstance' in s or a=='00c2cad0' else '')+IFACE.replace('PKCContainer_00c17b70::~PKCContainer_00c17b70() { }\n','PKCContainer_00c17b70::~PKCContainer_00c17b70() { }\n')+TREE+fw(a).split('template <class T, class V')[0]
    t+=''.join(d+'\n' for n,d in DEF if not has(n))
    if 'FLAG_OVERRIDE_DESTRUCTOR_DECLARED' in s: t+='CFlagOverride::~CFlagOverride() { }\n'
    return t+SYS
def A(a,what,chk,pre=''): O[a]=T(a,what,fixture(a)+pre+'static int Check()\n{\n'+chk+'    return 0;\n}\n')
NA='    PKCDeferredBank* system = NewSystem(); CSoundAtmos* atmos = new CSoundAtmos(system); '
NC='CSoundAtmosChannel* one = new CSoundAtmosChannel(atmos, 0, 1.0f); CSoundAtmosChannel* two = new CSoundAtmosChannel(atmos, 0, 1.0f); CSoundAtmosChannel* three = new CSoundAtmosChannel(atmos, 0, 1.0f); '
CLR='g_log[0] = 0; g_nFreed = 0; '
def atmos():
    for a,n,f,v,m in(('00c2c590','SetGainFaderSend','SetMaskBit16','m_gainValue','m_gainMask'),('00c2c600','SetPitchFaderSend','SetMaskBit8','m_pitchValue','m_pitchMask')):
        A(a,'%s hands the fader, the state and its own two words to %s, under the lock.'%(n,f),'''    CFlagOverride flags; %sflags.CFlagOverride::%s(7, true);
    if (!Said("( bit ) ") || g_n[0] != 7 || g_n[1] != 1 || g_a[0] != &flags.%s || g_a[1] != &flags.%s || g_nLocks) return 1;
    flags.CFlagOverride::%s(0xffffffffUL, false);
    if (!Said("( bit ) ") || g_n[0] != -1 || g_n[1] != 0) return 2;
'''%(CLR,n,v,m,n),'void __fastcall %s(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched) { Log("bit"); g_n[0] = (long)index; g_n[1] = set; g_a[0] = pMask; g_a[1] = pTouched; }\n'%f)
    A('00c2c6b0','the constructor clears the four words at +4 to +0xa and nothing behind them.','''    static unsigned long raw[4]; raw[0] = 0; raw[1] = raw[2] = raw[3] = 0xffffffffUL; new (raw) CFlagOverride;
    if (raw[0] == 0 || raw[1] != 0 || raw[2] != 0 || raw[3] != 0xffffffffUL) return 1;
''')
    bare=lambda c,v: 'struct __declspec(novtable) SBare : public %s { %s };      // keeps the table its base stored\n'%(c,v)
    MX='virtual void SetGainFaderSend(unsigned int, bool) { }  virtual void SetPitchFaderSend(unsigned int, bool) { }'
    AT='virtual void DeleteMe() { }  virtual LHA::CChannel* NewChannel(LHA::CBank&, unsigned int, float) { return 0; }  virtual int Play(unsigned int, float, const LHA::CVector&, bool, bool) { return 0; }  virtual unsigned int GetChannelCount() { return 0; }  virtual LHA::CChannel* GetChannel(unsigned int) { return 0; }  virtual LHA::CMixerConfiguration* GetMixerConfiguration() { return 0; }  virtual int AddToMapSystem(unsigned int, float, float, float, float, float) { return 0; }'
    def dele(a,base,obj,pre='',log='',what='',words=4):
        A(a,what or 'through its slot the destructor runs, and the object is freed only when it is deleted.','''    static unsigned long raw[%d]; for (int i = 1; i < %d; ++i) raw[i] = 0x1111UL * i; %s* object = new (raw) %s; unsigned long own = raw[0]; %s
    object->~%s(); if (!Said("%s") || g_nFreed) return 1;
    object = new (raw) %s; %sdelete object; if (!Said("%s") || g_nFreed != 1 || g_freed != raw || own == 0) return 2;
'''%(words,words,base,obj,CLR,base.split('::')[-1],log,obj,CLR,log),pre)
    dele('00c2c6e0','LHA::CMixerConfiguration','CFlagOverride'); dele('00c147b0','LHA::CMixerConfiguration','SBare',bare('LHA::CMixerConfiguration',MX)); dele('00c2c710','LHA::CAtmos','SBare',bare('LHA::CAtmos',AT))
    def plain(a,call,obj,pre='',what='the destructor leaves another class table behind and touches nothing else.'):
        A(a,what,'''    static unsigned long raw[5]; for (int i = 0; i < 5; ++i) raw[i] = 0x1111UL * i; %s* object = new (raw) %s; unsigned long own = raw[0], one = raw[1], two = raw[2]; %s
    object->%s; if (raw[0] == own || raw[0] == 0 || raw[1] != one || raw[2] != two || raw[3] != 0x3333UL || raw[4] != 0x4444UL || g_nFreed) return 1;
'''%(obj,obj,CLR,call),pre)
    plain('00c147d0','CFlagOverride::~CFlagOverride()','CFlagOverride'); plain('00c2c700','LHA::CAtmos::~CAtmos()','SFull','struct SFull : public LHA::CAtmos { %s };\n'%AT)
    plain('00c2cd90','PKCTRUnkeyedList<CSoundAtmosChannel>::~PKCTRUnkeyedList()','SFull','struct SFull : public PKCTRUnkeyedList<CSoundAtmosChannel> { SFull() : PKCTRUnkeyedList<CSoundAtmosChannel>(0) { }  %s };\n'%PURE)
    A('00c2c730','the mixer settings are the member at +0x38.','    CSoundAtmos* atmos = static_cast<CSoundAtmos*>(std::malloc(sizeof(CSoundAtmos))); if (reinterpret_cast<char*>(atmos->CSoundAtmos::GetMixerConfiguration()) != reinterpret_cast<char*>(atmos) + 0x38) return 1;\n')
    A('00c38400','the mixer settings are the member at +0x40.','    CSoundAtmosChannel* channel = static_cast<CSoundAtmosChannel*>(std::malloc(sizeof(CSoundAtmosChannel))); if (reinterpret_cast<char*>(channel->CSoundAtmosChannel::GetMixerConfiguration()) != reinterpret_cast<char*>(channel) + 0x40) return 1;\n')
    A('00c2c750','DeleteMe asks the system, under the lock, to delete this atmosphere.',NA+CLR+'atmos->CSoundAtmos::DeleteMe();\n    if (!Said("( DeleteAtmos ) ") || g_a[0] != system || g_a[1] != atmos) return 1;\n')
    A('00c2c7e0','no bank or an unknown group gives 0 and makes nothing; a known one gives a new channel that both parts of the system hear of, under the lock.',NA+CLR+'''static int bank, first, second; system->m_pResources = reinterpret_cast<CResourceRegistry*>(&first); system->m_pInstances = reinterpret_cast<CInstanceRegistry*>(&second);
    if (atmos->CSoundAtmos::NewChannel(*static_cast<LHA::CBank*>(0), 3, 2.5f) != 0 || !Said("( ) ")) return 1;
    if (atmos->CSoundAtmos::NewChannel(*reinterpret_cast<LHA::CBank*>(&bank), 3, 2.5f) != 0 || !Said("( FindGroup ) ") || g_a[2] != &bank || g_n[0] != 3) return 2;
    static int group; g_group = reinterpret_cast<CDriverGroup*>(&group);
    CSoundAtmosChannel* channel = static_cast<CSoundAtmosChannel*>(atmos->CSoundAtmos::NewChannel(*reinterpret_cast<LHA::CBank*>(&bank), 4, 2.5f));
    if (!channel || !Said("( FindGroup flags channel first second ) ") || g_n[0] != 4 || g_a[3] != &first || g_a[4] != channel || g_a[5] != &second || g_a[6] != channel) return 3;
    if (channel->m_pAtmos != atmos || channel->m_pGroup != g_group || g_f[0] != 2.5f) return 4;
''','''static CDriverGroup* g_group = 0; CDriverGroup* CScriptHost::FindGroup(unsigned long number) { Log("FindGroup"); g_a[2] = this; g_n[0] = (long)number; return g_group; }
void CDispatcherA_00c2c7e0::Register(CEvent_00c2c7e0* channel) { Log("first"); g_a[3] = this; g_a[4] = channel; }  void CDispatcherB_00c2c7e0::Register(CEvent_00c2c7e0* channel) { Log("second"); g_a[5] = this; g_a[6] = channel; }
''')
    A('00c2c8f0','both parts of the system hear of the channel before it is destroyed and freed, all under the lock.',NA+NC+CLR+'''static int first, second; system->m_pResources = reinterpret_cast<CResourceRegistry*>(&first); system->m_pInstances = reinterpret_cast<CInstanceRegistry*>(&second);
    atmos->DeleteChannel(two); if (!Said("( first second ~channel ) ") || g_a[3] != &first || g_a[4] != two || g_a[5] != &second || g_a[6] != two || g_nFreed != 1 || g_freed != two) return 1;
    atmos->DeleteChannel(0); if (!Said("( first second ) ") || g_nFreed != 1) return 2;
''','void CAgentA_00c2c8f0::Handle(CEvent_00c2c8f0* channel) { Log("first"); g_a[3] = this; g_a[4] = channel; }  void CAgentB_00c2c8f0::Handle(CEvent_00c2c8f0* channel) { Log("second"); g_a[5] = this; g_a[6] = channel; }\n')
    fill='atmos->m_channels.Add(one); atmos->m_channels.Add(two); atmos->m_channels.Add(three); '
    A('00c2c970','the count is that of the atmosphere\'s own channel list, read under the lock.',NA+NC+CLR+'\n    if (atmos->CSoundAtmos::GetChannelCount() != 0 || !Said("( ) ")) return 1;\n    '+fill+'if (atmos->CSoundAtmos::GetChannelCount() != 3 || !Said("( ) ")) return 2;\n')
    A('00c2c9d0','the channel comes from the atmosphere\'s own list by its index, under the lock.',NA+NC+fill+CLR+'\n    if (atmos->CSoundAtmos::GetChannel(1) != two || !Said("( ) ") || atmos->CSoundAtmos::GetChannel(2) != three || atmos->CSoundAtmos::GetChannel(3) != 0) return 1;\n')
    A('00c2ca40','the map system gets the atmosphere, the id, the last value and then the other four in order; its answer comes back.',NA+CLR+'''static int maps; system->m_pResources = reinterpret_cast<CResourceRegistry*>(&maps);
    if (atmos->CSoundAtmos::AddToMapSystem(9, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f) != 77 || !Said("( map ) ") || g_a[0] != &maps || g_a[1] != atmos || g_n[0] != 9) return 1;
    if (g_f[0] != 5.0f || g_f[1] != 1.0f || g_f[2] != 2.0f || g_f[3] != 3.0f || g_f[4] != 4.0f) return 2;
''','int CEventFactory_00c2ca40::Create(CSoundAtmos* atmos, unsigned int id, float e, float a, float b, float c, float d) { Log("map"); g_a[0] = this; g_a[1] = atmos; g_n[0] = (long)id; g_f[0] = e; g_f[1] = a; g_f[2] = b; g_f[3] = c; g_f[4] = d; return 77; }\n')
    A('00c2cad0','each call takes the next handle of the event manager and passes a copy of the position; the answer comes back.',NA+CLR+'''static int part; system->m_pInstances = reinterpret_cast<CInstanceRegistry*>(&part);
    static char sound[0x84], events[0x890]; *reinterpret_cast<void**>(sound + 0x38) = events; *reinterpret_cast<long*>(events + 0x88c) = 41; system->m_pSoundSystem = reinterpret_cast<CSoundSystem*>(sound);
    LHA::CVector place; place.X = 1.5f; place.Y = -2.0f; place.Z = 3.0f;
    if (atmos->CSoundAtmos::Play(6, 0.5f, place, true, false) != 78 || !Said("( play ) ") || g_a[0] != &part || g_a[1] != atmos || g_n[0] != 41 || g_n[1] != 6 || g_n[2] != 1 || g_n[3] != 0) return 1;
    if (g_f[0] != 0.5f || g_f[1] != 1.5f || g_f[2] != -2.0f || g_f[3] != 3.0f || g_a[2] == &place) return 2;
    atmos->CSoundAtmos::Play(6, 0.5f, place, false, true); if (g_n[0] != 42 || g_n[2] != 0 || g_n[3] != 1 || *reinterpret_cast<long*>(events + 0x88c) != 43) return 3;
''','int CFactory_00c2cad0::Create(CSoundAtmos* atmos, long handle, unsigned int id, float gain, const LHA::CVector* position, bool a, bool b) { Log("play"); g_a[0] = this; g_a[1] = atmos; g_a[2] = position; g_n[0] = handle; g_n[1] = (long)id; g_n[2] = a; g_n[3] = b; g_f[0] = gain; g_f[1] = position->X; g_f[2] = position->Y; g_f[3] = position->Z; return 78; }\n')
    A('00c2cbd0','a new atmosphere knows its system, has a list without channels and mixer settings, and is in the system\'s list.','''    PKCDeferredBank* system = NewSystem(); g_allocator = system; %sint trees = g_nTrees; CSoundAtmos* atmos = new CSoundAtmos(system);
    if (atmos->m_pSystem != system || !Said("flags ") || g_nTrees != trees + 1 || g_allocator != 0 || atmos->m_channels.GetCount() != 0 || atmos->m_mixer.m_gainMask != 0x5a5a) return 1;
    if (system->m_atmospheres.GetCount() != 1 || system->m_atmospheres.GetFirst() != atmos || system->m_channels.GetCount() != 0) return 2;
    CSoundAtmos* second = new CSoundAtmos(system); if (system->m_atmospheres.GetCount() != 2 || system->m_atmospheres.GetItemByIndex(1) != second) return 3;
'''%CLR)
    A('00c2cc60','the destructor deletes every channel that is left, takes the atmosphere out of the system\'s list and destroys its own list.',NA+NC+fill+'system->m_atmospheres.Add(atmos); '+CLR+'''int trees = g_nTrees; PKCTRRedblackTree* tree = &atmos->m_channels.m_tree;
    atmos->CSoundAtmos::~CSoundAtmos(); if (!Said("DeleteChannel DeleteChannel DeleteChannel ") || g_a[1] != three || g_a[0] != atmos) return 1;
    if (system->m_atmospheres.GetCount() != 0 || g_nTrees != trees - 1 || g_treeDead != tree || g_nFreed) return 2;
''')
    A('00c2d0a0','through slot 7 the destructor runs, and the object is freed only when it is deleted.',"""    PKCDeferredBank* system = NewSystem(); static unsigned long raw[0x44 / 4]; LHA::CAtmos* object = new (raw) CSoundAtmos(system); """+CLR+"""
    object->~CAtmos(); if (!Said("~atmos ") || g_nFreed) return 1;
    object = new (raw) CSoundAtmos(system); """+CLR+"""delete object; if (!Said("~atmos ") || g_nFreed != 1 || g_freed != raw) return 2;
""")
    A('00c38680','through slot 3 the destructor runs, and the object is freed only when it is deleted.',NA+"""static unsigned long raw[0x4c / 4]; LHA::CChannel* object = new (raw) CSoundAtmosChannel(atmos, 0, 1.0f); """+CLR+"""
    object->~CChannel(); if (!Said("~channel ") || g_nFreed) return 1;
    object = new (raw) CSoundAtmosChannel(atmos, 0, 1.0f); """+CLR+"""delete object; if (!Said("~channel ") || g_nFreed != 1 || g_freed != raw) return 2;
""")
    A('00c2cfe0','the base gets the container at +8, which is built with the allocator.','''    static unsigned long raw[13]; raw[12] = 0x7777UL; CSoundAtmosChannelList* list = new (raw) CSoundAtmosChannelList(reinterpret_cast<PKCTRAllocator*>(0x1234));
    if (raw[1] != reinterpret_cast<unsigned long>(&raw[2]) || &list->m_tree != reinterpret_cast<PKCTRRedblackTree*>(&raw[2]) || g_allocator != reinterpret_cast<void*>(0x1234) || g_nTrees != 1 || raw[12] != 0x7777UL || raw[0] == 0) return 1;
''')
    A('00c2d030','the destructor destroys the tree at +8 and frees nothing.','''    static unsigned long raw[12]; CSoundAtmosChannelList* list = new (raw) CSoundAtmosChannelList(0); unsigned long own = raw[0]; g_nFreed = 0;
    list->CSoundAtmosChannelList::~CSoundAtmosChannelList(); if (g_nTrees != 0 || g_treeDead != &raw[2] || raw[0] == own || g_nFreed) return 1;
''')
    A('00c2d080','through slot 4 the list is destroyed, and it is freed only when it is deleted.','''    static unsigned long raw[12]; CTypedListBase* list = new (raw) CSoundAtmosChannelList(0); g_nFreed = 0;
    list->~CTypedListBase(); if (g_nTrees != 0 || g_treeDead != &raw[2] || g_nFreed) return 1;
    list = new (raw) CSoundAtmosChannelList(0); g_nFreed = 0; delete list; if (g_nTrees != 0 || g_nFreed != 1 || g_freed != raw) return 2;
''')
    for a,C,TB,mk in(('00c2cdc0','CSoundAtmosChannelList','PKCTRUnkeyedList<CSoundAtmosChannel>','new CSoundAtmosChannelList(0)'),('00c15540','CSoundAtmosBankChannelList','PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>','new CSoundAtmosBankChannelList')):
        A(a,'TransferAllFrom reserves room for both counts, moves every channel over in order and leaves the source empty.',NA+NC+'''
    typedef %s TBase; %s* to = %s; %s* from = %s; to->Add(one); from->Add(two); from->Add(three); g_nRoom = -1;
    to->TBase::TransferAllFrom(from); if (g_nRoom != 3 || from->GetCount() != 0 || to->GetCount() != 3 || to->GetItemByIndex(0) != one || to->GetItemByIndex(1) != two || to->GetItemByIndex(2) != three) return 1;
'''%(TB,C,mk,C,mk))
    A('00c14ad0','every channel of the bank is deleted by its own atmosphere; the channels of another bank stay.','''    PKCDeferredBank* system = NewSystem(); CSoundAtmos* atmos = new CSoundAtmos(system); CSoundAtmos* second = new CSoundAtmos(system); static int bankA, bankB; static void* groupA[2] = { &bankA }; static void* groupB[2] = { &bankB };
    CSoundAtmosChannel* one = new CSoundAtmosChannel(atmos, reinterpret_cast<CDriverGroup*>(groupA), 1.0f); CSoundAtmosChannel* two = new CSoundAtmosChannel(atmos, reinterpret_cast<CDriverGroup*>(groupB), 1.0f); CSoundAtmosChannel* three = new CSoundAtmosChannel(second, reinterpret_cast<CDriverGroup*>(groupA), 1.0f);
    system->m_channels.Add(one); system->m_channels.Add(two); system->m_channels.Add(three); g_log[0] = 0;
    system->DeleteBankChannels(reinterpret_cast<LHA::CBank*>(&bankA)); if (!Said("Find DeleteChannel Find DeleteChannel Find ") || g_a[0] != second || g_a[1] != three || system->m_channels.GetCount() != 1 || system->m_channels.GetFirst() != two) return 1;
    system->DeleteBankChannels(reinterpret_cast<LHA::CBank*>(&bankA)); if (!Said("Find ") || system->m_channels.GetCount() != 1) return 2;
''')
    A('00c38410','DeleteMe asks the atmosphere, under the lock, to delete this channel.',NA+NC+CLR+'two->CSoundAtmosChannel::DeleteMe();\n    if (!Said("( DeleteChannel ) ") || g_a[0] != atmos || g_a[1] != two) return 1;\n')
    A('00c38600','SetGain gives the gain at +0xc a new target to reach within the time, under the lock.',NA+NC+CLR+'two->CSoundAtmosChannel::SetGain(0.25f, 3.0f);\n    if (!Said("( SetTarget ) ") || g_a[0] != &two->m_gain || reinterpret_cast<char*>(&two->m_gain) != reinterpret_cast<char*>(two) + 0xc || g_f[0] != 0.25f || g_f[1] != 0.0f || g_f[2] != 3.0f) return 1;\n')
    A('00c38470','the destructor takes the channel out of the system\'s list and out of its atmosphere\'s, and leaves the others.',NA+NC+fill+'system->m_channels.Add(one); system->m_channels.Add(two); '+CLR+'''
    one->CSoundAtmosChannel::~CSoundAtmosChannel(); if (system->m_channels.GetCount() != 1 || system->m_channels.GetFirst() != two || atmos->m_channels.GetCount() != 2 || atmos->m_channels.GetFirst() != two || g_nFreed) return 1;
''')
    A('00c38570','a new channel keeps its atmosphere and group, sets its gain at once and joins both lists.',NA+CLR+'''static int group; CSoundAtmosChannel* channel = new CSoundAtmosChannel(atmos, reinterpret_cast<CDriverGroup*>(&group), 2.5f);
    if (!Said("flags SetImmediate ") || channel->m_pAtmos != atmos || channel->m_pGroup != reinterpret_cast<CDriverGroup*>(&group) || g_a[0] != &channel->m_gain || channel->m_gain.m_value != 2.5f || channel->m_gain.m_bAngle || channel->m_mixer.m_gainMask != 0x5a5a) return 1;
    if (atmos->m_channels.GetCount() != 1 || atmos->m_channels.GetFirst() != channel || system->m_channels.GetCount() != 1 || system->m_channels.GetFirst() != channel) return 2;
''')
listrows(); atmos()
for a,t in O.items(): open(t_(a),'w',newline='').write(t)
FN=[l.split() for l in open(AA+'/funclets.tsv')]
for f,p in FN: open(t_(f),'w',newline='').write(O[p].replace('// Behaviour test for 0x%s:'%p.upper(),'// Behaviour test for the unwind funclet 0x%s, through its parent 0x%s:'%(f.upper(),p.upper())).replace('printf("%s FAIL'%p,'printf("%s FAIL'%f).replace('printf("%s\\n")'%pat(p),'printf("%s\\n")'%pat(f)))
print(len(O),'tests,',len(FN),'of funclets')
