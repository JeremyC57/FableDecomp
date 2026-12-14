//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CMessageEventDef::operator=(const CMessageEventDef&) -- CParentDefClassBase::operator= @ 0x00431ED0, then 5 members copied in declaration order
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0045BDB6, oracle length 51 bytes.
//   Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//   13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//   
//   Retail bytes:  push esi ; push edi ; mov edi,[esp+0Ch] ; push edi ; mov esi,ecx ; call CParentDefClassBase::operator= ; mov eax,[edi+0x3c] ; mov [esi+0x3c],eax ; mov eax,[edi+0x40] ; mov [esi+0x40],eax ; mov eax,[edi+0x44] ; mov [esi+0x44],eax ; mov eax,[edi+0x48] ; mov [esi+0x48],eax ; mov eax,[edi+0x4c] ; mov [esi+0x4c],eax ; pop edi ; mov eax,esi ; pop esi ; ret 4
//   Copy-assignment of a class derived from CParentDefClassBase (whose own operator= @ 0x00431ED0 is out of
//   line): the base assignment runs first, then this class's 5 trailing members are copied in
//   declaration order and `this` is returned. Member types are not recoverable beyond their sizes
//   (`long` / `unsigned char`). The manifest label (`CThingBuildingDef::operator=`) is propagated;
//   the class is named by its base. One of 11 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0045bdb6 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??4CMessageEventDef@@QAEAAV0@ABV0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMESSAGEEVENTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CMESSAGEEVENTDEF_RTTI_DECLS
#define FABLE_RETAIL_MESSAGE_DEF_ASSIGN_PASS33
#include "engine/CMessageEventDef.h"
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif

CMessageEventDef& CMessageEventDef::operator=(const CMessageEventDef& other)
{
    CParentDefClassBase::operator=(other);
    MaxSeenRadius = other.MaxSeenRadius;
    MaxHeardRadius = other.MaxHeardRadius;
    Lifespan = other.Lifespan;
    ReactionSpeechType = other.ReactionSpeechType;
    Type = other.Type;
    return *this;
}
