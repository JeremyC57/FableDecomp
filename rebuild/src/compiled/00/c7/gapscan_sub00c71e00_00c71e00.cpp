// CSalOpenALVoice::GetPlayCursor() const -- returns 0 (the OpenAL voice keeps no play cursor)
// Leaf: ?GetPlayCursor@CSalOpenALVoice@@UBEIXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C71E00, 3 bytes: xor eax,eax ; ret. Retail references: slot 13 of the three OpenAL voice
//   vftables only (0x012BEE40 ??_7CSalOpenALVoice, 0x012B8CC8 ??_7CSalOpenAL3DVoice, 0x012B8D48 ??_7CSalOpenAL2DVoice).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?GetPlayCursor@CSalOpenALVoice@@UBEIXZ, a 3-byte COMDAT
//   byte-identical to retail (sdkcmp2). Slot 13 is the GetPlayCursor slot of the fork's CSalVoice order (the SDK ??_7CSalOpenALVoice holds
//   GetPlayCursor between ReleaseEnvelopes, retail slot 12 0x00C597B0, and SetPlayCursor, retail slot 14 0x00C72800). No PDB set names it.
//   Was the gapscan stand-in ?Get@T@@QAEHXZ (NFB28 run oalv_gpc).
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

unsigned int CSalOpenALVoice::GetPlayCursor() const
{
    return 0;
}
