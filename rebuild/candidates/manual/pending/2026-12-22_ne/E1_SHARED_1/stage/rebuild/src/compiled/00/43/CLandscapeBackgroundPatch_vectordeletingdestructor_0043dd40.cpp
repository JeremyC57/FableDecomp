// Leaf: ?ScalarDeletingDestructor_0043dd40@@YIPAXPAXHI@Z
// Name: generated, link-only. Nothing in Fable.exe refers to this deleting destructor, and the PDB objects of its neighbours give only candidates.
//   It calls ~CWideString on this: the class itself and every class whose first member is a CWideString compile alike, so the class stays open.
class CWideString { public:
    ~CWideString();   // 0x0099B510 (Ego_r.pdb ??1CWideString@@QAE@XZ)
};

void* __fastcall ScalarDeletingDestructor_0043dd40(void* self, int edx_dummy, unsigned int flags)
{
    (void)edx_dummy;
    ((CWideString*)self)->CWideString::~CWideString();
    if (flags & 1)
        operator delete(self);
    return self;
}