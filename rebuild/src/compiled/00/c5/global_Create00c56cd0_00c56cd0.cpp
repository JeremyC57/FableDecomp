// CSalOpenAL::Create2DVoice() -- the OpenAL platform's 2D voice factory: `new CSalOpenAL2DVoice` (0x88 bytes) under an EH frame
// Leaf: ?Create2DVoice@CSalOpenAL@@UAEPAVCSalVoice@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56CD0, oracle length 83 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler (0x0121629B) ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; push 88h ;
//   call _CodaMalloc (0x00C3C360) ; mov esi,eax ; add esp,4 ; mov [esp+4],esi ; xor eax,eax ; cmp esi,eax ; mov [esp+10h],eax ; je null ;
//   mov ecx,esi ; call ??0CSalOpenALVoice (0x00C56D06 -> 0x00C72600) ; mov dword ptr [esi],offset ??_7CSalOpenAL2DVoice (0x012B8D48) ;
//   mov eax,esi ; null: mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). Slot 4 of the OpenAL platform vftable 0x012B8C18 (its only retail
//   reference, 0x012B8C28); SDK 2.10 CODAApi.lib Release SalOpenAL.obj ??_7CSalOpenAL@@6B@ holds
//   ?Create2DVoice@CSalOpenAL@@UAEPAVCSalVoice@@XZ in slot 4. The SDK body is the same `new` without the EH frame (41 v 83 bytes:
//   the retail fork is built with C++ EH). The class it creates is CSalOpenAL2DVoice by a second, independent line: its vftable 0x012B8D48
//   differs from ??_7CSalOpenALVoice@@6B@ (0x012BEE40) only in slot 0 and in the SDK class's one override, GetBufferID (slot 19 -> 0x00C73340, the SDK ?GetBufferID@CSalOpenAL2DVoice body instruction for instruction).
//   No PDB set names it. Was the stand-in ?Create_00c56cd0@@YAPAUCDerived_00c56cd0@@XZ (NFB28 run oal23).
// The class has an empty inline constructor and no declared destructor (engine/CSalOpenAL2DVoice.h): this translation unit therefore also emits, as
//   COMDATs, the constructor ??0CSalOpenAL2DVoice (0x00C56810, inlined here and kept out of line as the SDK object keeps it), the
//   scalar deleting destructor ??_GCSalOpenAL2DVoice (0x00C56830), the implicit destructor ??1CSalOpenAL2DVoice (0x00C56850; out of line
//   because of /EHsc) and the unwind funclet 0x01216290. Those rows are thin rows of this file.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL2DVOICE_GETBUFFERID
#define FABLE_RETAIL_CSALOPENAL2DVOICE_INLINE_CTOR
#include "engine/CSalOpenAL2DVoice.h"

CSalVoice* CSalOpenAL::Create2DVoice()
{
    return new CSalOpenAL2DVoice;
}
