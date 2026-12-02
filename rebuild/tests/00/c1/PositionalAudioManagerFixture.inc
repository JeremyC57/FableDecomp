// These unexercised virtuals satisfy the shared libpk manager layout in the native fixtures.
void CSoundEventManager::AddToWorld(void*){abort();}
void CSoundEventManager::SetMember888(long){abort();}
#ifndef FABLE_TEST_WORLD_MODE
void CSoundEventManager::EnableHRTFHemisphereMirroring(bool){abort();}
#endif
void CSoundEventManager::SetMember7cc(long){abort();}
void* CSoundEventManager::GetWorldSelection(){abort();}
void* CSoundEventManager::FindInWorld(void*){abort();}
void CSoundEventManager::SetMember884(unsigned char){abort();}
void CSoundEventManager::SetWorldGain(float){abort();}
float CSoundEventManager::GetWorldGain(){abort();}
#ifndef FABLE_TEST_WORLD_ENABLED
int CSoundEventManager::SetOutputConfig(LHA::CEngine::EOutputConfigs){abort();}
#endif
int CSoundEventManager::IsWorldRunning(){abort();}
long CSoundEventManager::SetWorldState(void*){abort();}
void CSoundEventManager::SetListenerFrame(const CSoundPosition*,const CSoundPosition*,const CSoundPosition*){abort();}
void CSoundEventManager::SetListenerPosition(const CSoundPosition*){abort();}
long CSoundEventManager::PlayStreamed(CStreamSoundBank*,long,unsigned long,const Input*){abort();}
int CStreamBankLookup::IsEqual(const void*,const void*)const{abort();}
int CStreamBankLookup::IsLess(const void*,const void*)const{abort();}
int CStreamBankLookup::IsKeyEqual(const void*,const void*)const{abort();}
int CStreamBankLookup::IsKeyLess(const void*,const void*)const{abort();}
void CStreamBankLookup::TransferAllFrom(CStreamBankLookup*){abort();}
void* CStreamBankLookup::FindByKey(const void*){abort();}
int CSoundEventList::IsEqual(const void*,const void*)const{abort();}
int CSoundEventList::IsLess(const void*,const void*)const{abort();}
int CSoundEventList::IsKeyEqual(const void*,const void*)const{abort();}
int CSoundEventList::IsKeyLess(const void*,const void*)const{abort();}
void CSoundEventList::TransferAllFrom(CSoundEventList*){abort();}
CSoundEvent* CSoundEventList::FindByKey(const CSampleRef*){abort();}
int CSoundEventSet::IsEqual(const void*,const void*)const{abort();}
int CSoundEventSet::IsLess(const void*,const void*)const{abort();}
int CSoundEventSet::IsKeyEqual(const void*,const void*)const{abort();}
int CSoundEventSet::IsKeyLess(const void*,const void*)const{abort();}
void CHandleBasedMemoryPool_012b4098::MoveResource(void* resource, long handle, void* from, void* to, unsigned long size){abort();}
int CHandleBasedMemoryPool_012b4098::CanMoveResource(void* resource, long handle){abort();}
void CHandleBasedMemoryPool_012b4098::ValidateResource(void* resource){abort();}
long* CSoundEvent::GetIndexSlot(){abort();}
void CSoundEvent::ResetLevel(CSoundEventManager* manager){abort();}
void CSoundEvent::SetUserGain(CSoundEventManager* manager,float gain){abort();}
void CSoundEvent::SetPlaybackParameter(CSoundEventManager* manager,float value){abort();}
void CSoundEvent::ResetPlaybackState(CSoundEventManager* manager){abort();}
void CSoundEvent::Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position){abort();}
void CSoundEvent::SetPositionParameters(CSoundEventManager* manager,float first,float second){abort();}
void CSoundEvent::ApplyPan(CSoundEventManager* manager,float pan){abort();}
bool CSoundEvent::GetPositionFlag(CSoundEventManager* manager){abort();}
template<class T>void PKCTRList<T>::MorphToArray(){abort();}
template<class T>void PKCTRList<T>::MorphToTree(){abort();}
template<class T>T*PKCTRList<T>::Find(const T*){abort();return 0;}
template<class T>void PKCTRList<T>::Remove(T*){abort();}
template<class T>void PKCTRList<T>::Add(T*){abort();}
template<class T>void PKCTRList<T>::ForEach(void*){abort();}
template<class T>T*PKCTRList<T>::GetFirst(){abort();return 0;}
template<class T>T*PKCTRList<T>::GetLast(){abort();return 0;}
template<class T>T*PKCTRList<T>::GetItemByIndex(long){abort();return 0;}
template<class T>void PKCTRList<T>::Reserve(long){abort();}
template<class T>long PKCTRList<T>::GetCount(){abort();return 0;}
CSoundEventList::CSoundEventList():PKCTRList<CSoundEvent>(0){}
CSoundEventSet::CSoundEventSet():PKCTRList<CPooledResource>(0){}
