"""cure.py: the cure of 29 December on top of edit3.py (run by it, before it writes): whole texts in cure/ROW.cpp, and small replacements. Every replacement is asserted."""
CURE=sorted(os.path.basename(f)[:-4] for f in glob.glob(N+'cure/*.cpp'))
for r in CURE: W[r]=open(N+f'cure/{r}.cpp').read()
cut('00c08a80',('call CTarget::Update','call CSoundPlayer::StopAll'))
cut('00c15aa0',('call CTarget::Update','call CInstanceManager::StopAll'))
cut('00c15b00',('call CTarget::StartIdleInstances','call CInstanceManager::StartIdleInstances'))
cut('00c14dd0',('call Step','call UpdateAtmospheres'),('call CFirst::Update','call CNavigatorSwitch::SendStateAndReset'),('call CSecond::Update','call CInstanceRegistry::Update'))
cut('00c10dd0',('call Helper','call ::SetRolloffCurve'))
cut('00c12270',('call CArray::Get','call PKCFrallocStatic<CSoundEvent>::Get'),('call CEntity::OnCreated','call CSoundEvent::Restart'),('mov ebp,[creator]','mov ebp,[buffer]'))
cut('00c12880',('call CArray::Get','call PKCFrallocStatic<CSoundEvent>::Get'),('call Apply','call CSoundEvent::Update'),('call Rebuild','call UpdateReverb'),('call COwner::Finish','call CAudioResources::Update'))
cut('00c09380',('call CHelper::~CHelper','call PKCCustomDrivers::~PKCCustomDrivers'),('call ProcessAll','call DeleteAllBanks'),('call ReleaseDevice','call DeleteAtmosSystem'),('call CPart3c::~CPart3c','call CItemDispatcher::~CItemDispatcher'),('call CNode::~CNode','call PKCTRRedblackTree::~PKCTRRedblackTree'))
x=W['00c12140']
for a,b in (('CProfileLock','PKCProtectionInstance'),('CActionList::GetAt','PKCFrallocStatic<CSoundEvent>::Get'),('CAction::IsActive','CSoundEvent::IsActive'),('CAction::Stop','CSoundEvent::Stop'),('CEntry::Detach','CStreamBuffer::Release'),('CEntry::~CEntry','CStreamBuffer::~CStreamBuffer'),('CItemList::Remove','CSoundEventSet::ReleaseBankBuffers'),('CItemList::FindNext','CSoundEventSet::FindWithBank')):
    assert a in x,a; x=x.replace(a,b)
W['00c12140']=x
for r in ('00c312c0','00c35510','00c355e0'):
    x=W.get(r) or open(path(r)).read(); assert 'call CTrace::CTrace' in x,r; W[r]=x.replace('call CTrace::CTrace','call CDebugBreak::CDebugBreak')
cut('00c355e0',('call CEventPart::CEventPart','call PKCSemaphore::PKCSemaphore')); cut('00c35510',('call CSemaphore::Release','call PKCSemaphore::Release')); cut('00c312c0',('call CEntry::CEntry','call SWaveEntry::SWaveEntry'))
cut('00c35d50',('call Shutdown','call CCodaSource::ReleaseQueue'))
cut('00c1ac40',('+0x80 cleared and the owner at +0x84','+0x80 cleared and the unit size at +0x84'))
cut('00c351b0',('`BaseRate * pitch` loads speed first','`BaseRate * pitch` loads pitch first'))
cut('00c15d50',('    if (!(unsigned char)Instances','    // Fable.exe tests al here (0x00C15D98) although 0x00C2D420 answers in eax (0x00C2D47D: mov eax,1). With bool, char or unsigned char as the answer, 0x00C2D420 gets\n    // mov al,1; without the cast, or with (bool), this place gets test eax,eax. The answer is 1 or 0, so the cast loses nothing.\n    if (!(unsigned char)Instances'))
cut('00c267e0',('struct SAudioFormatDesc;                                    // the record of CAudioFormat, as 0x00C356F0 is declared\n\n',''),('    long GetFormat(SAudioFormatDesc* format, void* data) const;  // 0x00C356F0','    long GetFormat(CAudioFormat* format, unsigned long length) const;  // 0x00C356F0'),('header.GetFormat(reinterpret_cast<SAudioFormatDesc*>(&format), reinterpret_cast<void*>(request->m_size))','header.GetFormat(&format, request->m_size)'))
