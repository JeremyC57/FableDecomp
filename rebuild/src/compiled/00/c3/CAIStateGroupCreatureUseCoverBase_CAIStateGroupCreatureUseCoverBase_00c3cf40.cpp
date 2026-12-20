// CCodaSource::~CCodaSource() -- the GameCODA source's inline virtual destructor, out-of-line copy: own vtable (0x012B5A88), Release
//   (@ 0x00C44170, EH state 1), the queue member at +0x54 destroyed (its inline destructor = CCodaBufferQueue::Release @ 0x00C44550,
//   state 0), then the base CCodaObject destructor (@ 0x00C4CF40)
// Leaf: ??1CCodaSource@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3CF40, oracle length 92 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov dword ptr [esi],offset vtable ; mov dword ptr [esp+10h],1 ; call Release ; lea ecx,[esi+54h] ; mov byte ptr [esp+10h],0 ; call CCodaBufferQueue::Release ; mov ecx,esi ; mov dword ptr [esp+10h],-1 ; call ~CCodaObject ; mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Names (CX1 CX1_CODASRC_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib emits ??1CCodaSource@@UAE@XZ only as
//   pick-any COMDATs (selection 2) in CodaContext.obj / Coda2DSource.obj (vptr, the direct Release call, the queue's inline destructor,
//   ~CCodaObject; 30 bytes without an EH frame: same structure, native /EHsc build) and inlines it into ??_GCCodaSource in CodaSource.obj.
//   Was ??1CAIStateGroup_CreatureUseCoverBase@@QAE@XZ on a row-local model (NAME_FIXES, CX1e).
// Form (inline-dtor header opt-in + DEFDTOR harness home, kit 3 of 3): engine/CCodaSource.h FABLE_RETAIL_CCODASOURCE_INLINE_DTOR is the
//   SDK's inline `virtual ~CCodaSource() { Release(); }`; the harness below makes VC7.1 emit its pick-any COMDAT. The same unit emits the
//   vftable ??_7CCodaSource@@6B@ (slots as retail 0x012B5A88 under FABLE_RETAIL_PASS22_CCODA3D_CREATE + FABLE_RETAIL_CCODASOURCE_EAX) and
//   with it the slot functions the Option S include rows 0x00C3CFA0 (Is3D), 0x00C3CFB0 (IsCreated) and 0x00C3CFC0 (??_G) take as their
//   leaves; the unwind funclets 0x01214F80 / 0x01214F88 include this source as well.
// Callees: Release 0x00C44170 is ?Release@CCodaSource@@UAEXXZ (slot 4); that row still defines ?Close@CMarkedBufferOwner@@UAEXXZ (owed
//   CAudioObject slice), so this binding stays unresolved, replacing the equally unresolved ?Cleanup@CAIStateGroup_CreatureUseCoverBase@@QAEXXZ.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#define FABLE_RETAIL_CCODASOURCE_INLINE_DTOR
#define FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES
#include "engine/CCodaSource.h"
namespace {   // Emission harness (not a retail function): a qualified call makes VC7.1 emit the inline destructor's pick-any
              // COMDAT, as the deleting destructor's call does in retail. It references only the home.
void DestroySource(CCodaSource* source) { source->CCodaSource::~CCodaSource(); }
}
