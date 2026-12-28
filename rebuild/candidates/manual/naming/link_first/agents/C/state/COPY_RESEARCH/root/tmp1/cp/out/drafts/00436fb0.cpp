// CTBaseSingleton<CEngineManager>::Get() -- create the engine manager singleton (empty engine list, empty changed-area vector) on first use, return it
// Leaf: ?Get@?$CTBaseSingleton@VCEngineManager@@@@SIAAVCEngineManager@@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00436FB0, length 112 bytes (105 + int3 padding), `ret` (static __fastcall, no arguments).
// Name: the CTBaseSingleton<T>::Get template of the landed CTBaseSingleton<CConsole>::Get 0x00414C90; the object built (0x14 bytes)
// stores vtable 0x01231584 = CEngineManager (rtti-vtables.tsv); many callers (0x004353A0, 0x004354AF, ... 0x0050233F). The
// catalog's "Get" is right.
// Callees: operator new @ 0x00BFEA1A (0x14), malloc @ 0x00BFEA0E (the list's 12-byte sentinel node -- Fable's STLport node
// allocator), CCountedPointer<CEngineManager>::Reset @ 0x004366B0 (landed generic Reset) on the static Instance at 0x013BA854.
// Shape: /O2 (16-aligned); as 0x00414C90 but CEngineManager's implicit constructor is inlined: the vtable store, then STLport
// list<CIEngine*>'s constructor (`_M_node` = 0, allocate the sentinel, next = prev = itself, store it), then
// vector<C2DBoxI>'s three zero pointers (the last one scheduled after the Reset argument push); `edi` holds the zero for the
// null-tested new; Reset + `return *Instance.Data` are tail-duplicated into both arms. Both containers need their real STLport
// structure (the wave-25 "24i" lesson): the list's node pointer and the vector's end-of-storage pointer live in an
// _STLP_alloc_proxy built from an `allocator_type()` default-argument temporary; with plain members VC schedules all three
// vector zeros after `push esi ; mov ecx` and the node store after `add esp,4` (graded DIFFER 105v105, scheduling only).
// Layout: Ego_r.pdb CEngineManager (32 bytes with a 12-byte list and a 16-byte vector) -> retail 0x14: vptr (CTBaseSingleton),
// Engines +0x04 (STLport list: one node pointer), ChangedAreas +0x08 (STLport vector: 12 bytes). No engine header exists.
// Model: engine/CEngineManager.h and engine/CTBaseSingleton.h (~CEngineManager is declared only: the deleting destructor 0x00437020 calls 0x00437040).
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#include <new>
#include "engine/CEngineManager.h"
template CEngineManager& __fastcall CTBaseSingleton<CEngineManager>::Get();
// Naming (NF506 item 2, F505-1): the stand-in public static `Instance` (?Instance@?$CTBaseSingleton@VCEngineManager@@@@2V...A)
// respelled onto the datum 0x013BA854's PDB name, the private static ?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A
// (Ego_d carved name; engine/CTBaseSingleton.h's member; the landed 0x00507650 binds it). Bytes unchanged.
