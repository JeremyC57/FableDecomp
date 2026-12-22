// Leaf: ?Reset@?$CCountedPointer@VCLightInfo@CTCLight@@@@QAEXPAVCLightInfo@CTCLight@@@Z
// void CCountedPointer<CTCLight::CLightInfo>::Reset(CTCLight::CLightInfo *) -- drop the shared count block (destroying the object on last reference), then adopt the new object
//   Was the stand-in label: CCountedPointer_006409a0::Reset(T*) -- drop the shared count block (destroying the object on last reference), then adopt the new object
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00641EB0, oracle length 103 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Intrusive-count smart pointer {object, count block}: the 12-byte count block holds the
// reference count, the per-type destroy function (0x006409A0, called with the object in ecx)
// and the object. Reset() decrements the old block (re-reading it after the decrement: the count
// is touched through a reference), destroys + frees it on zero, then adopts the new object by
// allocating a fresh block (operator new @ 0x00BFEA1A, null-checked; delete @ 0x00BFE9BC). The
// instantiation is named from the manifest label when unique, else from the destroy function.
// One of 74 bodies of this shape.
// Other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling; link-fix only): 0x00640DF0 keeps `?Reset@?$CCountedPointer@UCLightInfo@@@@QAEXPAUCLightInfo@@@Z`.
//   The tracker keeps this row open until those callers are respelt to this name.
// TU: VC7.1 emits ?Reset@?$CCountedPointer@VCLightInfo@CTCLight@@@@QAEXPAVCLightInfo@CTCLight@@@Z as a pick-any COMDAT in the landed row 0x00641020 (CTCLight_OnSerialise_00641020.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/64/CTCLight_OnSerialise_00641020.cpp"
