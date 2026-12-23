# --- the rows of the bank and its samples: everything they call is defined here unless the row defines it, and writes down what it was asked
def code(a): return re.sub(r'//.*','',text(a))
RECS='''static char g_log[512]; static void Log(const char* what) { std::strcat(g_log, what); std::strcat(g_log, " "); }
static int Said(const char* what) { int same = !std::strcmp(g_log, what); if (!same) std::printf("[%s] ", g_log); g_log[0] = 0; return same; }
static char* g_base = 0; static void At(const char* what, const void* where) { char s[64]; std::sprintf(s, "%s:%lx", what, (unsigned long)((const char*)where - g_base)); Log(s); }
static const void* g_a[8]; static long g_n[8]; static int g_nLocks = 0; static void* g_freed = 0; static int g_nFreed = 0; static size_t g_size = 0; static long g_mode[4]; static int g_nMode = 0; static void* g_allocator = &g_base;
void* __cdecl operator new(size_t size) { g_size = size; return std::calloc(1, size); }
void __cdecl operator delete(void* block) { g_freed = block; ++g_nFreed; }
'''
LK='''PKCCriticalSection::PKCCriticalSection() { }  PKCCriticalSection::~PKCCriticalSection() { }
PKCCriticalSection g_lock_0143bb14;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { m_pSection = section; m_tick = 0; if (section == &g_lock_0143bb14) { Log("("); ++g_nLocks; } }
PKCProtectionInstance::~PKCProtectionInstance() { Log(")"); --g_nLocks; }
'''
CONT='''struct SBox { void* items[16]; long count; };
#define THEBOX (reinterpret_cast<SBox*>(FIELD))
CLS::~CLS() { At("~list", this); }
int CLS::IsArray() { return 0; }  int CLS::IsTree() { return 0; }  void CLS::MorphToArray(void* owner) { At("array", owner); }  void CLS::MorphToTree(void* owner) { At("tree", owner); }  void CLS::Reserve(long) { }
void CLS::Add(void*, void* item) { THEBOX->items[THEBOX->count++] = item; }
void CLS::Remove(void*, void* item)
{
    for (long i = 0; i < THEBOX->count; ++i)
        if (THEBOX->items[i] == item) { for (long j = i + 1; j < THEBOX->count; ++j) THEBOX->items[j - 1] = THEBOX->items[j]; --THEBOX->count; return; }
}
void* CLS::Find(void*, const void*) { return 0; }  void* CLS::FindByKey(void*, const void*) { return 0; }  void* CLS::GetItemByIndex(long index) { return index < THEBOX->count ? THEBOX->items[index] : 0; }
long CLS::GetCount() { return THEBOX->count; }  void* CLS::GetFirst() { return THEBOX->count ? THEBOX->items[0] : 0; }  void* CLS::GetLast() { return 0; }
void CLS::ForEach(void* visitor) { for (long i = 0; i < THEBOX->count; ++i) VISIT }
'''
MORPH='PKCTRMorphable::PKCTRMorphable(long mode) { Implementation = reinterpret_cast<PKCContainer_00c17b70*>(std::calloc(1, 0x80)); g_mode[g_nMode++ & 3] = mode; }\n'+CONT.replace('CLS','PKCTRMorphable').replace('FIELD','Implementation')
RB='PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { g_allocator = allocator; PAllocator = reinterpret_cast<PKCTRAllocator*>(std::calloc(1, 0x80)); }\n'+CONT.split('\n',2)[2].replace('CLS','PKCTRRedblackTree').replace('THEBOX','(reinterpret_cast<SBox*>(PAllocator))')
QF='template <class T, class V, const V& (T::*Getter)() const> '
TQ=''.join('%s %s<%s>::%s\n'%(h+r,c,g,b) for c,h,g in(('PKCTRKeyedList',QF,'T, V, Getter'),('PKCTRMultiKeyedList',QF,'T, V, Getter'),('PKCTRUnkeyedList','template <class T> ','T')) for r,b in
  [('int','%s(const void*, const void*) const { return 0; }'%n) for n in('IsEqual','IsLess','IsKeyEqual','IsKeyLess')]+[('void','TransferAllFrom(PKCTRList<T>*) { }')]+([('T*','FindByKey(const V& key) { for (long i = 0; i < this->GetCount(); ++i) if (!std::memcmp(&(this->GetItemByIndex(i)->*Getter)(), &key, sizeof(V))) return this->GetItemByIndex(i);  return 0; }')] if g!='T' else []))
D2=[('CStreamSoundBank::CStreamSoundBank','CStreamSoundBank::CStreamSoundBank(CSoundSystem* system) : m_bufferedSamples(1), m_drivers(1), m_deferredTriggers(1), m_groups(0) { Log("bank"); m_pStream = 0; m_pSystem = system; }'),
('CStreamSoundBank::~CStreamSoundBank','CStreamSoundBank::~CStreamSoundBank() { At("~bank", this); }'),
('CStreamSoundBank::DeleteMe','void CStreamSoundBank::DeleteMe() { }'),('CStreamSoundBank::GetAudioDriverCount','unsigned int CStreamSoundBank::GetAudioDriverCount() { return 0; }'),('CStreamSoundBank::GetAudioDriver','LHA::CDriver* CStreamSoundBank::GetAudioDriver(unsigned int) { return 0; }'),
('CStreamSoundBank::RemoveDeferredTriggerTable','void CStreamSoundBank::RemoveDeferredTriggerTable() { At("triggers", this); }'),('CStreamSoundBank::GetDeferredTriggerParams','int CStreamSoundBank::GetDeferredTriggerParams(unsigned int, unsigned int&, unsigned int&) { return 0; }'),
('CStreamSoundBank::SetBinaryLocation','bool CStreamSoundBank::SetBinaryLocation(const unsigned short*) { return false; }'),('CStreamSoundBank::DeleteAllGroups','void CStreamSoundBank::DeleteAllGroups() { At("groups", this); }'),
('CStreamSoundBank::DeleteAllDrivers','void CStreamSoundBank::DeleteAllDrivers() { At("drivers", this); }'),('CStreamSoundBank::DeleteAllSamples','void CStreamSoundBank::DeleteAllSamples() { At("samples", this); }'),
('CStreamSoundBank::GetDriver','CDriver* CStreamSoundBank::GetDriver(unsigned long index) { Log("driver"); return m_drivers.GetItemByIndex((long)index); }'),
('CStreamSoundBank::GetAlignment','unsigned long CStreamSoundBank::GetAlignment() const { Log("alignment"); return 0x300; }'),('CStreamSoundBank::Lock','void CStreamSoundBank::Lock() { Log("bank.Lock"); }'),('CStreamSoundBank::Unlock','void CStreamSoundBank::Unlock() { Log("bank.Unlock"); }'),
('CItemDispatcher::CItemDispatcher','CItemDispatcher::CItemDispatcher() : m_items(7), m_names(7) { At("items", this); g_nMode = 0; }'),('CItemDispatcher::~CItemDispatcher','CItemDispatcher::~CItemDispatcher() { At("~items", this); }'),
('CSample::CSample','CSample::CSample(CStreamSoundBank* bank, const CAudioFormat& format) { Log("sample"); m_pHost = bank; g_a[7] = &format; }'),('CSample::~CSample','CSample::~CSample() { Log("~sample"); }'),
('CSample::ReadIntoBuffer','long CSample::ReadIntoBuffer(CSoundEventManager*, CStreamBuffer*) { return 0; }'),('CSample::GetHeaderSize','long CSample::GetHeaderSize() { return 0; }'),('CSample::GetStreamPosition','long CSample::GetStreamPosition() { return 0; }')]
def sample(c,args,init,names):
    r=[('%s::%s'%(c,c),'%s::%s(%s) : %s'%(c,c,args,init)),('%s::~%s'%(c,c),'%s::~%s() { Log("~%s"); }'%(c,c,c))]
    for n,p in names: r.append(('%s::%s'%(c,n),'long %s::%s(%s) { return 0; }'%(c,n,p)))
    return r
D2+=sample('CStreamedSample','CStreamSoundBank* bank, unsigned long position, const CAudioFormat& format','CSample(bank, format), m_position(position) { Log("streamed"); }',[('ReadIntoBuffer','CSoundEventManager*, CStreamBuffer*'),('CopyData','void*'),('IsStreamed',''),('IsCompressed',''),('GetStreamPosition','')])
D2+=sample('CBufferedSample','CStreamSoundBank* bank, unsigned long position, long headerSize, long compressed, const CAudioFormat& format','CSample(bank, format), m_compressed(compressed), m_headerSize(headerSize), m_position(position) { Log("buffered"); }',[('CopyData','void*'),('IsStreamed',''),('IsCompressed',''),('GetHeaderSize',''),('GetStreamPosition','')])
D2+=[('CStreamedSample::GetAlignedPosition','unsigned long CStreamedSample::GetAlignedPosition() { return 0x1a00; }'),('CStreamedSample::GetFirstBlock','unsigned long CStreamedSample::GetFirstBlock() { return 11; }'),('CStreamedSample::GetBlockCount','unsigned long CStreamedSample::GetBlockCount() { return 22; }'),('CStreamedSample::GetReadLength','unsigned long CStreamedSample::GetReadLength() { return 33; }'),
('CSoundPlayParameters::CSoundPlayParameters','CSoundPlayParameters::CSoundPlayParameters() { }'),('CDriver::CDriver','CDriver::CDriver(CSample* sample, const CSoundPlayParameters& params) : m_pSample(sample) { Log("play"); g_a[6] = &params; }'),('CDriver::~CDriver','CDriver::~CDriver() { }'),('CDriver::CalculateNumBytesToHold16BitData','int CDriver::CalculateNumBytesToHold16BitData() { return 0; }'),
('CDriver::SyncLoad16BitData','int CDriver::SyncLoad16BitData(void*, unsigned int&, unsigned int&) { return 0; }'),('CDriver::GetNumChannels','int CDriver::GetNumChannels() { return 0; }'),('CDriver::GetSampleRate','int CDriver::GetSampleRate() { return 0; }'),('CDriver::GetApproxDurationInSecs','float CDriver::GetApproxDurationInSecs() { return 0; }')]
MK='''static CStreamSoundBank* NewBank()      // a bank as its members see it: the lists are built, the rest is zero
{
    CStreamSoundBank* bank = static_cast<CStreamSoundBank*>(std::calloc(1, sizeof(CStreamSoundBank))); g_base = (char*)bank;
    new (&bank->m_bufferedSamples) CBufferedSampleList(1); new (&bank->m_drivers) CDriverList(1); new (&bank->m_deferredTriggers) CDeferredTriggerList(1); new (&bank->m_groups) CDriverGroupList(0); g_nMode = 0;
    return bank;
}
static CDriver* AddDriver(CStreamSoundBank* bank) { CDriver* driver = static_cast<CDriver*>(std::calloc(1, sizeof(CDriver))); bank->m_drivers.Add(driver); return driver; }
'''
MS='''static CSoundSystem* NewSystem()        // the sound system: its list of banks is built, the rest is zero
{
    CSoundSystem* system = static_cast<CSoundSystem*>(std::calloc(1, sizeof(CSoundSystem))); new (&system->m_banks) CSoundSystemList(0); return system;
}
'''
def fix2(a,visit='{ }',more=()):
    s=code(a); has=lambda n: re.search(re.escape(n)+r'\(',s); so='CSoundSystemOwner.h' in s; pr=so or 'PKCProtectionInstance.h' in s; nb=a in NOBANK
    f=fw(a).replace('MorphToArray() { }','MorphToArray() { m_pImpl->MorphToArray(this); }').replace('MorphToTree() { }','MorphToTree() { m_pImpl->MorphToTree(this); }').split('template <class T, class V')[0]
    t=RECS+(LK if pr else '')+IFACE+MORPH.replace('VISIT',visit)+('' if nb else RB.replace('VISIT','{ }'))+f+TQ if 1 else ''
    if nb: t=''.join(l+'\n' for l in t.split('\n') if 'PKCTRMultiKeyedList' not in l and 'PKCTRUnkeyedList' not in l)
    elif not so: t=''.join(l+'\n' for l in t.split('\n') if 'PKCTRUnkeyedList' not in l)
    ov=dict(more); d=[(n,x) for n,x in D2 if not has(n) and (not nb or n.startswith('CItemDisp'))]
    t+=''.join(ov.get(n,x)+'\n' for n,x in d)+''.join(x+'\n' for n,x in more if n not in dict(D2))
    if 'FABLE_RETAIL_CPTRARRAY_DTOR_DECL' in s: t+='template <class T> CPtrArray<T>::~CPtrArray() { }\n'
    if not nb and not has('CBank::~CBank') and 'LHA_CBANK_DTOR_INLINE' not in s: t+='LHA::CBank::~CBank() { }\n'
    return t+('' if nb else MK)+(MS if so else '')
def B(a,what,chk,pre='',visit='{ }',more=()): O[a]=T(a,what,fix2(a,visit,more)+pre+'static int Check()\n{\n'+chk+'    return 0;\n}\n')
def bank():
    NB='    CStreamSoundBank* bank = NewBank(); '
    FILE='''struct SFile : public CAudioFile { virtual bool GetSize(unsigned long*) { return false; }  virtual bool Read(unsigned long, long, void*, void*, void*, void*) { return false; }  virtual unsigned long GetUnitSize() { return 0; }  virtual void Close() { Log("close"); g_a[1] = this; } };
CAudioFile::~CAudioFile() { }
struct SFiles : public CProcessor_00c09110 { void* give; virtual void* Open(const unsigned short* path) { Log("open"); g_a[0] = path; return give; } };
CProcessor_00c09110::~CProcessor_00c09110() { }  void* CProcessor_00c09110::Open(const unsigned short*) { return 0; }
'''
    READER='''struct SReader : public CStreamBlockReader { bool give; virtual void Close() { }  virtual unsigned long GetBlockSize() { return 0x800; }
    virtual bool Read(unsigned long a, unsigned long b, unsigned long c, void* d, CPooledResource* e, long f) { Log("read"); g_n[0] = a; g_n[1] = b; g_n[2] = c; g_a[0] = d; g_a[1] = e; g_n[3] = f; return give; } };
void CStreamBlockReader::Close() { }  bool CStreamBlockReader::Read(unsigned long, unsigned long, unsigned long, void*, CPooledResource*, long) { return false; }  unsigned long CStreamBlockReader::GetBlockSize() { return 0; }
'''
    B('00c0edf0','every member of a new bank has its first value, the four lists are built, and the bank is in the list of the system.','''    CSoundSystem* system = NewSystem(); static CStreamSoundBank* bank = static_cast<CStreamSoundBank*>(std::malloc(sizeof(CStreamSoundBank))); std::memset(bank, 0xa5, sizeof(CStreamSoundBank)); g_base = (char*)bank; g_nMode = 0; g_log[0] = 0;
    new (bank) CStreamSoundBank(system);
    if (!Said("items:c ")) return 1;
    if (bank->m_pStream != 0 || bank->m_pSystem != system || bank->m_bDeferred != 0 || bank->m_highestPriority != 1 || bank->m_70 != -1) return 2;
    if (bank->m_samples.m_data != 0 || bank->m_samples.m_capacity != 0 || bank->m_samples.m_count != 0) return 3;
    if (g_nMode != 3 || g_mode[0] != 1 || g_mode[1] != 1 || g_mode[2] != 1 || g_allocator != 0) return 4;
    if (bank->m_bufferedSamples.GetCount() || bank->m_drivers.GetCount() || bank->m_deferredTriggers.GetCount() || bank->m_groups.GetCount()) return 5;
    if (system->m_banks.GetCount() != 1 || system->m_banks.GetFirst() != bank) return 6;
''')
    DA='void __cdecl operator delete[](void* block) throw() { if (block == (void*)0x88) Log("[]"); }\n'
    GONE='groups:0 drivers:0 samples:0 triggers:0 ~list:7c ~list:68 ~list:58 ~list:40 ~items:c ~list:24 ~list:14 '
    dt='''    CSoundSystem* system = NewSystem(); CStreamSoundBank* bank = new CStreamSoundBank(system); CStreamSoundBank* other = NewBank(); g_base = (char*)bank; system->m_banks.Add(other); system->m_banks.Add(bank); g_log[0] = 0; g_nFreed = 0; g_nMode = 0;
'''
    B('00c0ece0','the bank deletes its groups, drivers, samples and lookup table in this order, leaves the list of the system and destroys its lists from the last to the first.',dt+'''    bank->m_samples.m_data = reinterpret_cast<CSample**>(0x88);
    bank->CStreamSoundBank::~CStreamSoundBank();
    if (!Said("%s")) return 1;
    if (system->m_banks.GetCount() != 1 || system->m_banks.GetFirst() != other || g_nFreed) return 2;
'''%GONE.replace('~list:40 ','~list:40 [] '),DA)
    B('00c0ffa0','through slot 6 the destructor of the bank runs, and the block is freed only when it is deleted.',dt+'''    LHA::CBank* base = bank; base->~CBank();
    if (!Said("%s") || g_nFreed || system->m_banks.GetCount() != 1) return 1;
    bank = new CStreamSoundBank(system); g_base = (char*)bank; g_log[0] = 0; base = bank; delete base;
    if (!Said("%s") || g_nFreed != 1 || g_freed != bank) return 2;
'''%(GONE,GONE),DA)
    B('00c0e970','DeleteMe hands the bank to the DeleteBank of its system and does nothing else.',NB+'''bank->m_pSystem = NewSystem(); g_log[0] = 0;
    bank->CStreamSoundBank::DeleteMe();
    if (!Said("DeleteBank ") || g_a[0] != bank->m_pSystem || g_a[1] != bank || g_nFreed) return 1;
''','void CSoundSystem::DeleteBank(CStreamSoundBank* bank) { Log("DeleteBank"); g_a[0] = this; g_a[1] = bank; }\n')
    B('00c0e980','the count is that of the list of drivers and is read under the lock.',NB+'''AddDriver(bank); AddDriver(bank); AddDriver(bank); bank->m_groups.Add(0);
    if (bank->CStreamSoundBank::GetAudioDriverCount() != 3 || !Said("( ) ") || g_nLocks) return 1;
''')
    B('00c0eb70','an index below the count gives the driver, any other gives 0 without a search; both under the lock.',NB+'''AddDriver(bank); CDriver* second = AddDriver(bank);
    if (bank->CStreamSoundBank::GetAudioDriver(1) != second || !Said("( driver ) ")) return 1;
    if (bank->CStreamSoundBank::GetAudioDriver(2) != 0 || !Said("( ) ")) return 2;
    if (bank->CStreamSoundBank::GetAudioDriver(0xffffffffu) != 0 || !Said("( ) ") || g_nLocks) return 3;
''')
    B('00c0ea10','every line of the lookup table leaves the list and is deleted; nothing else is.',NB+'''CDeferredTrigger* one = new CDeferredTrigger; CDeferredTrigger* two = new CDeferredTrigger; bank->m_deferredTriggers.Add(one); bank->m_deferredTriggers.Add(two); AddDriver(bank);
    bank->CStreamSoundBank::RemoveDeferredTriggerTable();
    if (bank->m_deferredTriggers.GetCount() || g_nFreed != 2 || g_freed != two || bank->m_drivers.GetCount() != 1) return 1;
    bank->CStreamSoundBank::RemoveDeferredTriggerTable();
    if (g_nFreed != 2) return 2;
''')
    B('00c0e6b0','the offset and the size of the line with the key come back with 0; an unknown key gives -1 and leaves both alone.',NB+'''static CDeferredTrigger lines[2] = { { 5, 0x100, 0x20 }, { 9, 0x200, 0x40 } }; bank->m_deferredTriggers.Add(&lines[0]); bank->m_deferredTriggers.Add(&lines[1]);
    unsigned int offset = 1, size = 2;
    if (bank->CStreamSoundBank::GetDeferredTriggerParams(7, offset, size) != -1 || offset != 1 || size != 2) return 1;
    if (bank->CStreamSoundBank::GetDeferredTriggerParams(9, offset, size) != 0 || offset != 0x200 || size != 0x40) return 2;
''')
    B('00c0e600','a deferred bank refuses; any other closes its file, opens the new one and keeps it, all under the lock.',NB+'''CSoundSystem* system = NewSystem(); bank->m_pSystem = system; static SFiles files; static SFile first, second; system->Loader = &files; static const unsigned short path[2] = { 'a', 0 };
    CStreamBlockReader* old = reinterpret_cast<CStreamBlockReader*>(static_cast<CAudioFile*>(&first)); bank->m_pStream = old; files.give = static_cast<CAudioFile*>(&second); g_log[0] = 0;
    bank->m_bDeferred = 1;
    if (bank->CStreamSoundBank::SetBinaryLocation(path) || bank->m_pStream != old || !Said("( ) ")) return 1;
    bank->m_bDeferred = 0;
    if (!bank->CStreamSoundBank::SetBinaryLocation(path) || (void*)bank->m_pStream != files.give || g_a[0] != path || g_a[1] != &first || !Said("( close open ) ")) return 2;
    files.give = 0;
    if (bank->CStreamSoundBank::SetBinaryLocation(path) || bank->m_pStream != 0 || g_a[1] != &second || !Said("( close open ) ")) return 3;
    if (bank->CStreamSoundBank::SetBinaryLocation(path) || !Said("( open ) ") || g_nLocks) return 4;
''',FILE)
    B('00c0e5c0','the list of drivers and then the list of deferred triggers become arrays.',NB+'bank->Unlock();\n    if (!Said("array:50 array:60 ")) return 1;\n')
    B('00c0e5e0','the list of deferred triggers and then the list of drivers become trees.',NB+'bank->Lock();\n    if (!Said("tree:60 tree:50 ")) return 1;\n')
    B('00c0e6e0','1 without a file, else the block size of the file.',NB+'''static SReader reader;
    if (bank->GetAlignment() != 1) return 1;
    bank->m_pStream = &reader; if (bank->GetAlignment() != 0x800) return 2;
''',READER)
    B('00c0e700','a new streamed sample of 0x24 bytes with the bank, the position and the format.',NB+'''static CAudioFormat format; CSample* sample = bank->CreateSample(&format, 0x1234);
    if (!sample || !Said("sample streamed ") || g_size != 0x24 || sample->m_pHost != bank || g_a[7] != &format || static_cast<CStreamedSample*>(sample)->m_position != 0x1234) return 1;
''')
    B('00c0e7e0','a new buffered sample of 0x2C bytes with the bank and the four values in their places.',NB+'''static CAudioFormat format; CSample* sample = bank->CreateBufferedSample(&format, 0x1234, 0x24, 7); CBufferedSample* own = static_cast<CBufferedSample*>(sample);
    if (!sample || !Said("sample buffered ") || g_size != 0x2c || sample->m_pHost != bank || g_a[7] != &format || own->m_position != 0x1234 || own->m_headerSize != 0x24 || own->m_compressed != 7) return 1;
''')
    B('00c0e870','a new driver of 0x1C bytes on the sample and the parameters that were given.',NB+'''static long params[8]; CSample* sample = reinterpret_cast<CSample*>(&params[4]); CDriver* driver = bank->CreateDriver(sample, *reinterpret_cast<CSoundPlayParameters*>(params));
    if (!driver || !Said("play ") || g_size != 0x1c || driver->m_pSample != sample || g_a[6] != params || bank->m_drivers.GetCount()) return 1;
''')
    B('00c0e9e0','a new line of 12 bytes with the key, the offset and the size is in the list of deferred triggers.',NB+'''bank->AddDeferredTrigger(3, 0x40, 0x99); bank->AddDeferredTrigger(4, 0x50, 0x98);
    CDeferredTrigger* line = bank->m_deferredTriggers.GetFirst();
    if (bank->m_deferredTriggers.GetCount() != 2 || g_size != 12 || line->m_key != 3 || line->m_offset != 0x40 || line->m_size != 0x99 || bank->m_drivers.GetCount()) return 1;
''')
    # the custom drivers (table 0x012B2AB0) and the destructor of a driver
    CD=[('PKCCustomDrivers::PKCCustomDrivers','PKCCustomDrivers::PKCCustomDrivers(void* source) : m_pSource(source), m_pHelper(0) { }'),('PKCCustomDrivers::~PKCCustomDrivers','PKCCustomDrivers::~PKCCustomDrivers() { }'),
     ('PKCCustomDrivers::Add16BitDriver','LHA::CDriver* PKCCustomDrivers::Add16BitDriver(void*, const LHA::C16BitDescriptor&, const LHA::CResourceOptions&) { Log("slot0"); return 0; }'),('PKCCustomDrivers::RemoveDriver','int PKCCustomDrivers::RemoveDriver(LHA::CDriver*) { Log("slot1"); return 5; }')]
    def C_(a,what,chk,more=()): own=code(a); B(a,what,chk,more=[x for x in CD if x[0]+'(' not in own]+list(more))
    SET=[('Gain','float'),('Pitch','float'),('PitchVar','float'),('MinDist','float'),('MaxDist','float'),('Priority','unsigned int'),('LoopCount','int'),('GainSendFaders','unsigned short'),('PitchSendFaders','unsigned short'),('Group','unsigned int'),('Interruptable','bool'),('Probability','float')]
    C_('00c16310','every length, loop and channel count: the format and the twelve options arrive as they were given, a loop outside the data is dropped, and all of it happens under the lock.',NB+"""int source = 0, data = 0, cases = 0; PKCCustomDrivers drivers(&source); drivers.m_pHelper = bank; LHA::CCustomDrivers* api = &drivers;
    static const unsigned int lengths[] = { 0, 1, 3, 4, 8, 18, 0xffffffff }, offsets[] = { 0, 1, 4, 0x7fffffff, 0xffffffff }, channels[] = { 1, 2, 0x10001 };
    for (int c = 0; c < 3; ++c) for (int l = 0; l < 7; ++l) for (int x = 0; x < 5; ++x) for (int y = 0; y < 5; ++y) for (int none = 0; none < 2; ++none) {
        LHA::C16BitDescriptor d; d.NumChannels = channels[c]; d.ByteSize = lengths[l]; d.ContainsRiffEncoding = c & 1; d.SampleRate = 22050 + c; d.LoopStart = offsets[x]; d.LoopLength = offsets[y];
        LHA::CResourceOptions o; o.Gain = 0.125f; o.Pitch = 0.25f; o.PitchVar = 0.375f; o.MinDist = -1.0f; o.MaxDist = 12.0f; o.Priority = 0xffffffff; o.LoopCount = -11; o.GainSendFaders = 0x102; o.PitchSendFaders = 0xff00; o.Group = lengths[l]; o.Interruptable = c != 0; o.Probability = 0.75f;
        g_sample = none ? 0 : (CSample*)&source; g_seen = 0; g_opts = &o; LHA::CDriver* driver = api->Add16BitDriver(&data, d, o);
        if (!Said("( bytes bytes memory driver ) ") || g_nLocks || driver != (LHA::CDriver*)&g_driver || g_seen != 0xfff || g_a[0] != bank || g_a[1] != &data || g_a[2] != bank || g_a[3] != g_sample || g_a[4] != g_params || g_n[0] != (c & 1)) return 1;
        unsigned long wide = 2 * (unsigned short)channels[c], first = offsets[x] * wide, last = (offsets[x] + offsets[y]) * wide; bool keep = first <= last && first < lengths[l] && last < lengths[l];
        if (g_format.m_length != lengths[l] || g_format.m_channels != (unsigned short)channels[c] || g_format.m_codec != 0 || g_format.m_sampleRate != 22050 + c) return 2;
        if (g_format.m_loopStart != (keep ? first : 0) || g_format.m_loopEnd != (keep ? last : 0)) return 3;
        ++cases;
    }
    if (cases != 1050) return 4;
""",[('CAudioFormat::SamplesToBytes','unsigned long CAudioFormat::SamplesToBytes(unsigned long n) { Log("bytes"); return n * 2 * m_channels; }\nstatic CSample* g_sample = 0; static CAudioFormat g_format; static int g_driver = 0; static unsigned g_seen = 0; static const void* g_params = 0; static const LHA::CResourceOptions* g_opts = 0;'),
     ('CStreamSoundBank::CreateMemorySample','CSample* CStreamSoundBank::CreateMemorySample(const CAudioFormat& format, void* data, unsigned int riff) { Log("memory"); g_a[0] = this; g_a[1] = data; g_n[0] = riff; std::memcpy(&g_format, &format, sizeof(format)); return g_sample; }'),
     ('CStreamSoundBank::CreateDriver','CDriver* CStreamSoundBank::CreateDriver(CSample* sample, const CSoundPlayParameters& params) { Log("driver"); g_a[2] = this; g_a[3] = sample; g_a[4] = &params; return (CDriver*)&g_driver; }')]
     +[('CSoundPlayParameters::Set'+n,'void CSoundPlayParameters::Set%s(%s value) { if (g_seen == %d && value == g_opts->%s) g_seen |= %d; g_params = this; }'%(n,ty,(1<<i)-1,n,1<<i)) for i,(n,ty) in enumerate(SET)])
    C_('00c164b0','no driver, or one whose sample is of another bank, gives -1 and nothing goes; else the driver goes before its sample; always under the lock.',NB+"""PKCCustomDrivers drivers(0); drivers.m_pHelper = bank; LHA::CCustomDrivers* api = &drivers;
    CDriver* driver = static_cast<CDriver*>(std::calloc(1, sizeof(CDriver))); static long room[8]; CSample* sample = reinterpret_cast<CSample*>(room); driver->m_pSample = sample;
    if (api->RemoveDriver(0) != -1 || !Said("( ) ") || g_nLocks) return 1;
    if (api->RemoveDriver(driver) != -1 || !Said("( ) ") || g_nLocks) return 2;
    sample->m_pHost = bank + 1; if (api->RemoveDriver(driver) != -1 || !Said("( ) ") || g_nLocks) return 3;
    sample->m_pHost = bank; if (api->RemoveDriver(driver) != 0 || !Said("( -driver -sample ) ") || g_nLocks || g_a[0] != bank || g_a[1] != driver || g_a[2] != bank || g_a[3] != sample) return 4;
""",[('CStreamSoundBank::DeleteDriver','void CStreamSoundBank::DeleteDriver(CDriver* driver) { Log("-driver"); g_a[0] = this; g_a[1] = driver; }'),('CStreamSoundBank::DeleteSample','void CStreamSoundBank::DeleteSample(CSample* sample) { Log("-sample"); g_a[2] = this; g_a[3] = sample; }')])
    C_('00c16580','the bank that it made goes through its slot 0 and is forgotten; without one nothing happens.',NB+"""int source = 0; static double room[2]; PKCCustomDrivers* drivers = new (room) PKCCustomDrivers(&source);
    drivers->~PKCCustomDrivers(); if (!Said("") || drivers->m_pSource != &source || drivers->m_pHelper) return 1;
    drivers->m_pHelper = new CStreamSoundBank(0); CStreamSoundBank* own = drivers->m_pHelper; (void)bank; g_log[0] = 0;
    drivers->~PKCCustomDrivers(); if (!Said("DeleteMe ") || g_a[0] != own || drivers->m_pHelper || drivers->m_pSource != &source || g_nFreed) return 2;
""",[('CStreamSoundBank::DeleteMe','void CStreamSoundBank::DeleteMe() { Log("DeleteMe"); g_a[0] = this; }')])
    C_('00c165a0','the sound system is kept and a new bank of 0xA4 bytes is made for it; both slots are those of the class.',"""    static int source; PKCCustomDrivers drivers(&source); LHA::CCustomDrivers* api = &drivers;
    if (!Said("items bank ") || g_size != 0xa4 || drivers.m_pSource != &source || !drivers.m_pHelper || (void*)drivers.m_pHelper->m_pSystem != &source) return 1;
    if (api->RemoveDriver(0) != 5 || !Said("slot1 ")) return 2;
""",[('CItemDispatcher::CItemDispatcher','CItemDispatcher::CItemDispatcher() : m_items(7), m_names(7) { Log("items"); g_nMode = 0; }')])
    B('00c1e260','a driver leaves the list of the bank that its sample belongs to; the other drivers stay and nothing is freed.',NB+"""CStreamSoundBank* other = NewBank(); g_base = (char*)bank; static long room[8]; CSample* sample = reinterpret_cast<CSample*>(room); sample->m_pHost = bank;
    CDriver* driver[8]; for (int i = 0; i < 8; ++i) { driver[i] = AddDriver(bank); driver[i]->m_pSample = sample; other->m_drivers.Add(driver[i]); } g_nFreed = 0;
    static const int order[8] = { 3, 0, 7, 1, 6, 2, 5, 4 };
    for (int n = 0; n < 8; ++n) {
        CDriver* gone = driver[order[n]]; gone->CDriver::~CDriver();
        if (bank->m_drivers.GetCount() != 7 - n || other->m_drivers.GetCount() != 8 || g_nFreed || gone->m_pSample != sample) return 1;
        for (int j = 0; j < 7 - n; ++j) if (bank->m_drivers.GetItemByIndex(j) == gone) return 2;
    }
""")
    SM='static CAudioFormat format; '; ST_=NB+SM+'static CStreamedSample* sample = new CStreamedSample(bank, 0x1234, format); g_log[0] = 0; '; BU_=NB+SM+'static CBufferedSample* sample = new CBufferedSample(bank, 0x1234, 0x24, 7, format); g_log[0] = 0; '
    B('00c1d880','the bank and the format go to the base class, the position is kept.',NB+SM+'''CStreamedSample* sample = new CStreamedSample(bank, 0x1234, format);
    if (!Said("sample ") || sample->m_pHost != bank || g_a[7] != &format || sample->m_position != 0x1234) return 1;
''')
    B('00c1d8b0','the destructor of the base class runs once and nothing is freed.',ST_+'sample->CStreamedSample::~CStreamedSample();\n    if (!Said("~sample ") || g_nFreed) return 1;\n')
    B('00c1dd30','through slot 0 the destructor runs, and the block is freed only when it is deleted.',ST_+'''CSample* base = sample; base->~CSample();
    if (!Said("~CStreamedSample ~sample ") || g_nFreed) return 1;
    base = new CStreamedSample(bank, 0, format); g_log[0] = 0; delete base;
    if (!Said("~CStreamedSample ~sample ") || g_nFreed != 1 || g_freed != base) return 2;
''')
    B('00c1e230','through slot 0 the destructor runs, and the block is freed only when it is deleted.',BU_+'''CSample* base = sample; base->~CSample();
    if (!Said("~CBufferedSample ~sample ") || g_nFreed) return 1;
    base = new CBufferedSample(bank, 0, 0, 0, format); g_log[0] = 0; delete base;
    if (!Said("~CBufferedSample ~sample ") || g_nFreed != 1 || g_freed != base) return 2;
''')
    for a,c,n,v in(('00c1d930','S','IsStreamed','1'),('00c1d940','S','IsCompressed','1'),('00c1d9b0','S','GetStreamPosition','0x1234'),('00c1e1e0','B','IsStreamed','0'),('00c1e1f0','B','IsCompressed','7'),('00c1e200','B','GetHeaderSize','0x24'),('00c1e220','B','GetStreamPosition','0x1234')):
        K='CStreamedSample' if c=='S' else 'CBufferedSample'; B(a,'the slot answers %s for a sample made with position 0x1234%s.'%(v,'' if c=='S' else ', header size 0x24 and compressed 7'),(ST_ if c=='S' else BU_)+'CSample* base = sample;\n    if (base->%s() != %s || sample->%s::%s() != %s || g_log[0]) return 1;\n'%(n,v,K,n,v))
    B('00c1e210','-1, and the buffer is not touched.',BU_+'static long buffer[2] = { 5, 6 };\n    if (sample->CBufferedSample::CopyData(buffer) != -1 || buffer[0] != 5 || buffer[1] != 6) return 1;\n')
    B('00c1d820','the aligned position divided by the block size, rounded down.',ST_+'static SReader reader; bank->m_pStream = &reader;\n    if (sample->GetFirstBlock() != 3) return 1;\n',READER)
    B('00c1d8c0','without a file -1; else one read of the blocks into the pool data of the buffer, with the helper of the event manager, and 0 or -1 as the reader answers.',ST_+'''static SReader reader; static CStreamBuffer* buffer = reinterpret_cast<CStreamBuffer*>(&reader + 1); static CSoundEventManager* manager = reinterpret_cast<CSoundEventManager*>(&reader + 2);
    if (sample->CStreamedSample::ReadIntoBuffer(manager, buffer) != -1 || g_log[0]) return 1;
    bank->m_pStream = &reader; bank->m_pSystem = NewSystem(); bank->m_pSystem->EventManager = static_cast<CSoundEventManager*>(std::calloc(1, sizeof(CSoundEventManager))); bank->m_pSystem->EventManager->HelperA = reinterpret_cast<CVtable_012b4030*>(0x77); reader.give = true;
    if (sample->CStreamedSample::ReadIntoBuffer(manager, buffer) != 0 || !Said("pool read ") || g_a[2] != buffer || g_a[3] != manager) return 2;
    if (g_n[0] != 11 || g_n[1] != 22 || g_n[2] != 33 || g_a[0] != (void*)0x55 || g_a[1] != buffer || g_n[3] != 0x77) return 3;
    reader.give = false; if (sample->CStreamedSample::ReadIntoBuffer(manager, buffer) != -1) return 4;
''',READER+'void* CStreamBuffer::GetPoolData(CSoundEventManager* manager) { Log("pool"); g_a[2] = this; g_a[3] = manager; return (void*)0x55; }\n')
    B('00c1d950','without a file -1; else one waiting read of the blocks into the buffer, and 0 or -1 as it answers.',ST_+'''static SReader reader; static long buffer[2];
    if (sample->CStreamedSample::CopyData(buffer) != -1 || g_log[0]) return 1;
    bank->m_pStream = &reader; g_bGive = true;
    if (sample->CStreamedSample::CopyData(buffer) != 0 || !Said("wait ") || g_a[0] != &reader || g_n[0] != 11 || g_n[1] != 22 || g_n[2] != 33 || g_a[1] != buffer) return 2;
    g_bGive = false; if (sample->CStreamedSample::CopyData(buffer) != -1) return 3;
''',READER+'static bool g_bGive; bool CAIStateGroup_00c1df70::InitializeAndDispatch(void* a, void* b, void* c, void* d) { Log("wait"); g_a[0] = m_pStream; g_n[0] = (long)a; g_n[1] = (long)b; g_n[2] = (long)c; g_a[1] = d; return g_bGive; }\n')
    B('00c1e110','the four values are in their places and the sample is in the bank\'s list of buffered samples.',NB+SM+'''CBufferedSample* sample = new CBufferedSample(bank, 0x1234, 0x24, 7, format);
    if (!Said("sample ") || sample->m_pHost != bank || g_a[7] != &format || sample->m_position != 0x1234 || sample->m_headerSize != 0x24 || sample->m_compressed != 7) return 1;
    if (bank->m_bufferedSamples.GetCount() != 1 || bank->m_bufferedSamples.GetFirst() != sample || bank->m_drivers.GetCount()) return 2;
''')
    B('00c1e180','the sample leaves the bank\'s list of buffered samples, then the base class goes.',BU_+'''CBufferedSample* other = new CBufferedSample(bank, 0, 0, 0, format); g_log[0] = 0; bank->m_bufferedSamples.Add(sample); bank->m_bufferedSamples.Add(other);
    sample->CBufferedSample::~CBufferedSample();
    if (!Said("~sample ") || bank->m_bufferedSamples.GetCount() != 1 || bank->m_bufferedSamples.GetFirst() != other || g_nFreed) return 1;
''')
    B('00c1ec40','through slot 0 the destructor of the class runs, and the block is freed only when it is deleted.',NB+'''static CAudioFormat format; bank->m_samples.m_data = static_cast<CSample**>(std::calloc(8, 4)); bank->m_samples.m_capacity = 8;
    CSample* sample = new SBare(bank, format); g_log[0] = 0;
    if (reinterpret_cast<SSlots*>(sample)->Destroy(0) != sample || !Said("~sample ") || g_nFreed) return 1;
    sample = new SBare(bank, format); g_log[0] = 0; if (reinterpret_cast<SSlots*>(sample)->Destroy(1) != sample) return 3;
    if (!Said("~sample ") || g_nFreed != 1 || g_freed != sample) return 2;
''','template <class T> void CPtrArray<T>::Grow(unsigned long) { }\n'+'struct SSlots { virtual void* Destroy(unsigned int flags) = 0; };\nstruct __declspec(novtable) SBare : public CSample { SBare(CStreamSoundBank* bank, const CAudioFormat& format) : CSample(bank, format) { }  virtual long CopyData(void*) { return 0; }  virtual long IsStreamed() { return 0; }  virtual long IsCompressed() { return 0; } };      // keeps the table its base stored\n')
    DI='    static CItemDispatcher items; g_base = (char*)&items; g_log[0] = 0; '
    B('00c10100','the list by key and then the list by name become trees.',DI+'items.Lock();\n    if (!Said("tree:0 tree:10 ")) return 1;\n')
    B('00c100f0','retail\'s own order: the list by key becomes an array and a tree again, the list by name is left alone.',DI+'items.Unlock();\n    if (!Said("array:0 tree:0 ")) return 1;\n')
    VS='static_cast<CDriverVisitor*>(visitor)->Visit(static_cast<CDriver*>(THEBOX->items[i]));'
    B('00c0ea70','the driver with the index, 0 when there are fewer.',NB+'''CDriver* one = AddDriver(bank); CDriver* two = AddDriver(bank); CDriver* three = AddDriver(bank);
    if (bank->GetDriver(0) != one || bank->GetDriver(1) != two || bank->GetDriver(2) != three || bank->GetDriver(3) != 0) return 1;
''','void CFindDriverByIndex::Visit(CDriver* driver) { if (m_count++ == m_index) m_pFound = driver; }\n',VS)
    FV='    static long items[4]; CDriver* one = reinterpret_cast<CDriver*>(&items[0]); CDriver* two = reinterpret_cast<CDriver*>(&items[1]); '
    B('00c0efe0','the visitor counts every driver and keeps the one whose turn is the index.',FV+'''CFindDriverByIndex visitor(1); CDriverVisitor* base = &visitor;
    base->Visit(one); if (visitor.m_count != 1 || visitor.m_pFound != 0) return 1;
    base->Visit(two); if (visitor.m_count != 2 || visitor.m_pFound != two) return 2;
    base->Visit(one); if (visitor.m_count != 3 || visitor.m_pFound != two || visitor.m_index != 1) return 3;
''')
    VV='void CFindDriverByIndex::Visit(CDriver*) { }\n'
    B('00c0f000','the destructor leaves the table of the base class behind and touches nothing else.','''    static long raw[4]; new (raw) CFindDriverByIndex(6); long own = raw[0]; raw[1] = 4; raw[3] = 5;
    DestroyVisitor(reinterpret_cast<CFindDriverByIndex*>(raw));
    if (raw[0] == own || raw[0] == 0 || raw[1] != 4 || raw[2] != 6 || raw[3] != 5 || g_nFreed) return 1;
''',VV)
    B('00c0f4b0','through slot 1 the destructor runs, and the block is freed only when it is deleted.','''    CDriverVisitor* base = static_cast<CDriverVisitor*>(MakeOne()); long own = *(long*)base;
    if (reinterpret_cast<SSlots*>(base)->Destroy(0) != base || *(long*)base == own || g_nFreed) return 1;
    base = static_cast<CDriverVisitor*>(MakeOne()); if (reinterpret_cast<SSlots*>(base)->Destroy(1) != base || g_nFreed != 1 || g_freed != base) return 2;
''',VV+'struct SSlots { virtual void Visit(void* item) = 0;  virtual void* Destroy(unsigned int flags) = 0; };\n')
    B('00c0f010','through slot 1 the destructor of the class runs, and the block is freed only when it is deleted.','''    CDriverVisitor* base = new SBare; if (reinterpret_cast<SSlots*>(base)->Destroy(0) != base || g_nFreed) return 1;
    base = new SBare; if (reinterpret_cast<SSlots*>(base)->Destroy(1) != base || g_nFreed != 1 || g_freed != base || !MakeOne()) return 2;
''','namespace { void CAnyDriverVisitor::Visit(CDriver*) { } }\nstruct SSlots { virtual void Visit(void* item) = 0;  virtual void* Destroy(unsigned int flags) = 0; };\nstruct __declspec(novtable) SBare : public CDriverVisitor { SBare() { }  virtual void Visit(CDriver*) { } };      // keeps the table its base stored\n')
    SY='void CSoundEventManager::ReleaseBank(CStreamSoundBank* bank) { Log("events"); g_a[2] = this; g_a[3] = bank; }\nvoid CItemDispatcher::ReleaseBank(CStreamSoundBank* bank) { Log("triggers"); g_a[4] = this; g_a[5] = bank; }\n'
    B('00c08940','the atmosphere system if there is one, the event manager and the item dispatcher release the bank; then its file is closed and the bank is deleted, all under the lock.','''    CSoundSystem* system = NewSystem(); CStreamSoundBank* bank = new CStreamSoundBank(system); g_base = (char*)bank; static SFile file; static long manager, atmos; g_log[0] = 0;
    system->EventManager = reinterpret_cast<CSoundEventManager*>(&manager); system->Atmos = reinterpret_cast<LHA::CAtmosSystem*>(&atmos); bank->m_pStream = reinterpret_cast<CStreamBlockReader*>(static_cast<CAudioFile*>(&file));
    static_cast<CSoundSystem*>(system)->DeleteBank(bank);
    if (!Said("( atmos events triggers close ~bank:0 ~list:7c ~list:68 ~list:58 ~list:40 ~items:c ~list:24 ~list:14 ) ")) return 1;
    if (g_a[0] != &atmos || g_a[6] != bank || g_a[2] != &manager || g_a[3] != bank || g_a[4] != &system->m_items || g_a[5] != bank || g_a[1] != &file || bank->m_pStream != 0 || g_nFreed != 1 || g_freed != bank || g_nLocks) return 2;
    bank = new CStreamSoundBank(system); g_base = (char*)bank; system->Atmos = 0; g_log[0] = 0;
    system->DeleteBank(bank);
    if (!Said("( events triggers ~bank:0 ~list:7c ~list:68 ~list:58 ~list:40 ~items:c ~list:24 ~list:14 ) ") || g_nFreed != 2) return 3;
''',SY+FILE.split('struct SFiles')[0]+'void PKCDeferredBank::DeleteBankChannels(LHA::CBank* bank) { Log("atmos"); g_a[0] = this; g_a[6] = bank; }\n')
    B('00c08a00','every bank of the list is deleted, the first one first, under the lock.','''    CSoundSystem* system = NewSystem(); CStreamSoundBank* one = NewBank(); CStreamSoundBank* two = NewBank(); system->m_banks.Add(one); system->m_banks.Add(two); g_log[0] = 0;
    system->DeleteAllBanks();
    if (!Said("( delete delete ) ") || g_nOrder != 2 || g_order[0] != one || g_order[1] != two || system->m_banks.GetCount() || g_nLocks) return 1;
    system->DeleteAllBanks(); if (!Said("( ) ")) return 2;
''','static void* g_order[4]; static int g_nOrder = 0; void CSoundSystem::DeleteBank(CStreamSoundBank* bank) { Log("delete"); g_order[g_nOrder++ & 3] = bank; m_banks.Remove(bank); }\n')
    STR='''static char g_nil[1]; char* _afxPchNil = g_nil; static char g_said[256]; static int g_nBreaks = 0, g_nHooks = 0; static void __fastcall Hook(const char* text) { std::strcpy(g_said, text); ++g_nHooks; }
PFNASSERTHOOK g_pfnAssertHook = Hook; CDebugBreak::CDebugBreak() { ++g_nBreaks; }
static void Append(CString* to, const char* text) { char* fresh = static_cast<char*>(std::malloc(std::strlen(to->m_pchData) + std::strlen(text) + 1)); std::strcpy(fresh, to->m_pchData); std::strcat(fresh, text); to->m_pchData = fresh; }
CString::~CString() { }  CString& __fastcall CString::operator<<(const char* text) { Append(this, text); return *this; }  CString& __fastcall CString::operator<<(long value) { char s[16]; std::sprintf(s, "%ld", value); Append(this, s); return *this; }
'''
    for a,n,w,l,keep in(('00c09920','GetChecked','Should',32,True),('00c099f0','Release','Shouls',42,False)):
        B(a,'the owned pointer comes back%s; an empty owner reports file, line and text once, stops and gives 0.'%('' if keep else ' and the owner is empty then'),NB+'''typedef PKCAutoDelete<CStreamSoundBank> TOwner; void* raw = bank; TOwner* owner = reinterpret_cast<TOwner*>(&raw);
    if (owner->%s() != bank || raw != %s || g_nHooks || g_nBreaks) return 1;
    raw = 0; if (owner->%s() != 0 || raw != 0 || g_nHooks != 1 || g_nBreaks != 1) return 2;
    if (std::strcmp(g_said, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoDelete.h(%d) : %s have checked first...\\n") || g_nFreed) return 3;
    g_pfnAssertHook = 0; if (owner->%s() != 0 || g_nHooks != 1 || g_nBreaks != 2) return 4;
'''%(n,'bank' if keep else '0',n,l,w,n),STR)
    B('00c08d40','the options choose the dispatchers and the flags of the request, the chunk is the buffer size rounded up to the block size, dispatchers and bank are locked round the load, a fault or a file that will not open deletes the bank, and a .lug or .lut bank keeps its file open.','''    CSoundSystem* system = NewSystem(); static SFiles files; static long stream; files.give = &stream; system->Loader = &files; system->Capacity = 0x1000; static const unsigned short lug[] = { 'a', '.', 'L', 'u', 'G', 0 }, lut[] = { 'b', '.', 'l', 'u', 't', 0 }, met[] = { 'c', '.', 'm', 'e', 't', 0 };
    LHA::CLoadBankOptions options; std::memset(&options, 0, sizeof(options)); g_log[0] = 0; g_bLoads = true;
    LHA::CBank* bank = system->CSoundSystem::LoadBank(met, options);
    if (!bank || bank != g_bank || !Said("( bank alignment bank.Lock load bank.Unlock ) ") || g_request.CriteriaTriggers || g_request.NumberTriggers || g_request.Chunk != 0x1200 || g_a[0] != met || g_a[1] != &files || g_bank->m_pStream || g_bank->m_pSystem != system || g_nFreed || g_nLocks) return 1;
    if (g_request.SampleNameTriggers || g_request.NamedTriggers || g_request.Option76 || g_request.Option74 || g_request.Option75 || g_request.EnableBothExtra) return 2;
    options.TextEventTriggerScope = LHA::CLoadBankOptions::E_SCOPE_GLOBAL; options.NumericEventTriggerScope = LHA::CLoadBankOptions::E_SCOPE_LOCAL; system->Capacity = 0x1200;
    bank = system->CSoundSystem::LoadBank(lug, options);
    if (!bank || !Said("( bank alignment Lock Lock bank.Lock load bank.Unlock Unlock Unlock open ) ") || g_request.CriteriaTriggers != &system->m_items || g_request.NumberTriggers != &g_bank->m_items || g_request.Chunk != 0x1200 || (void*)g_bank->m_pStream != &stream || g_a[2] != &g_bank->m_items || g_a[3] != &g_bank->m_items) return 3;
    options.TextEventTriggerScope = LHA::CLoadBankOptions::E_SCOPE_LOCAL; options.NumericEventTriggerScope = LHA::CLoadBankOptions::E_SCOPE_GLOBAL;
    bank = system->CSoundSystem::LoadBank(lut, options);
    if (!bank || g_request.CriteriaTriggers != &g_bank->m_items || g_request.NumberTriggers != &system->m_items || (void*)g_bank->m_pStream != &stream || g_nFreed) return 4;
    bool* flags[6] = { &options.GenerateEventTriggersFromWavNames, &options.StoreFullText, &options.AllowSubEventDecoding, &options.ProcessGainSendFaderFlags, &options.ProcessPitchSendFaderFlags, &options.ProcessEnvironmentFlags };
    for (int i = 0; i < 6; ++i) {
        *flags[i] = true; if (!system->CSoundSystem::LoadBank(met, options)) return 5; *flags[i] = false;
        const bool got[6] = { g_request.SampleNameTriggers, g_request.NamedTriggers, g_request.Option76, g_request.Option74, g_request.Option75, g_request.EnableBothExtra };
        for (int j = 0; j < 6; ++j) if (got[j] != (i == j)) return 6;
    }
    files.give = 0; g_log[0] = 0; std::memset(&options, 0, sizeof(options));
    if (system->CSoundSystem::LoadBank(lut, options) || g_nFreed != 1 || g_freed != g_bank || !std::strstr(g_log, "open ~bank")) return 7;
    g_log[0] = 0; g_bLoads = false; if (system->CSoundSystem::LoadBank(lug, options) || g_nFreed != 2 || g_freed != g_bank || std::strstr(g_log, "open") || g_nHooks || g_nBreaks || g_nLocks) return 8;
''',STR+FILE.split('CAudioFile::~CAudioFile() { }\n')[1]+'''CString::CString(const CString& other) { m_pchData = other.m_pchData; }  const CString& CString::operator=(const char* text) { m_pchData = g_nil; Append(this, text); return *this; }
CString CString::Right(int count) const { CString tail; size_t size = std::strlen(m_pchData); tail.m_pchData = m_pchData + (size > (size_t)count ? size - count : 0); return tail; }  int CString::CompareNoCase(const char* text) const { return _stricmp(m_pchData, text); }
void __fastcall WideToMultiByte(const unsigned short* source, char* dest, int destSize) { int i = 0; for (; source[i] && i < destSize - 1; ++i) dest[i] = (char)source[i]; dest[i] = 0; }
static SBankRequest g_request; static CStreamSoundBank* g_bank; static bool g_bLoads;
bool __fastcall OpenBankFile(PKCFileManager* files, const unsigned short* path, CStreamSoundBank* bank, const SBankRequest* request) { Log("load"); g_a[1] = files; g_a[0] = path; g_bank = bank; g_request = *request; return g_bLoads; }
void CItemDispatcher::Lock() { Log("Lock"); g_a[2] = this; }  void CItemDispatcher::Unlock() { Log("Unlock"); g_a[3] = this; }
''',more=[('CItemDispatcher::CItemDispatcher','CItemDispatcher::CItemDispatcher() : m_items(7), m_names(7) { }'),('CItemDispatcher::~CItemDispatcher','CItemDispatcher::~CItemDispatcher() { }')])
    F0='struct SFile : public CAudioFile { int closed; virtual bool GetSize(unsigned long*) { return false; }  virtual bool Read(unsigned long, long, void*, void*, void*, void*) { return false; }  virtual unsigned long GetUnitSize() { return 0; }  virtual void Close() { ++closed; } };\nCAudioFile::~CAudioFile() { }\n'
    O['00c31d90']=T('00c31d90','the file is closed once, the holder keeps the pointer; an empty holder does nothing.',F0+'''static int Check()
{
    static SFile file; void* raw = static_cast<CAudioFile*>(&file); PKCAutoFile* holder = reinterpret_cast<PKCAutoFile*>(&raw);
    holder->~PKCAutoFile(); if (file.closed != 1 || raw != static_cast<CAudioFile*>(&file)) return 1;
    raw = 0; holder->~PKCAutoFile(); if (file.closed != 1 || raw != 0) return 2;
    return 0;
}
''')
    O['00c31db0']=T('00c31db0','the open file comes back; an empty holder reports file, line and text once, stops and gives 0.',F0+STR+'''static int Check()
{
    static SFile file; void* raw = static_cast<CAudioFile*>(&file); PKCAutoFile* holder = reinterpret_cast<PKCAutoFile*>(&raw);
    if (holder->GetChecked() != &file || g_nHooks || g_nBreaks || file.closed) return 1;
    raw = 0; if (holder->GetChecked() != 0 || g_nHooks != 1 || g_nBreaks != 1 || std::strcmp(g_said, ".\\\\PKCAutoFile.cpp(26) : Should have checked first...\\n")) return 2;
    g_pfnAssertHook = 0; if (holder->GetChecked() != 0 || g_nHooks != 1 || g_nBreaks != 2) return 3;
    return 0;
}
''')
