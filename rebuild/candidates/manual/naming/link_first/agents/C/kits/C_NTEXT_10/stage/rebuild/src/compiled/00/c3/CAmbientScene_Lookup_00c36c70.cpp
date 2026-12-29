// CAmbientScene::Lookup(unsigned long id) -- the sequence item of a sound id, from the region snapshot at +0xc (a tail call)
// Leaf: ?Lookup@CAmbientScene@@QAEPAUCSequenceItem@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36C70, 8 bytes (thiscall; VC7.1 tail-calls the forward: `mov ecx,[ecx+0Ch] ; jmp rel32`).
// Name (naming wave 20, chunk 687): descriptive (libpk, no PDB) -- CAmbientEvent::Trigger 0x00C61D10 passes CPKArray::GetRandom's id and copies two
//   words from the result (the position record at +4 of the item); the callee is the landed CRegionSnapshot::GetCellOffset
//   0x00C463C0, whose result, the offset at +4 of the entry, the caller reads as the item: hence the cast. Was a `T::Run` forwarder over Run_00c463c0 (the catalog's STLport _Cons_val label is propagated).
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
#define FABLE_RETAIL_VOICE_PARAMS_CALLED_PASS33
#include "libpk/CAmbientEvent.h"

CSequenceItem* CAmbientScene::Lookup(unsigned long id) { return (CSequenceItem*)Grid.Cells->GetCellOffset(id); }
