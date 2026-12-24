// CCutsceneDef::~CCutsceneDef() -- implicit definition destructor: destroy the eight vector<CCharString> members in reverse order (Answer1 .. Macro: each element's ~CCharString, then free the storage), free the SubDefInfoMap vector storage (+0x29), then the inline CDefClassBase / CDefPointeeBase levels (CDefPointeeBase vtable) and ~CResource
// Leaf: ??1CCutsceneDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F29DC0, 382 bytes, thiscall, tail `jmp 0x009FC550` (~CResource).
// Identity (proven): its only caller is 0x00F29DA3 inside the scalar deleting destructor 0x00F29DA0, slot 0 of vtable
//   0x012FB6E0 -- the vtable the landed CCutsceneDef::CCutsceneDef 0x00F29D00 stores (Ego_r.pdb ??0CCutsceneDef@@QAE@XZ). The
//   vtable's slots 10-16 / 21 / 22 / 24 are CParentDefClassBase's (0x004303B0 .. 0x004303E0) and slots 18-20 are the
//   CCutsceneDef overrides Transfer 0x00F2A1D0, Copy 0x00F29FF0, GetSizeofClass 0x00F29D90, so the retail TU order is
//   GetSizeofClass, ctor, ??_G, ??1, Copy, Transfer -- the Ego_r.pdb CCutsceneDef set (??0, ??1CCutsceneDef@@UAE@XZ, ??_E,
//   Alloc, Transfer, ??4, Copy) and FableWin.pdb's (??0, Copy, GetSizeofClass, Transfer, ??4, ??_E, ??1). The member offsets
//   are Ego_r.pdb's eight `vector<CCharString>` members Macro, SkipCond, Lights, LightScene, SetupCond, Sound, Answer0, Answer1
//   at retail +0x3C..+0x90 (12-byte STLport vectors after the 0x39-byte packed CParentDefClassBase), destroyed last-first.
//   The catalog label "CTCInventoryMap::ResetPrimitiveHandles" is propagated and wrong (the 0x00F29DA0 ??_G is landed as a
//   CLandscapeBackgroundPatch `vector deleting destructor` stand-in calling this row as @CLandscapeBackgroundPatch_dtor_00f29dc0@4).
// Callees: CCharString::~CCharString 0x0099EAE0 (per element), free 0x00BFEA14 (STLport allocator<T>::deallocate),
//   CResource::~CResource 0x009FC550.
// Shape: CCutsceneDef and CParentDefClassBase declare no destructor (VC7.1 drops their dead vtable stores; only the
//   CDefPointeeBase store of the inline ~CDefClassBase remains); each STLport ~vector<CCharString> keeps start/finish in
//   edi/ebx for the _Destroy loop and ~_Vector_base re-reads _M_start for the null-tested free; the SubDefInfoMap's
//   pair elements are trivially destructible (__true_type: no loop). Model copied from the landed ~CCardDef 0x007D7950.
// Unit (2026-12-24): the class's own unit, whose constructor 0x00F29D00 stores the class table. That object emits this function with retail's bytes; no code of its own.
#include "../src/compiled/00/f2/CCutsceneDef_CCutsceneDef_00f29d00.cpp"
