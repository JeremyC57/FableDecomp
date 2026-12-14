// CSample::GetStreamBlockPadding() -- 0 when the owner (+4) has no combat sequence (+4 of the owner); else CombatSequence_AlignDuration(sequence, this->vfunc6(), m_extra (+8))
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1E9F0, length 43 bytes (+ int3 padding).
// Callees: this's virtual slot 6 (`call [edx+18h]`, no arguments), GetStreamBlockTail @ 0x00C1E990 (libpk/CStreamBlockReader.h; was CombatSequence_AlignDuration)
// (`__fastcall(sequence, time, extra)`: ecx, edx and one stack word, `ret 4`; it rounds `IsBoastSequence-based start +
// extra` up to the sequence's period).
// Label correction: the manifest's "CThingFilter_In3DRange::operator()" is propagated -- the body takes no argument and
// lives in the 0x00C1xxxx module next to the landed CCombatSequenceBase/QueryDistance rows (0x00C1E970, 0x00C1E280,
// which calls this row as its "First" query). Class modelled from the bytes and named by address.
// Shape: right-to-left argument evaluation -- `push [esi+8]` precedes the virtual call, the sequence pointer is
// re-read through the owner after it.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1e9f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetStreamBlockPadding@CSample@@QAEJXZ
// Flags: /O2 /Oy /W3
// Descriptive: private audio types inferred from the five LHA::CDriver slots, format arithmetic and stream alignment.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CScriptHost,Drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CScriptHost,Samples)==0x2c);

#include "libpk/CStreamBlockReader.h"

long CSample::GetStreamBlockPadding()
{
    if (!m_pHost->Payload)
        return 0;
    return GetStreamBlockTail(static_cast<CStreamBlockReader*>(m_pHost->Payload), GetStreamPosition(), m_format.m_length);
}
