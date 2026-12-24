// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor@CRegion@@QAEPAXI@Z
class CRegion { public: ~CRegion(); void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
void* CRegion::ScalarDeletingDestructor(unsigned flags) {
    this->~CRegion();
    if (flags & 1) ::operator delete(this);
    return this;
}