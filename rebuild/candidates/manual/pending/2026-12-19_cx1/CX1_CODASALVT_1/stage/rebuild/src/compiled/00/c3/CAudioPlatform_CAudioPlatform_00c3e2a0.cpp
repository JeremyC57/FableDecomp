// CSalContext::~CSalContext() -- the GameCODA SAL context's inline virtual destructor, out-of-line copy: own vtable (0x012B5B80), Release
//   (0x00C4D1F0, called directly), the four voice lists at +0x40, +0x2C, +0x18 and +4 destroyed out of line in reverse order
//   (??1CCodaObjectList 0x00C3CAA0, EH states 3..0), then the CCodaObjectBase root vtable (0x012B5868) from its inline empty destructor
// Leaf: ??1CSalContext@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E2A0, 122 bytes, thiscall, plain `ret`.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib emits ??1CSalContext@@UAE@XZ only as
//   pick-any COMDATs (selection 2) in SalContext.obj (115 bytes) / SalPlatform.obj (54 bytes), i.e. the SDK header's inline destructor
//   (Release, the four CCodaObjectList members m_Hw2DVoices..m_Sw3DVoices of the CodeView layout); retail is the native /EHsc build.
//   Was ??1CAudioPlatform@@UAE@XZ on a row-local model (sweep1 identity: the vtable 0x012B5B80 it stores, slot 3 = CSalContext::Release).
// Form (inline-dtor header opt-in + DEFDTOR harness home): engine/CSalPlatform.h FABLE_RETAIL_CSALCONTEXT_VTABLE (CX1_CODASALVTHDR_1)
//   declares `virtual ~CSalContext() { Release(); }` and the whole native vftable; the harness below makes VC7.1 emit the destructor's
//   pick-any COMDAT. The same unit emits ??_7CSalContext@@6B@ (slots as retail 0x012B5B80) and with it the slot functions the Option S
//   include rows 0x00C3E320 (ReleaseBufferStream), 0x00C3E330 (AllocateHw2DStreamVoice), 0x00C3E340..0x00C3E370 (Create*Voice) and
//   0x00C3E380 (??_G) take as their leaves; the unwind funclets 0x012150C0..0x012150E9 include this source as well.
// Retail evidence the destructor is inline: no out-of-line ??1CSalContext in the SDK; the deleting destructor 0x00C3E380 and
//   ~CSalPlatform 0x00C3F380 call this copy.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#include "engine/CSalPlatform.h"
namespace {   // Emission harness (not a retail function): a qualified call makes VC7.1 emit the inline destructor's pick-any
              // COMDAT, as the deleting destructor's call does in retail. It references only the home.
void DestroyContext(CSalContext* context) { context->CSalContext::~CSalContext(); }
}
