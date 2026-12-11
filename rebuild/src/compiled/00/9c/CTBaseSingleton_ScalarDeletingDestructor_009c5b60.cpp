// CTBaseSingleton<CFileInstaller>::`scalar deleting destructor'(unsigned int flags) -- the inline empty destructor (restores the class's
//   vtable), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_G?$CTBaseSingleton@VCFileInstaller@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C5B60, 31 bytes, thiscall `ret 4`; slot 0 of ??_7?$CTBaseSingleton@VCFileInstaller@@@@6B@ 0x0129B414.
// Name: FableWin.pdb ??_G?$CTBaseSingleton@VCFileInstaller@@@@UAEPAXI@Z (Ego_r.pdb lists the ??_E alias of the same function).
//   Callee: operator delete 0x00BFE9BC.
// Respell (C32X, 2026-12-11): was ??_GCTBaseSingleton@@UAEPAXI@Z, a deleting destructor of a row-local non-template `struct CTBaseSingleton`.
//   The landed CFileInstaller::~CFileInstaller 0x009C5170 (Codex pass 32) emits this copy as a pick-any COMDAT from the shared
//   engine/CTBaseSingleton.h with the inline destructor (FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32); this row emits the same copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#include <new>
#include "engine/CFileInstaller.h"

namespace {
// Fidelity: scaffolding, not retail: a TU-internal class whose implicit constructor runs the singleton base's inline protected constructor
// (its vtable store), so this object emits ??_7?$CTBaseSingleton@VCFileInstaller@@@@6B@ and with it this deleting destructor as pick-any
// COMDATs (GOTCHAS nf86 / nf88; retail's 0x009C5B60 is that copy). Internal to this TU; never called.
struct ProbeFileInstallerSingleton : CTBaseSingleton<CFileInstaller> {
};
void ReferenceFileInstallerSingletonVtable(void* where)
{
    new (where) ProbeFileInstallerSingleton;
}
}
