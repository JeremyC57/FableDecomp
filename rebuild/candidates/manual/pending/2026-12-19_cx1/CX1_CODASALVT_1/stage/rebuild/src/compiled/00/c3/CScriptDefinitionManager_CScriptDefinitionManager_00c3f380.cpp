// CSalPlatform::~CSalPlatform() -- the GameCODA SAL platform's inline virtual destructor, out-of-line copy: own vtable (0x012B5BC0),
//   Release (0x00C3E580, EH state 0), then the CSalContext destructor (out of line, 0x00C3E2A0)
// Leaf: ??1CSalPlatform@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F380, oracle length 79 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov dword ptr [esi],offset vtable ; mov dword ptr [esp+10h],0 ; call Release ; mov ecx,esi ; mov dword ptr [esp+10h],-1 ; call ~CSalContext ; mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib has no out-of-line ??1CSalPlatform COMDAT
//   (SalPlatform.obj inlines the destructor into its pick-any ??_GCSalPlatform@@UAEPAXI@Z); the SDK class's virtual destructor is
//   inline. Was ??1CScriptDefinitionManager@@QAE@XZ, a spelling three landed rows defined (0x00C331A0, 0x00C3CEC0 and this one; one
//   collision fewer) on a row-local model.
// Form (inline-dtor header opt-in + DEFDTOR harness home): engine/CSalPlatform.h FABLE_RETAIL_CSALCONTEXT_VTABLE declares
//   `virtual ~CSalPlatform() { Release(); }`; the harness below makes VC7.1 emit its pick-any COMDAT. VC7.1 keeps ~CSalContext out of
//   line here, as retail does. The same unit emits ??_7CSalPlatform@@6B@ (slots as retail 0x012B5BC0) and with it the deleting destructor
//   the Option S include row 0x00C3F360 takes as its leaf; the unwind funclet 0x012151C0 includes this source.
// Retail evidence the destructor is inline: no out-of-line ??1CSalPlatform in the SDK; the deleting destructor 0x00C3F360 calls this copy.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#include "engine/CSalPlatform.h"
namespace {   // Emission harness (not a retail function): a qualified call makes VC7.1 emit the inline destructor's pick-any
              // COMDAT, as the deleting destructor's call does in retail. It references only the home.
void DestroyPlatform(CSalPlatform* platform) { platform->CSalPlatform::~CSalPlatform(); }
}
