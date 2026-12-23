#pragma optimize("s",on)
// Leaf: ?ScalarDeletingDestructor_004852d1@T@@QAEPAXI@Z
// Name: generated, link-only. Nothing in Fable.exe refers to this deleting destructor, and the PDB objects of its neighbours give only candidates.
//   It calls ~CWideString on this: the class itself and every class whose first member is a CWideString compile alike, so the class stays open.
// vector deleting destructor whose deallocator is the engine free helper (0x00bfe9bc),
// cleaned with `pop ecx` (size peephole). __fastcall this=ecx, flags=stack (ret 4).
class CWideString { public:
    ~CWideString();   // 0x0099B510 (Ego_r.pdb ??1CWideString@@QAE@XZ)
};
struct T {  void* ScalarDeletingDestructor_004852d1(unsigned flags); };
void operator delete(void*);
void* T::ScalarDeletingDestructor_004852d1(unsigned flags) {
    ((CWideString*)this)->CWideString::~CWideString();
    if (flags & 1) operator delete(this);
    return this;
}