// Leaf: _CODA_SourceReleaseQueue@4
// Naming (R1, 2026-12-24): the self was ?Uninitialise@@YGXPAUCMarkedBufferOwner_00c43810@@@Z.
// Uninitialise(CMarkedBufferOwner_00c43810* owner) -- free `__stdcall` helper: shut the owner down if its marked buffer is live, else detach its current target (SetTarget(0), tail call) if it has one
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C35D50, length 39 bytes.
// Retail bytes:  mov ecx,[esp+4] ; mov eax,[ecx+5Ch] ; test eax,eax ; je B ; call Shutdown ; R: ret 4 ; B: mov eax,[ecx+78h] ;
//                test eax,eax ; je R ; mov dword ptr [esp+4],0 ; jmp SetTarget
// Manifest label "CRenderTarget::Uninitialise" is propagated: the body is a free one-argument `__stdcall` function of
// the 0x00C3xxxx module (`ret 4`, ecx never read on entry). Callees: CMarkedBufferOwner_00c43810::Shutdown @ 0x00C43810
// (landed; its marked buffer sits at +0x54 and the buffer pointer at +0x5C is what is tested here) and the setter
// @ 0x00C43E20 (manifest "CExclusiveAssert_UpdateSelectedWeapon"; a `__fastcall` taking the new target, compared with
// the current one at +0x78, returning bool). Shape: the zero argument of the tail call overwrites this function's own
// argument slot (`mov dword ptr [esp+4],0 ; jmp`); both void exits share one `ret 4`.
// CX1_CODASRCQ_1: 0x00C43810 is CCodaSource::ReleaseQueue (GameCODA SDK name, engine/CCodaSource.h opt-in
//   FABLE_RETAIL_CCODASOURCE_QUEUE_API); this call was the stand-in ?Shutdown@CMarkedBufferOwner_00c43810@@QAEXXZ, which no row
//   defined. The owner parameter keeps this row's landed type (its self spelling names it).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CCodaSource.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SourceReleaseQueue(CHANDLE hSource)
{
    CCodaSource* source = static_cast<CCodaSource*>(hSource);
    if (source->Queue().IsCreated())
        source->ReleaseQueue();
    else if (source->GetBuffer())
        source->SetBuffer(0);
}
