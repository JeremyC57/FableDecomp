#pragma optimize("s",on)
// Leaf: ?ScalarDeletingDestructor_004509f8@@YIPAXPAXHI@Z
// Name: generated, link-only. Nothing in Fable.exe refers to this deleting destructor, and the PDB objects of its neighbours give only candidates.
//   It calls ~CCharString on this: the class itself and every class whose first member is a CCharString compile alike, so the class stays open.
class CCharString { public:
    ~CCharString();   // 0x0099EAE0 (Ego_r.pdb ??1CCharString@@QAE@XZ)
};

void* __fastcall ScalarDeletingDestructor_004509f8(void* self, int edx, unsigned int flags)
{
    (void)edx;
    ((CCharString*)self)->CCharString::~CCharString();
    if (flags & 1) {
        operator delete(self);
    }
    return self;
}