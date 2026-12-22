// CAmbientVoiceGainVisitor::Visit(CPKVoiceHandle*) -- calls CPKVoiceHandle::UpdateScaledParameter with the emitter that sent the visitor
// Leaf: ?Visit@CAmbientVoiceGainVisitor@@UAEXPAVCPKVoiceHandle@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44C40, 16 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; mov ecx, dword ptr [esp + 4] ; push eax ; call 0xc61f60 ; ret 4
// Identity: slot 0 of the vtable 0x012B7BBC; CAmbientEmitter::Finish 0x00C44E30 builds the visitor with itself and hands it to its list. Callee: CPKVoiceHandle::UpdateScaledParameter 0x00C61F60.
//   libpk has no PDB or RTTI; the class name is descriptive.
#define FABLE_RETAIL_AMBIENT_HANDLE_GAIN_PASS33
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CAmbientEvent.h"
#include "libpk/CAmbientVisitors.h"

void CAmbientVoiceGainVisitor::Visit(CPKVoiceHandle* handle)
{
    handle->UpdateScaledParameter(m_pEmitter);
}
