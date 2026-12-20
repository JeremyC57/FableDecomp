// CDriver::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when bit 0 of the flags is set; returns this
// Leaf: ??_GCDriver@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0EEF0, 28 bytes (`push esi ; mov esi,ecx ; call ~CDriver ; test byte ptr [esp+8],1 ; je ; push esi ;
//   call operator delete ; add esp,4 ; mov eax,esi ; pop esi ; ret 4`). No vftable slot and no code or data reference reaches it in Fable.exe.
// Names (CX1 CX1_GDEL_1, link-first group 1; coordinator ruling for unreferenced deleting destructors: the `delete p` form, the class
//   proven from the destructor it calls): it calls 0x00C1E260 ??1CDriver@@QAE@XZ (non-virtual, landed), so this is that class's compiler-generated
//   scalar deleting destructor. Descriptive (libpk; descriptive_names line). Was the free stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor.
// Model: libpk/CScriptHost.h (struct CDriver of libpk/CCustomDriver.h).
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
namespace {   // Fidelity: scaffolding, not retail (`delete` of a CDriver emits its scalar deleting destructor COMDAT; never called)
void DeleteDriver(CDriver* driver) { delete driver; }
}
