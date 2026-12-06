// CThing::Create(long defIndex, long player, long map, bool levelPersistent) -- allocate and construct a bare CThing (class type 15) and initialise it from the parameters; null when the allocation is refused or the initialisation fails
// Leaf: ?Create@CThing@@SIPAV1@JJJ_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CA1D0, length 96 bytes (95 + int3 padding), __fastcall (ecx = defIndex, edx = player), `ret 8`.
// Identity: Ego_r.pdb + FableWin.pdb `?Create@CThing@@SIPAV1@JJJ_N@Z` (public static __fastcall); 16 callers (0x006E08FE .. 0x00870BCF).
// Callees: the class operator new CThing::operator new(size, bool) 0x004C7380 expanded inline (CClassFactory::CanAllocateClassInfo 0x00A36F70 on
//   CThing::GetPCurrentThingManager() 0x013B8A1C, then the MSVCR71 operator new[] 0x00BFEB22 for 0x98 bytes), CThing::CThing(unsigned long)
//   0x004C9030 (protected), CThing::ConstructFromParams(long, long, long, bool) 0x004CA010 (protected).
// Unit (agent BEH13, landing beh11_rsP ruling 4 / beh10_rsA ruling 2): the port of this row's former local CThing model onto engine/CThing.h.
//   The header declares operator new out of line (it is not inline in FableWin.pdb), so the body that expands it is compiled in operator new's
//   TU: the owner row 0x004C7380 defines Create (and emits the in-class CThing::Alloc 0x004CD4D0); this thin row compiles that translation
//   unit with no code of its own (Option S, the nf251 / NF422 thin-row pattern). Bytes unchanged.
#include "../src/compiled/00/4c/CThing_operatornew_004c7380.cpp"
