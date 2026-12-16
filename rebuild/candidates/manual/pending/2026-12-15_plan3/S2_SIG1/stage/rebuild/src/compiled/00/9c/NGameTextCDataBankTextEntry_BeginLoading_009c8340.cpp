// Leaf: ?BeginLoading@CDataBankTextEntry@NGameText@@ABEXKAAVCDataBank@2@@Z
// NGameText::CDataBankTextEntry::BeginLoading -- create asynchronous group resource.
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ?BeginLoading@CDataBankTextEntry@NGameText@@QAEXKPAVCDataBank@2@@Z -> ?BeginLoading@CDataBankTextEntry@NGameText@@ABEXKAAVCDataBank@2@@Z (Ego_r + FableWin)
// Retail009C8340,296 bytes. Native resource bank164; resource lists168/1A4; PMF is not used by CCPPointerInfo.
#include "fable_compiler.h"
#define CDataBank CDataBankLegacy
#define CIVCountedPointer CIVCountedPointerLegacy
#include "fable_game_text_bank.h"
#undef CIVCountedPointer
#undef CDataBank
#define CResource CResourcePdb
#define CResourceList CResourceListPdb
#include "engine/CResource.h"
#include "engine/CResourceList.h"
#undef CResourceList
#undef CResource
#include "engine/CIVCountedPointeeBase.h"
class CResourceList;
class CResource { public:
 virtual ~CResource();virtual void Delete()const;
 virtual bool UnloadResource();virtual unsigned long GetUnloadableMemory()const;
 virtual bool IsResourceLoaded()const;virtual void OnResourceLoaded();
 virtual bool CanAbortResourceLoad(long)const;virtual void OnResourceLoadAborted();
 virtual unsigned long GetDebugMemoryInUse()const;virtual void ResetDebugMemoryInUse();
 unsigned long IVRefCount;class CResourceList* ResourceList;CResource* PrevResource;CResource* NextResource;unsigned long ResourceSize,LastUsedFrame;
private:
 void ListRemove(); //009FBFB0
public:
private:
 void ListInsert(CResource*a0, CResource*a1); //009FBF90
public:
 void Touch();
};
class CResourceList { public:
 void* VTable;CResource Head;unsigned long ResourceCount;long AllocatedMemory,MaximumMemory;unsigned long CurrentFrame,DebugStatsFrame,UnloadDelay,UnloadedThisFrame;
 bool MakeFreeSpace(unsigned long); //009FC4F0
};
FABLE_FORCEINLINE void CResource::Touch(){if(ResourceList&&LastUsedFrame!=ResourceList->CurrentFrame){ListRemove();ListInsert(ResourceList->Head.PrevResource, &ResourceList->Head);LastUsedFrame=ResourceList->CurrentFrame;}}
template<class T>struct CArrayNative {T* First;T* Last;T* End;T& operator[](unsigned long n)const{return First[n];}};

#include "fable_string.h"
#include <new>
struct NativePointerInfo {
 unsigned long Count;void (__fastcall *Destroy)(void*);void* Object; // actual CCPPointerInfo; native callback9A42B0
};
#if defined(_MSC_VER)
FABLE_STATIC_ASSERT(sizeof(NativePointerInfo)==12);
#endif
template<class T>struct CountedPointer {
 T* Data;NativePointerInfo* Info;
 CountedPointer():Data(0),Info(0){}
 CountedPointer(const CountedPointer& p):Data(p.Data),Info(p.Info){if(Info)++Info->Count;}
 FABLE_FORCEINLINE ~CountedPointer(){if(Info){--Info->Count;if(Info->Count==0){Info->Destroy(Info->Object);operator delete(Info);}}Data=0;Info=0;}
 T* operator->()const{return Data;}
};
template<class T>struct OwnedIVPointer {
 T* Object;OwnedIVPointer():Object(0){}
 FABLE_FORCEINLINE ~OwnedIVPointer(){Reset();}
 FABLE_FORCEINLINE void Reset(){T* old=Object;if(old){if(!--old->IVRefCount)old->Delete();Object=0;}}
 FABLE_FORCEINLINE void Adopt(T* value){Reset();Object=value;}
 T* operator->()const{return Object;}
};
class CBankFileAsyncData { public:};
class CBankFileAsyncEntry { public:CountedPointer<CBankFileAsyncData> BeginReadDataAutoAlloc(unsigned long,unsigned long,long);}; //009D6100
extern long gDataBankReadPriority; //01396314 used as EThreadedFilePriority
class CResourceBank { public:void* VTable;class CResourceList ResourceList,LoadingQueue;void AddResource(CResource&);}; //009FC380
class CBankFile { public:
    unsigned long GetEntryDataSize(unsigned long a0) const;   // 0x009CC240 (Ego_r.pdb ?GetEntryDataSize@CBankFile@@QBEKK@Z)
};
namespace NGameText {
class CDataBank;class CDataBankTextEntry;class CTextTag;
class CTextEntry:public CResource { public:
 virtual bool UnloadResource();
 CCharString SpeechBank,Narrator,SoundName;CWideString Text;CArrayNative<CTextTag> Tags;CountedPointer<CBankFileAsyncData> PFileData;const CDataBankTextEntry* Owner;
 CTextEntry(CountedPointer<CBankFileAsyncData>&,const CDataBankTextEntry*); //009C8250 native44 donor48, real array12 vs16
};
class CDataBankTextEntry { public:mutable OwnedIVPointer<CTextEntry> PGroup;private:void BeginLoading(unsigned long,CDataBank&) const;};
class CDataBank { public:
 unsigned char BankAsyncState[0x164];class CResourceBank ResourceBank;
 CountedPointer<CBankFileAsyncEntry> GetAsyncEntry(unsigned long); //009D58D0
};
void CDataBankTextEntry::BeginLoading(unsigned long index,CDataBank& bank) const {
 if(!PGroup.Object){
  CountedPointer<CBankFileAsyncEntry> entry=bank.GetAsyncEntry(index);
  CountedPointer<CBankFileAsyncData> data=entry->BeginReadDataAutoAlloc(0,((CBankFile*)&bank)->GetEntryDataSize(index),gDataBankReadPriority);
  PGroup.Adopt(new CTextEntry(data,this));
  bank.ResourceBank.AddResource(*PGroup.Object);
  bank.ResourceBank.ResourceList.MakeFreeSpace(0);
 }
 PGroup->Touch();
}
}