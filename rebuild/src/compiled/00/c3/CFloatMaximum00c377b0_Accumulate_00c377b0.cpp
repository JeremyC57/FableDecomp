// CUnprovenListItem_012b4190::Accumulate(float value) -- raise the running maximum at +0xc to the value when the value is larger
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C377B0, length 24 bytes. Callees: none.
// The chunk label "CTCLook::SetHeadTurnState" is propagated (CTCLook has no float at +0xc that is maxed): the only caller is
// the landed forwarder 0x00C44BC0 (`target->Receive(m_value)` with the member at +4) in the 0x00C4xxxx engine module, so
// the class is named by address. Shape: `fld value ; fcomp [ecx+0Ch] ; test ah,41h ; jne` is `value > m_max`
// (skip when below or equal), and the float is copied as a dword through eax.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c377b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Accumulate@CUnprovenListItem_012b4190@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: ambient volume path. See PROOF.md.
#define FABLE_RETAIL_AMBIENT_VOLUME_PASS33
#define FABLE_RETAIL_AMBIENT_VISITORS_PASS33
#define FABLE_RETAIL_AMBIENT_GAIN_PASS33
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"
#include "libpk/CAudioParamBlock.h"
FABLE_STATIC_ASSERT(offsetof(CAmbientEmitter,Channels)==0x50);
FABLE_STATIC_ASSERT(sizeof(CAmbientVolumeVisitor)==8);
FABLE_STATIC_ASSERT(offsetof(CUnprovenListItem_012b4190,Peak)==12);

void CUnprovenListItem_012b4190::Accumulate(float value)
{
    if (value > Peak)
        Peak = value;
}
