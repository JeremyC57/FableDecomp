# (address, leaf, flags, one line, identity, opt-ins, includes, body)
LOCK='extern PKCCriticalSection g_lock_0143bb14;                              // 0x0143BB14\n'
IB="slot %d of table 0x012B25A8, which implements LHA::CBank (class records of Ego_r.pdb and FableWin.pdb): the name is the interface's."
IM='member of the sound bank (table 0x012B25A8); libpk has no PDB or RTTI, the name is descriptive. '
IS='slot %d of table 0x%s, %s; the name is that of the slot in CSample (table 0x012B3404), descriptive: libpk has no PDB or RTTI.'
BK='CStreamSoundBank'; SB='libpk/CStreamSoundBank.h'; VI='libpk/CSoundSystemVisitors.h'; PR='libpk/PKCProtectionInstance.h'; SO='libpk/CSoundSystemOwner.h'; Z='?%s@CStreamSoundBank@@'
ST='the sample that stays in the bank file and is read block by block'; BU='the sample that an event has asked for and the bank keeps in memory'
HAND=[
('00c0edf0','??0CStreamSoundBank@@QAE@PAUCSoundSystem@@@Z','/EHsc','CStreamSoundBank::CStreamSoundBank(CSoundSystem* system): an empty bank that adds itself to the banks of the sound system.',
 'constructor that stores table 0x012B25A8 over that of LHA::CBank; called by CSoundSystem::LoadBank 0x00C08D40 and by PKCCustomDrivers 0x00C165A0, each with 0xA4 new bytes.',['CPTRARRAY_CTOR','CPTRARRAY_DTOR_DECL'],[SO],
 '''CStreamSoundBank::CStreamSoundBank(CSoundSystem* system)
    : m_pStream(0), m_pSystem(system), m_items(), m_samples(), m_bufferedSamples(1), m_bDeferred(0), m_highestPriority(1), m_drivers(1), m_deferredTriggers(1), m_70(-1), m_groups(0)
{
    m_pSystem->m_banks.Add(this);
}
'''),
('00c0ece0','??1CStreamSoundBank@@UAE@XZ','/EHsc','CStreamSoundBank::~CStreamSoundBank(): deletes what the bank owns and leaves the banks of the sound system.',
 'destructor of the class of table 0x012B25A8; its deleting destructor 0x00C0FFA0 calls it.',['void __cdecl operator delete[](void* block) throw();                    // MSVCR71 import thunk 0x00BFEB1C: it does not throw','CPTRARRAY_DTOR','LHA_CBANK_DTOR_INLINE'],[SO],
 '''CStreamSoundBank::~CStreamSoundBank()
{
    DeleteAllGroups();
    DeleteAllDrivers();
    DeleteAllSamples();
    RemoveDeferredTriggerTable();
    m_pSystem->m_banks.Remove(this);
}
'''),
('00c0ffa0','??_GCStreamSoundBank@@UAEPAXI@Z','','CStreamSoundBank::`scalar deleting destructor\'(unsigned int flags).','slot 6 of table 0x012B25A8, the virtual destructor of LHA::CBank.','THIN','00c0ece0',None),
('00c0e970','?DeleteMe@CStreamSoundBank@@UAEXXZ','','CStreamSoundBank::DeleteMe(): the sound system takes the bank out of use and deletes it.',IB%0,[],[SO],
 '''void CStreamSoundBank::DeleteMe()
{
    m_pSystem->DeleteBank(this);
}
'''),
('00c0e980','?GetAudioDriverCount@CStreamSoundBank@@UAEIXZ',None,'CStreamSoundBank::GetAudioDriverCount(): the number of drivers in the bank.',IB%1,[],[PR],LOCK+'''
unsigned int CStreamSoundBank::GetAudioDriverCount()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return m_drivers.GetCount();
}
'''),
('00c0eb70','?GetAudioDriver@CStreamSoundBank@@UAEPAVCDriver@LHA@@I@Z',None,'CStreamSoundBank::GetAudioDriver(unsigned int index): the driver with this index, 0 when there are fewer.',IB%2,[],[PR],LOCK+'''
LHA::CDriver* CStreamSoundBank::GetAudioDriver(unsigned int index)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (index >= (unsigned int)m_drivers.GetCount())
        return 0;
    return GetDriver(index);
}
'''),
('00c0ea10','?RemoveDeferredTriggerTable@CStreamSoundBank@@UAEXXZ',None,'CStreamSoundBank::RemoveDeferredTriggerTable(): deletes the lines of the lookup table.',IB%3,[],[],'''void CStreamSoundBank::RemoveDeferredTriggerTable()
{
    CDeferredTrigger* trigger = m_deferredTriggers.GetFirst();
    while (trigger) {
        m_deferredTriggers.Remove(trigger);
        delete trigger;
        trigger = m_deferredTriggers.GetFirst();
    }
}
'''),
('00c0e6b0','?GetDeferredTriggerParams@CStreamSoundBank@@UAEHIAAI0@Z',None,'CStreamSoundBank::GetDeferredTriggerParams(key, offset, size): where the sample of a trigger is in the bank file; -1 when the lookup table has no such key.',IB%4,[],[],
'''int CStreamSoundBank::GetDeferredTriggerParams(unsigned int key, unsigned int& offset, unsigned int& size)
{
    CDeferredTrigger* trigger = m_deferredTriggers.FindByKey(reinterpret_cast<const unsigned long&>(key));
    if (!trigger)
        return -1;
    offset = trigger->m_offset;
    size = trigger->m_size;
    return 0;
}
'''),
('00c0e600','?SetBinaryLocation@CStreamSoundBank@@UAE_NPBG@Z',None,'CStreamSoundBank::SetBinaryLocation(const unsigned short* path): opens another file for the bank; a deferred bank keeps its own.',IB%5,[],[PR,'libpk/CAudioFile.h',SO],
 LOCK+'''bool CStreamSoundBank::SetBinaryLocation(const unsigned short* path)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (m_bDeferred)
        return false;
    if (m_pStream) {
        reinterpret_cast<CAudioFile*>(m_pStream)->Close();
        m_pStream = 0;
    }
    m_pStream = static_cast<CStreamBlockReader*>(m_pSystem->Loader->Open(path));
    if (!m_pStream)
        return false;
    return true;
}
'''),
('00c0e5c0','?Unlock@CStreamSoundBank@@QAEXXZ',None,'CStreamSoundBank::Unlock(): the bank is loaded, its two long lists become arrays again.',IM+'Called by CSoundSystem::LoadBank 0x00C08D40 after the load.',[],[],'''void CStreamSoundBank::Unlock()
{
    m_drivers.MorphToArray();
    m_deferredTriggers.MorphToArray();
}
'''),
('00c0e5e0','?Lock@CStreamSoundBank@@QAEXXZ',None,'CStreamSoundBank::Lock(): a load follows, the two long lists become trees, which take new items faster.',IM+'Called by CSoundSystem::LoadBank 0x00C08D40 before the load.',[],[],'''void CStreamSoundBank::Lock()
{
    m_deferredTriggers.MorphToTree();
    m_drivers.MorphToTree();
}
'''),
('00c0e6e0','?GetAlignment@CStreamSoundBank@@QBEKXZ',None,'CStreamSoundBank::GetAlignment(): the block size of the bank file, 1 without a file.',IM+'Called by CSoundSystem::LoadBank 0x00C08D40.',[],[],'''unsigned long CStreamSoundBank::GetAlignment() const
{
    if (!m_pStream)
        return 1;
    return m_pStream->GetBlockSize();
}
'''),
('00c0e700','?CreateSample@CStreamSoundBank@@QAEPAUCSample@@PBUCAudioFormat@@K@Z',None,'CStreamSoundBank::CreateSample(format, dataOffset): a new streamed sample, 0x24 bytes.',IM+'Called by CBankProcessor::AddSample 0x00C2E190.',[],[],'''CSample* CStreamSoundBank::CreateSample(const CAudioFormat* format, unsigned long dataOffset)
{
    return new CStreamedSample(this, dataOffset, *format);
}
'''),
('00c0e7e0','?CreateBufferedSample@CStreamSoundBank@@QAEPAUCSample@@PBUCAudioFormat@@KJJ@Z',None,'CStreamSoundBank::CreateBufferedSample(format, position, headerSize, compressed): a new sample in memory, 0x2C bytes.',
 IM+'Called by CStreamLoadHandler::Process 0x00C267E0 with 0x24 bytes of header.',[],[],'''CSample* CStreamSoundBank::CreateBufferedSample(const CAudioFormat* format, unsigned long position, long headerSize, long compressed)
{
    return new CBufferedSample(this, position, headerSize, compressed, *format);
}
'''),
('00c0e870','?CreateDriver@CStreamSoundBank@@QAEPAUCDriver@@PAUCSample@@ABUCSoundPlayParameters@@@Z',None,'CStreamSoundBank::CreateDriver(sample, parameters): a new driver that plays a sample of the bank, 0x1C bytes.',
 IM+'Called by CBankProcessor::AddDriver 0x00C2E2B0, PKCCustomDrivers::Add16BitDriver 0x00C16310 and CStreamLoadHandler::Process 0x00C267E0.',[],[],'''CDriver* CStreamSoundBank::CreateDriver(CSample* sample, const CSoundPlayParameters& params)
{
    return new CDriver(sample, params);
}
'''),
('00c0e9e0','?AddDeferredTrigger@CStreamSoundBank@@QAEXKKK@Z',None,'CStreamSoundBank::AddDeferredTrigger(key, offset, size): one more line of the lookup table.',IM+"Called by ReadDeferredBank 0x00C16F00 for each line of a .lut bank; the word is that of the interface's slots 3 and 4.",[],[],
'''void CStreamSoundBank::AddDeferredTrigger(unsigned long key, unsigned long offset, unsigned long size)
{
    CDeferredTrigger* trigger = new CDeferredTrigger;
    trigger->m_offset = offset;
    trigger->m_size = size;
    trigger->m_key = key;
    m_deferredTriggers.Add(trigger);
}
'''),
('00c1d880','??0CStreamedSample@@QAE@PAVCStreamSoundBank@@KABUCAudioFormat@@@Z',None,'CStreamedSample::CStreamedSample(bank, position, format).','constructor that stores table 0x012B32A0; called by CStreamSoundBank::CreateSample 0x00C0E700.',[],[],
'''CStreamedSample::CStreamedSample(CStreamSoundBank* bank, unsigned long position, const CAudioFormat& format) : CSample(bank, format), m_position(position)
{
}
'''),
('00c1d8b0','??1CStreamedSample@@UAE@XZ',None,'CStreamedSample::~CStreamedSample().','destructor of the class of table 0x012B32A0; the deleting destructor 0x00C1DD30 calls it.',[],[],'''CStreamedSample::~CStreamedSample()
{
}
'''),
('00c1dd30','??_GCStreamedSample@@UAEPAXI@Z','','CStreamedSample::`scalar deleting destructor\'(unsigned int flags).','slot 0 of table 0x012B32A0.','THIN','00c1d880',None),
('00c1d930','?IsStreamed@CStreamedSample@@UAEJXZ',None,'CStreamedSample::IsStreamed(): 1.',IS%(3,'012B32A0',ST),[],[],'long CStreamedSample::IsStreamed()\n{\n    return 1;\n}\n'),
('00c1d940','?IsCompressed@CStreamedSample@@UAEJXZ',None,'CStreamedSample::IsCompressed(): 1.',IS%(4,'012B32A0',ST),[],[],'long CStreamedSample::IsCompressed()\n{\n    return 1;\n}\n'),
('00c1d9b0','?GetStreamPosition@CStreamedSample@@UAEJXZ',None,'CStreamedSample::GetStreamPosition(): where the sample starts in the bank file.',IS%(6,'012B32A0',ST),[],[],'long CStreamedSample::GetStreamPosition()\n{\n    return m_position;\n}\n'),
('00c1d820','?GetFirstBlock@CStreamedSample@@QAEKXZ',None,'CStreamedSample::GetFirstBlock(): the number of the block in which the sample starts.','called by the slots 1 and 2 of table 0x012B32A0 (0x00C1D8C0, 0x00C1D950) as the first argument of the read; descriptive.',[],[],
'''unsigned long CStreamedSample::GetFirstBlock()
{
    unsigned long position = GetAlignedPosition();
    return position / m_pHost->m_pStream->GetBlockSize();
}
'''),
('00c1d8c0','?ReadIntoBuffer@CStreamedSample@@UAEJPAUCSoundEventManager@@PAUCStreamBuffer@@@Z',None,'CStreamedSample::ReadIntoBuffer(manager, buffer): asks for the blocks of the sample; the reader answers when they are in the buffer.',IS%(1,'012B32A0',ST),[],[SO,'libpk/CStreamBuffer.h'],
'''long CStreamedSample::ReadIntoBuffer(CSoundEventManager* manager, CStreamBuffer* buffer)
{
    if (!m_pHost->m_pStream)
        return -1;
    bool asked = m_pHost->m_pStream->Read(GetFirstBlock(), GetBlockCount(), GetReadLength(), buffer->GetPoolData(manager), reinterpret_cast<CPooledResource*>(buffer), (long)m_pHost->m_pSystem->EventManager->HelperA);
    return asked ? 0 : -1;
}
'''),
('00c1d950','?CopyData@CStreamedSample@@UAEJPAX@Z',None,'CStreamedSample::CopyData(void* buffer): reads the blocks of the sample and waits for them.',IS%(2,'012B32A0',ST),[],[],
 '''struct CAIStateGroup_00c1df70 {                                         // the waiting read; its own row still has this name
    CStreamBlockReader* m_pStream;
    bool InitializeAndDispatch(void* a, void* b, void* c, void* d);     // 0x00C1DF70
};

long CStreamedSample::CopyData(void* buffer)
{
    CStreamBlockReader* stream = m_pHost->m_pStream;
    if (!stream)
        return -1;
    CAIStateGroup_00c1df70 read;
    read.m_pStream = stream;
    return read.InitializeAndDispatch((void*)GetFirstBlock(), (void*)GetBlockCount(), (void*)GetReadLength(), buffer) ? 0 : -1;
}
'''),
('00c1e110','??0CBufferedSample@@QAE@PAVCStreamSoundBank@@KJJABUCAudioFormat@@@Z','/EHsc','CBufferedSample::CBufferedSample(bank, position, headerSize, compressed, format): adds itself to the buffered samples of the bank.',
 'constructor that stores table 0x012B33C0; called by CStreamSoundBank::CreateBufferedSample 0x00C0E7E0.',[],[],
'''CBufferedSample::CBufferedSample(CStreamSoundBank* bank, unsigned long position, long headerSize, long compressed, const CAudioFormat& format)
    : CSample(bank, format), m_compressed(compressed), m_headerSize(headerSize), m_position(position)
{
    bank->m_bufferedSamples.Add(this);
}
'''),
('00c1e180','??1CBufferedSample@@UAE@XZ','/EHsc','CBufferedSample::~CBufferedSample(): leaves the buffered samples of the bank.','destructor of the class of table 0x012B33C0; the deleting destructor 0x00C1E230 calls it.',[],[],
'''CBufferedSample::~CBufferedSample()
{
    m_pHost->m_bufferedSamples.Remove(this);
}
'''),
('00c1e230','??_GCBufferedSample@@UAEPAXI@Z','','CBufferedSample::`scalar deleting destructor\'(unsigned int flags).','slot 0 of table 0x012B33C0.','THIN','00c1e110',None),
('00c1e210','?CopyData@CBufferedSample@@UAEJPAX@Z',None,'CBufferedSample::CopyData(void* buffer): -1, there is nothing to read.',IS%(2,'012B33C0',BU),[],[],'long CBufferedSample::CopyData(void* buffer)\n{\n    return -1;\n}\n'),
('00c1e1e0','?IsStreamed@CBufferedSample@@UAEJXZ',None,'CBufferedSample::IsStreamed(): 0.',IS%(3,'012B33C0',BU),[],[],'long CBufferedSample::IsStreamed()\n{\n    return 0;\n}\n'),
('00c1e1f0','?IsCompressed@CBufferedSample@@UAEJXZ',None,'CBufferedSample::IsCompressed().',IS%(4,'012B33C0',BU),[],[],'long CBufferedSample::IsCompressed()\n{\n    return m_compressed;\n}\n'),
('00c1e200','?GetHeaderSize@CBufferedSample@@UAEJXZ',None,'CBufferedSample::GetHeaderSize().',IS%(5,'012B33C0',BU),[],[],'long CBufferedSample::GetHeaderSize()\n{\n    return m_headerSize;\n}\n'),
('00c1e220','?GetStreamPosition@CBufferedSample@@UAEJXZ',None,'CBufferedSample::GetStreamPosition(): where the sample starts in the bank file.',IS%(6,'012B33C0',BU),[],[],'long CBufferedSample::GetStreamPosition()\n{\n    return m_position;\n}\n'),
('00c1ec40','??_GCSample@@UAEPAXI@Z','','CSample::`scalar deleting destructor\'(unsigned int flags).','slot 0 of table 0x012B3404.','THIN','00c1eaa0',None),
('00c10100','?Lock@CItemDispatcher@@QAEXXZ',None,'CItemDispatcher::Lock(): a load follows, the two lists become trees, which take new items faster.','member of the item dispatcher (constructor 0x00C0A6D0); called by CSoundSystem::LoadBank 0x00C08D40 before a bank is loaded, as CStreamSoundBank::Lock 0x00C0E5E0. Descriptive.',[],['libpk/CItemList.h'],
'''void CItemDispatcher::Lock()
{
    m_items.MorphToTree();
    m_names.MorphToTree();
}
'''),
('00c100f0','?Unlock@CItemDispatcher@@QAEXXZ',None,'CItemDispatcher::Unlock(): the load is done. Meant to turn the two lists back into arrays; retail turns the first one into an array and back into a tree.','member of the item dispatcher (constructor 0x00C0A6D0); called by CSoundSystem::LoadBank 0x00C08D40 after a bank is loaded, as CStreamSoundBank::Unlock 0x00C0E5C0. Descriptive.',[],['libpk/CItemList.h'],
'''void CItemDispatcher::Unlock()
{
    m_items.MorphToArray();
    m_items.MorphToTree();                                              // retail's own slip: the second call goes to the same list, not to m_names
}
'''),
('00c0ea70','?GetDriver@CStreamSoundBank@@QAEPAUCDriver@@K@Z','/EHsc','CStreamSoundBank::GetDriver(unsigned long index): the driver with this index, found by walking the list.',IM+'Called by GetAudioDriver 0x00C0EB70.',[],[VI],
'''CDriver* CStreamSoundBank::GetDriver(unsigned long index)
{
    CFindDriverByIndex visitor(index);
    m_drivers.ForEach(&visitor);
    return visitor.m_pFound;
}
'''),
('00c0efe0','?Visit@CFindDriverByIndex@@UAEXPAUCDriver@@@Z','','CFindDriverByIndex::Visit(CDriver* driver): counts the drivers and keeps the one with the wanted index.','slot 0 of table 0x012B2240; CStreamSoundBank::GetDriver 0x00C0EA70 builds the visitor. Descriptive: libpk has no PDB or RTTI.',[],[VI],
'''void CFindDriverByIndex::Visit(CDriver* driver)
{
    if (m_count == m_index)
        m_pFound = driver;
    ++m_count;
}
'''),
('00c0f000','??1CFindDriverByIndex@@UAE@XZ','','CFindDriverByIndex::~CFindDriverByIndex().','destructor of the class of table 0x012B2240, which leaves that of CDriverVisitor (0x012B2238); 0x00C0F4B0 calls it. Descriptive.',[],[VI],
'''void DestroyVisitor(CFindDriverByIndex* visitor)                        // makes the compiler write the pick-any copy
{
    visitor->CFindDriverByIndex::~CFindDriverByIndex();
}
'''),
('00c0f4b0','??_GCFindDriverByIndex@@UAEPAXI@Z','/EHsc','CFindDriverByIndex::`scalar deleting destructor\'(unsigned int flags).','slot 1 of table 0x012B2240. Descriptive.',[],[VI],
'''namespace {
void* MakeOne()                                                         // makes the compiler write the table and its functions
{
    return new CFindDriverByIndex(0);
}
}
'''),
('00c0f010','??_GCDriverVisitor@@UAEPAXI@Z','','CDriverVisitor::`scalar deleting destructor\'(unsigned int flags).','slot 1 of table 0x012B2238, the abstract visitor of a list of drivers. Descriptive.',[],[VI],
'''namespace {
struct CAnyDriverVisitor : CDriverVisitor { CAnyDriverVisitor() { } virtual void Visit(CDriver*); };
void* MakeOne()                                                         // makes the compiler write the table and its functions
{
    return new CAnyDriverVisitor;
}
}
'''),
('00c08940','?DeleteBank@CSoundSystem@@QAEXPAVCStreamSoundBank@@@Z',None,'CSoundSystem::DeleteBank(CStreamSoundBank* bank): stops everything that uses the bank, closes its file and deletes it.',
 'member of the sound system (table 0x012B1E24): it reads the event manager at +0x38, the item dispatcher at +0x3C and the atmosphere system at +0x64. Called by CStreamSoundBank::DeleteMe 0x00C0E970 and DeleteAllBanks 0x00C08A00. Descriptive.',['CSOUNDEVENTMANAGER_RELEASE_BANK'],[PR,'libpk/CSoundAtmos.h','libpk/CAudioFile.h',SO],LOCK+'''
void CSoundSystem::DeleteBank(CStreamSoundBank* bank)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (Atmos)
        static_cast<PKCDeferredBank*>(Atmos)->DeleteBankChannels(bank);
    EventManager->ReleaseBank(bank);
    m_items.ReleaseBank(bank);
    if (bank->m_pStream) {
        reinterpret_cast<CAudioFile*>(bank->m_pStream)->Close();
        bank->m_pStream = 0;
    }
    delete bank;
}
'''),
('00c08a00','?DeleteAllBanks@CSoundSystem@@QAEXXZ',None,'CSoundSystem::DeleteAllBanks().','member of the sound system (table 0x012B1E24) that empties its list of banks at +4; called by its destructor 0x00C09380. Descriptive; it was ProcessAll.',[],[PR,SO],LOCK+'''
void CSoundSystem::DeleteAllBanks()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    for (CStreamSoundBank* bank = m_banks.GetFirst(); bank; bank = m_banks.GetFirst())
        DeleteBank(bank);
}
'''),
('00c09920','?GetChecked@?$PKCAutoDelete@VCStreamSoundBank@@@@QAEPAVCStreamSoundBank@@XZ',None,'PKCAutoDelete<CStreamSoundBank>::GetChecked(): the owned pointer; reports an empty owner first.',"the assertion's text names libpk's PKCAutoDelete.h, line 32; the only caller, CSoundSystem::LoadBank 0x00C08D40, gives it a new bank. Descriptive.",
 ['CSTRING_BUILDERS','CSTRING_DEFAULT_CTOR','CSTRING_ALLOCCOPY'],['libpk/PKCAutoDelete.h'],'template CStreamSoundBank* PKCAutoDelete<CStreamSoundBank>::GetChecked();\n'),
('00c099f0','?Release@?$PKCAutoDelete@VCStreamSoundBank@@@@QAEPAVCStreamSoundBank@@XZ',None,'PKCAutoDelete<CStreamSoundBank>::Release(): gives the owned pointer away; reports an empty owner first.',"the assertion's text names libpk's PKCAutoDelete.h, line 42; the only caller is CSoundSystem::LoadBank 0x00C08D40. Descriptive.",
 ['CSTRING_BUILDERS','CSTRING_DEFAULT_CTOR','CSTRING_ALLOCCOPY'],['libpk/PKCAutoDelete.h'],'template CStreamSoundBank* PKCAutoDelete<CStreamSoundBank>::Release();\n'),
('00c08d40','?LoadBank@CSoundSystem@@UAEPAVCBank@LHA@@PBGABVCLoadBankOptions@3@@Z',None,'CSoundSystem::LoadBank(const unsigned short* fileName, const LHA::CLoadBankOptions& options): a new bank with the samples, drivers and event triggers of a file; 0 when the file has a fault.',
 "slot 10 of table 0x012B1E24, which implements LHA::CSystem (class records of Ego_r.pdb and FableWin.pdb): name and parameters are the interface's. The assertion names .\\\\CSystem.cpp, line 54.",
 ['CSTRING_BUILDERS','CSTRING_DEFAULT_CTOR','CSTRING_ALLOCCOPY','CSTRING_LEFT','CSTRING_ASSIGN_SETAT'],[SO,'libpk/PKCAutoDelete.h'],LOCK+'''void __fastcall WideToMultiByte(const unsigned short* source, char* dest, int destSize);   // 0x00C16760
class PKCFileManager;
bool __fastcall OpenBankFile(PKCFileManager* files, const unsigned short* path, CStreamSoundBank* bank, const SBankRequest* request);        // 0x00C17640

LHA::CBank* CSoundSystem::LoadBank(const unsigned short* fileName, const LHA::CLoadBankOptions& options)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CStreamSoundBank* bank = new CStreamSoundBank(this);
    PKCAutoDelete<CStreamSoundBank> owner(bank);
    if (bank == 0) {
        {
            CString line;
            line << ".\\\\CSystem.cpp" << "(" << 54L << ") : " << "EMEM" << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    SBankRequest request;
    if (options.NumericEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_GLOBAL)
        request.NumberTriggers = &m_items;
    else if (options.NumericEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_LOCAL)
        request.NumberTriggers = &bank->m_items;
    if (options.TextEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_GLOBAL)
        request.CriteriaTriggers = &m_items;
    else if (options.TextEventTriggerScope == LHA::CLoadBankOptions::E_SCOPE_LOCAL)
        request.CriteriaTriggers = &bank->m_items;
    request.SampleNameTriggers = options.GenerateEventTriggersFromWavNames;
    request.NamedTriggers = options.StoreFullText;
    request.Option76 = options.AllowSubEventDecoding;
    request.Option74 = options.ProcessGainSendFaderFlags;
    request.Option75 = options.ProcessPitchSendFaderFlags;
    request.EnableBothExtra = options.ProcessEnvironmentFlags;
    unsigned long alignment = bank->GetAlignment();
    request.Chunk = (Capacity + alignment - 1) / alignment * alignment;
    if (request.CriteriaTriggers)
        request.CriteriaTriggers->Lock();
    if (request.NumberTriggers)
        request.NumberTriggers->Lock();
    bank->Lock();
    bool loaded = OpenBankFile(reinterpret_cast<PKCFileManager*>(Loader), fileName, owner.GetChecked(), &request);
    bank->Unlock();
    if (request.CriteriaTriggers)
        request.CriteriaTriggers->Unlock();
    if (request.NumberTriggers)
        request.NumberTriggers->Unlock();
    if (!loaded)
        return 0;
    CString name;
    char buffer[0x100];
    WideToMultiByte(fileName, buffer, 0x100);
    name = buffer;
    if (name.Right(4).CompareNoCase(".lug") == 0 || name.Right(4).CompareNoCase(".lut") == 0) {
        CStreamBlockReader* stream = static_cast<CStreamBlockReader*>(Loader->Open(fileName));
        if (stream == 0)
            return 0;
        bank->m_pStream = stream;
    }
    return owner.Release();
}
'''),
('00c31d90','??1PKCAutoFile@@QAE@XZ','','PKCAutoFile::~PKCAutoFile(): closes the file, if there is one.',"destructor of libpk's holder of an open file (constructor 0x00C31D80, GetChecked 0x00C31DB0, whose assertion names .\\\\PKCAutoFile.cpp); LoadBankByFormat 0x00C174A0 and 0x00C172F0 call it. The class name is the file's.",['BANK_LOAD_WRAPPER_PASS23'],['libpk/PKCAutoFile.h'],
"""PKCAutoFile::~PKCAutoFile()
{
    if (m_pFile)
        m_pFile->Close();
}
"""),
('00c31db0','?GetChecked@PKCAutoFile@@QAEPAVCAudioFile@@XZ','/EHsc','PKCAutoFile::GetChecked(): the open file; reports an empty holder first.',"the assertion's text names .\\\\PKCAutoFile.cpp, line 26; LoadBankByFormat 0x00C174A0 and 0x00C172F0 call it. Descriptive.",['BANK_LOAD_WRAPPER_PASS23','CSTRING_BUILDERS','CSTRING_DEFAULT_CTOR','CSTRING_ALLOCCOPY'],['engine/CString.h','libpk/PKCAutoFile.h'],
"""CAudioFile* PKCAutoFile::GetChecked()
{
    if (m_pFile == 0) {
        {
            CString line;
            line << ".\\\\PKCAutoFile.cpp" << "(" << 26L << ") : " << "Should have checked first..." << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pFile;
}
"""),
]
NOBANK={'00c10100','00c100f0','00c31d90','00c31db0'}
Q='PAVCStreamSoundBank@@'; LI='file-local function of the bank load chain; libpk has no PDB or RTTI, the name is descriptive. '
CHAIN=[
('00c16ce0','?RunBankProcessor@@YGXPAVCStreamSoundBank@@PAUCBankData@@PAVCLoadLog@@PBUSBankRequest@@@Z','RunBankProcessor(bank, data, log, settings): gives the bank the samples, drivers and events of the data that has been read.',LI+'Called by ProcessBankEntry 0x00C16D90 and ReadMetadataBank 0x00C17400.'),
('00c16d90','?ProcessBankEntry@@YGXPBUSBankRequest@@PAXPAVCLoadLog@@PAVCStreamSoundBank@@@Z','ProcessBankEntry(settings, file, log, bank): a .lug bank, read in the chunks of the request.',LI+'Called by LoadBankByFormat 0x00C174A0.'),
('00c16f00','?ReadDeferredBank@@YGXPAVCLoadLog@@PAXPAVCStreamSoundBank@@PBUSBankRequest@@@Z','ReadDeferredBank(log, file, bank, request): a .lut bank, of which only the lookup table is read.',LI+'Called by LoadBankByFormat 0x00C174A0.'),
('00c17400','?ReadMetadataBank@@YGXPAVCLoadLog@@PAXPAVCStreamSoundBank@@PBUSBankRequest@@@Z','ReadMetadataBank(log, file, bank, settings): a .met bank, serialised bank data without samples.',LI+'Called by LoadBankByFormat 0x00C174A0.'),
('00c174a0','?LoadBankByFormat@@YGXPAVPKCFileManager@@PAVCLoadLog@@PAVCStreamSoundBank@@PBGPBUSBankRequest@@@Z','LoadBankByFormat(owner, log, bank, path, settings): opens the file and reads it by its extension: .lug, .lut or .met.',LI+'Only caller OpenBankFile 0x00C17640.'),
('00c17640','?OpenBankFile@@YI_NPAVPKCFileManager@@PBGPAVCStreamSoundBank@@PBUSBankRequest@@@Z','OpenBankFile(owner, path, bank, settings): loads a bank file and shows the log; false when there was an error.','libpk has no PDB or RTTI, the name is descriptive. Called by CSoundSystem::LoadBank 0x00C08D40.'),
]
