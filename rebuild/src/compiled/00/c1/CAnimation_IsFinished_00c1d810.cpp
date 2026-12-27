// CStreamedSample::GetReadLength() -- how many bytes are read for the sample: the bytes of its first block that stand before it, and its own length
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1D810, 13 bytes.
// Callee: CSample::GetStreamBlockPrefix 0x00C1E9C0. The length is the first word of the format, +8 of the sample.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1d810 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetReadLength@CStreamedSample@@QAEKXZ
// Flags: /O2 /Oy /W3
// Descriptive: reader arithmetic at 00C1D8C0 and 00C1D950, streamed sample table 012B32A0.
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CStreamSoundBank.h"
FABLE_STATIC_ASSERT_AT(311, sizeof(CSample)==32);
FABLE_STATIC_ASSERT_AT(312, offsetof(CStreamSoundBank,m_drivers)==0x50);
FABLE_STATIC_ASSERT_AT(313, offsetof(CStreamSoundBank,m_samples)==0x2c);

#include "libpk/CStreamBlockReader.h"

FABLE_STATIC_ASSERT_AT(314, offsetof(CStreamedSample,m_position)==32);

unsigned long CStreamedSample::GetReadLength()
{
    return GetStreamBlockPrefix() + m_format.m_length;
}
