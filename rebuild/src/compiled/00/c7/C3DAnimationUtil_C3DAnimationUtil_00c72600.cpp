// CSalOpenALVoice::CSalOpenALVoice() -- constructor of the GameCODA OpenAL (hardware) voice: the CSalBaseVoice constructor (0x00C59BA0),
//   then the class's vftable 0x012BEE40
// Leaf: ??0CSalOpenALVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72600, 18 bytes:
//   push esi ; mov esi,ecx ; call ??0CSalBaseVoice (0x00C59BA0) ; mov dword ptr [esi],offset ??_7CSalOpenALVoice@@6B@ ; mov eax,esi ; pop esi ; ret
// Retail callers: 0x00C564C3, 0x00C56813 (the two derived constructors), 0x00C56896, 0x00C56D06 (the two factories).
// Name: one-source (GameCODA SDK 2.10), three legs. (1) CODAApi.lib Release SalOpenALVoice.obj defines ??0CSalOpenALVoice@@QAE@XZ as an
//   18-byte COMDAT of the same 7 instructions (sdkcmp2: 0 structural, 0 layout differences; relocations ??0CSalBaseVoice,
//   ??_7CSalOpenALVoice@@6B@). (2) Only two SDK constructors call ??0CSalBaseVoice (CSalSwBaseVoice, CSalOpenALVoice) and retail
//   0x00C59BA0 has exactly two callers: 0x00C5B1BF (??0CSalSwBaseVoice) and this one. (3) The vftable 0x012BEE40 has 20 slots whose
//   override set over CSalBaseVoice is the SDK ??_7CSalOpenALVoice set (Create, Release, SetBuffer, PlayQueue, Update, Stop,
//   GetPlayCursor, SetPlayCursor, EAXSet, EAXGet, and the class's own last virtual GetBufferID); account B landed slots 15 / 16 / 19 as
//   ?EAXSet / ?EAXGet / ?GetBufferID@CSalOpenALVoice (rows 0x00C71E10 / 0x00C71E90 / 0x00C724F0), and the EAX property GUIDs follow the
//   table. No PDB set names it. Was the propagated stand-in ??0C3DAnimationUtil@@QAE@XZ (T3 nf285; NFB27 run oal, R-NFB27-1).
// Built /EHsc, the translation unit also emits the implicit destructor ??1CSalOpenALVoice (0x00C564B0, jmp ??1CSalBaseVoice) and the
//   deleting destructor ??_GCSalOpenALVoice (0x00C72910, slot 0) byte-equal to retail: thin rows of this file.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CSalOpenALVoice.h"

CSalOpenALVoice::CSalOpenALVoice()
{
}
