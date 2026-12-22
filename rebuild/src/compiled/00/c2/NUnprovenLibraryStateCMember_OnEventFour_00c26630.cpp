// CPooledResource::EventRelease(CSoundEventManager* manager) -- if the resource is active, deactivate it with its manager
// Leaf: ?EventRelease@CPooledResource@@UAEXPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C26630, 17 bytes, thiscall `ret 4`; slot 4 of vtable 0x012B3FDC. Callees: IsActive 0x00C265A0, Deactivate 0x00C26580.
// Identity (descriptive; libpk has no PDB): the method name libpk/CPooledResource.h declares for that slot.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x00C265B0, whose file holds the body; this row adds no code. Likely one source file, not
//   proven (libpk has no PDB): one address run, and this function only matches when the compiler has seen IsActive's body. Was landed as
//   NUnprovenLibraryState::CMember::OnEventFour over a local model of the same object.
#include "../src/compiled/00/c2/CPooledResource_Release_00c265b0.cpp"
