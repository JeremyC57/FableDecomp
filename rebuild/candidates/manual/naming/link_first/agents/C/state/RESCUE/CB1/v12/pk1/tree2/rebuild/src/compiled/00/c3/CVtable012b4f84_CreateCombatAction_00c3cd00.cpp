// CVtable_012b4f84::CreateCombatAction(void*) -- takes a pooled object (or news a 0x40-byte one), initialises it, reports a non-zero result, and on success files it in the pool's active list
// Leaf: ?CodaCreateBuffer@@YAPAVCSalBuffer@@PBU_CBUFFERDESC@@@Z
// Naming (R1, 2026-12-24): the self was ?CreateCombatAction@CVtable_012b4f84@@SAPAV1@PAX@Z.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3CD00, 222 bytes (+ int3 padding), plain `ret` (a static).
// Label correction: the catalog files this row under CTCHeroStats (propagated); it lives in the no-RTTI 0x00C3xxxx
// library module and creates the object whose ctor 0x00C3C660 stores vtable 0x012B4F84 over the base 0x012B4F74
// (see SetupEventNotification 0x00C3C4E0), so the classes are named after their vtables; the catalog's member name
// is kept, the real one is unknown.
// Callees: the pool's GetHead() @ 0x00C3C9A0, RemoveHead() @ 0x00C3CA30 and Add(object) @ 0x00C3C9B0 (object
//          @ 0x0143BC00, its signed mode word at +0x0C read directly), CodaMalloc @ 0x00C3C360 (0x40 bytes, through the
//          inline CCodaObjectBase::operator new), the ctor @ 0x00C3C660, Initialise(void*) @ 0x00C3C6B0,
//          the result log's Report(long) @ 0x00C3D090 (object @ 0x0143BB58), the virtual deleting destructor (slot 0).
// Shape: /EHsc frame for the new-expression (state 0 around the ctor, the raw block spilled for the funclet); a
// non-zero result is reported, a negative one deletes a freshly newed object (pooled ones are left alone) and
// returns 0; success files the object (popping it from the free head first when pooled). All failures share one
// `return 0` tail at the end: the two null tests jump to a label (separate early returns each get their own EH
// epilogue, a merged `if (object)` test loses the per-branch tests).
// Base chain (link-first, 2026-12-19): 0x012B4F74's destructor 0x00C33120 ends in ~CVtable_012b5860 0x00C3C5C0, which tail-jumps
//   to ~CCodaObject; its constructor 0x00C3C590 calls ??0CCodaObject@@QAE@XZ 0x00C4CF20. So `new` and `delete` are the GameCODA
//   root's inline forwarders on engine/CCodaObjectBase.h: the body calls _CodaMalloc directly, and retail's unwind funclet
//   0x01214F40 calls 0x00C33100, the out-of-line ??3CCodaObjectBase@@SAXPAX@Z copy (was a row-local operator pair whose
//   delete was bound straight to CodaFree 0x00C3C370).
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODA_BUFFERS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CCodaContext.h"
#include "engine/CSalBuffer.h"

CSalBuffer* __cdecl CodaCreateBuffer(const _CBUFFERDESC* pDesc)
{
    CSalBuffer* pBuffer;
    int result;
    if (CODA_Buffers.GetNumFree() >= 0) {
        CSalBuffer* pFree = static_cast<CSalBuffer*>(CODA_Buffers.GetFree());
        if (pFree == 0)
            goto failed;
        pBuffer = pFree;
    } else {
        pBuffer = new CSalBuffer;
        if (pBuffer == 0)
            goto failed;
    }
    result = pBuffer->Create(*pDesc);
    if (result)
        CODA.SetError(result);
    if (result >= 0) {
        if (CODA_Buffers.GetNumFree() >= 0)
            CODA_Buffers.RemoveFree();
        CODA_Buffers.Add(pBuffer);
        return pBuffer;
    }
    if (CODA_Buffers.GetNumFree() < 0)
        delete pBuffer;
failed:
    return 0;
}
