// CSalBuffer::vector deleting destructor(flags) -- destroy the object or array and optionally release its allocation.
// Leaf: ??_ECSalBuffer@@UAEPAXI@Z
// Naming (R1, 2026-12-24): the self was ??_ECUnprovenBackendAudioSource_00C331A0@@UAEPAXI@Z.
// Flags: /EHsc
// Identity: descriptive owner, proven compiler-helper role; Own vector deleting target flags2 array arm calls compiler EH-vector destructor00bfeed8 with exact stride64, own plain destructor00c331a0, array cookie count and adjusted allocation pointer; flags1 invokes original custom deallocator00c3c370. Exact target is compiler generated from ordinary virtual destructor plus array new; no hand-written flags/iteration wrapper. Complete original object5868 -> CPooledNode8778 chain proven node full dtor4cf40 final5868store. Additional counted-node5860/RefCount0c -> audio source4f74/seven-word descriptor10..28/Flags2c -> backend source4f84/token30..3f. Counted dtor3c5c0 tailcallsnode; resource33120 cleanup3c450 then counted dtor; backend331a0 cleanup3c720 then resource33120. Descriptor is not WAVEFORMATEX; Format full32-bit incl80000000 and Channels+4, Bytes+c, Data+18 are own observed. Token handle/flags proven OpenAL helper4d9b0.
// Deallocation: scalar and array class operators inline to the same observed custom allocator routine00c3c370; CodaFree is descriptive. This avoids giving one retail callee four incompatible class-operator identities. Original class ownership of allocator APIs remains unproven.
// Layout: complete observed bases and typed data preserve retail size. Every unrecovered library type/member name explicit; ordinary C++ new[] makes the actual helper materialize. No applicable shared engine header.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#define FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW
#include "engine/CSalBuffer.h"

// CODA_AllocateBufferMemory makes the only array of buffers, so VC7.1 writes the vector deleting destructor.
namespace {   // Fidelity: scaffolding, not retail
CSalBuffer* NewBufferArray(unsigned int nBuffers)
{
    return new CSalBuffer[nBuffers];
}
}
