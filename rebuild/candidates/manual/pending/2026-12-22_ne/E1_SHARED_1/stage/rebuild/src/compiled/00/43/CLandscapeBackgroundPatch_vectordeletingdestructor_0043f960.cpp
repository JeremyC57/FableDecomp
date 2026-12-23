// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor_0043f960@T@@QAEPAXI@Z
// Name: generated, link-only. Nothing in Fable.exe refers to this deleting destructor, and the PDB objects of its neighbours give only candidates.
//   It calls ~CWideString on this: the class itself and every class whose first member is a CWideString compile alike, so the class stays open.
class CWideString { public:
    ~CWideString();   // 0x0099B510 (Ego_r.pdb ??1CWideString@@QAE@XZ)
};
struct T {  void* ScalarDeletingDestructor_0043f960(unsigned flags); };
void __cdecl operator delete(void* p);
void* T::ScalarDeletingDestructor_0043f960(unsigned flags) {
    ((CWideString*)this)->CWideString::~CWideString();
    if (flags & 1) ::operator delete(this);
    return this;
}