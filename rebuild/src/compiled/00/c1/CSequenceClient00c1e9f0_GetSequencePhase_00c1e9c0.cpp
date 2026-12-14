// CSample::GetStreamBlockPrefix() -- 0 when the owner (+4) has no combat sequence, else this->GetTime() modulo the sequence period
// Retail: Fable.exe @ 0x00C1E9C0, 38 bytes (tail jump). Descriptive name (no PDB/RTTI covers the 0x00C1xxxx module).
// Label correction: the manifest row "CWorldMap::GetNextRegionOnRouteTo" is a propagation; this is the sibling of the
// landed CSample::GetAlignedDuration 0x00C1E9F0 (same owner/sequence test, same virtual slot 6) and is
// called from 0x00C1D7D3, 0x00C1D7FD, 0x00C1D813, 0x00C1E2CC, 0x00C1E3A1, 0x00C1EA8D, 0x00C2631A.
// Callees: this's virtual slot 6 GetTime() (+0x18), GetStreamBlockOffset 0x00C1E970 (libpk/CStreamBlockReader.h:
// `__fastcall(reader, position)` = position % reader->GetBlockSize(); the owner's +4 member is the CStreamBlockReader).
// Shape: the class model of the landed 0x00C1E9F0; right-to-left argument evaluation calls GetTime() before the
// sequence pointer is re-read through the owner, and the register-only `__fastcall` call is a sibling `jmp`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1e9c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetStreamBlockPrefix@CSample@@QAEJXZ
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

long CSample::GetStreamBlockPrefix()
{
    if (!m_pHost->Payload)
        return 0;
    return GetStreamBlockOffset(static_cast<CStreamBlockReader*>(m_pHost->Payload), GetStreamPosition());
}
