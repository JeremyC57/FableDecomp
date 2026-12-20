// Leaf: ?Close@CMarkedBufferOwner@@UAEXXZ
// CMarkedBufferOwner::Close() -- close its resource, release optional registration and owned memory.
// Retail00c44170 182bytes. Manifest Destructor_Extended is a propagated label: no vptr reset/deallocation.
// Owner IsOpen virtualslot2 audited in retail12b5a88; shared by12b5ab0/12b7b88.
// Address-named native views: no PDB header/RTTI mapping for this library.
// CX1_CODASRCQ_1: 0x00C43810 is CCodaSource::ReleaseQueue (GameCODA SDK name, engine/CCodaSource.h opt-in
//   FABLE_RETAIL_CCODASOURCE_QUEUE_API); this call was the stand-in ?Shutdown@CMarkedBufferOwner@@QAEXXZ, which no row defined.
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#include "engine/CCodaSource.h"
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalBuffer.h"     // CCodaRefCounter::DecRefCount / IncRefCount (CX1_CODAREF_1)
struct CMarkedBufferOwner;struct CResourceLink;
struct CResourceLink {
 virtual ~CResourceLink();
 // Concrete native tables012b5c10/5c60/5cd0: dtor slot0; attach C596E0; stop C59710.
 virtual long AttachOwner(CMarkedBufferOwner*);
 virtual void Stop();
 virtual long DetachOwner(CMarkedBufferOwner*); // slot3, owner argument and status return audited at both call sites
};
struct CResourceManager {void Release(CResourceLink*);}; //00c4d070
extern CResourceManager* gResourceManager; //0143bb5c
struct CErrorState {void Report(long);};extern CErrorState gErrorState;//0143bb58;Report00c3d090
struct CMarkedBuffer {void* Block;void* Cursor;long Count;long Used;void* Marks;long MarkCount;
 bool Allocate(long); //00c44360, allocates12 bytes per item
 void Release(); //00c44550
};
typedef void (__stdcall* PFNMARK)(CMarkedBufferOwner*,void*,void*);
#define FABLE_RETAIL_CEAXLISTENER_REMOVESOURCE
#include "engine/CEAXListener.h" // +0xe4: the GameCODA CEAXListener (D3); RemoveSource 0x00C5FF60
struct CRegistrationContext {unsigned char ContextPrefix[0xe4];CEAXListener* Registrations;};
extern CRegistrationContext* gRegistrationContext; //0143bb70
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)
struct CMarkedBufferOwner {
 virtual ~CMarkedBufferOwner(); //slot0 retail00c3cfc0
 virtual bool IsAllocated(); //slot1 retail00c3cfa0
 virtual bool IsOpen(); //slot2 retail00c3cfb0: Handle!=-1
 virtual bool Initialise(void*); //slot3 retail00c42dd0: parameter pointer, bool result
 virtual void Close(); //slot4 retail00c44170
 void* Previous;void* Next;long Handle;unsigned long Flags;
 unsigned char OwnerState[0x3c];CResourceLink* Resource;CMarkedBuffer Buffer;
 unsigned char BufferState[0xc];CSalBuffer* Lease; //+0x78; release 0x00C3C5F0 = CCodaRefCounter::DecRefCount (CX1_CODAREF_1; was ?Release@CReferenceLease)
 unsigned char OpenState[0x58];PFNMARK MarkCallback;void* MarkContext;
 void* StateCallback;void* StateContext;unsigned char RegistrationState[0x10];void* OwnedMemory;CEAXBuffer* RegistrationID;
 void Cleanup(); //00c436c0
 bool AllocateMarks(long,PFNMARK,void*);
};

void CMarkedBufferOwner::Close(){
 if(IsOpen()){
  StateCallback=0;
  if(Buffer.Count)reinterpret_cast<CCodaSource*>(this)->ReleaseQueue();
  Cleanup();
  if(Lease){Lease->DecRefCount();Lease=0;
   if(Resource&&Resource->DetachOwner(this)){gResourceManager->Release(Resource);Resource=0;}
  }
  if(Resource){gResourceManager->Release(Resource);Resource=0;}
  Handle=-1;
 }
 if(Handle&0x2000){
  if(gRegistrationContext)gRegistrationContext->Registrations->RemoveSource(RegistrationID);
  if(OwnedMemory){CodaFree(OwnedMemory);OwnedMemory=0;}
 }
}