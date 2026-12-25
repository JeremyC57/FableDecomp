// CSalBuffer::~CSalBuffer() -- EH-framed destructor: stores the vtable (0x012B4F84), shuts down out of line (@ 0x00C3C720), then the base destructor (out of line @ 0x00C33120)
// Leaf: ??1CSalBuffer@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Naming (R1, 2026-12-24): the self was ??1CScriptDefinitionManager@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C331A0, oracle length 79 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov dword ptr [esi],offset vtable ; mov dword ptr [esp+10h],0 ; call Shutdown ; mov ecx,esi ; mov dword ptr [esp+10h],-1 ; call ~CBase ; mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// The derived vtable is stored, EH state 0 covers the body (the base is alive and its destructor is
// out of line), the out-of-line Shutdown runs on `this`, then the base destructor (state -1). `this`
// is kept in the frame for the unwind funclet, which destroys the base. The class comes from the
// manifest label; the base and the helper are descriptive. One of 4 bodies of this shape.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalBuffer.h"

CSalBuffer::~CSalBuffer()
{
    CSalBuffer::Release();
}
