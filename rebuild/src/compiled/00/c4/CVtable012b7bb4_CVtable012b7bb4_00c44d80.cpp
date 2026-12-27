// CAmbientVolumeVisitor::CAmbientVolumeVisitor(void*) -- root polymorphic class: vtable, first argument kept at +0x4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44D80, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset CAmbientVolumeVisitor::`vftable' ; mov [eax+0x4],ecx ; ret 4
// One-argument constructor of a root polymorphic class (no base constructor call): installs the
// vtable (0x0X12B7BB4, rtti-vtables.tsv), stores the first argument at +0x4.
// Argument types are not recoverable; `void*` models them. One of 19 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c44d80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CAmbientVolumeVisitor@@QAE@M@Z
// Flags: /O2 /Oy /W3
// The destructor is declared only (kit C_AMBVISIT_1): 0x00C44DC0 defines it, slot 1 calls it at 0x00C45070.
// Descriptive: ambient volume path. See PROOF.md.
#define FABLE_RETAIL_AMBIENT_VOLUME_DTOR_DECL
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
CAmbientVolumeVisitor::CAmbientVolumeVisitor(float volume) : Volume(volume)
{
}
