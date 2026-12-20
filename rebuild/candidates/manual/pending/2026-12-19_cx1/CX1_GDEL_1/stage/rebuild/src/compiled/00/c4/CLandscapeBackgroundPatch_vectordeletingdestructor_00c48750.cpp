// CPKDecompressedStream::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when bit 0 of the flags is set; returns this
// Leaf: ??_GCPKDecompressedStream@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48750, 28 bytes (`push esi ; mov esi,ecx ; call ~CPKDecompressedStream ; test byte ptr [esp+8],1 ; je ; push esi ;
//   call operator delete ; add esp,4 ; mov eax,esi ; pop esi ; ret 4`). No vftable slot and no code or data reference reaches it in Fable.exe.
// Names (CX1 CX1_GDEL_1, link-first group 1; coordinator ruling for unreferenced deleting destructors: the `delete p` form, the class
//   proven from the destructor it calls): it calls 0x00C62750 ??1CPKDecompressedStream@@QAE@XZ (non-virtual, landed), so this is that class's compiler-generated
//   scalar deleting destructor. Descriptive (libpk; descriptive_names line). Was the free stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor.
// Model: a row-local declaration (no shared header models the class).
class CPKDecompressedStream {   // no shared header models the class (the landed destructor 0x00C62750 keeps its own row-local model); only its
public:                         // out-of-line non-virtual destructor is needed here
    ~CPKDecompressedStream();                          // 0x00C62750
};
namespace {   // Fidelity: scaffolding, not retail (`delete` of a CPKDecompressedStream emits its scalar deleting destructor COMDAT; never called)
void DeleteDecompressedStream(CPKDecompressedStream* stream) { delete stream; }
}
