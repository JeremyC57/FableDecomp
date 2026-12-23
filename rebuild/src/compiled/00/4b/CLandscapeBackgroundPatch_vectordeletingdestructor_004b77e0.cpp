// Leaf: ?ScalarDeletingDestructor_004b77e0@@YIPAXPAXHI@Z
// Name: generated, link-only. Nothing in Fable.exe refers to this deleting destructor, and the PDB objects of its neighbours give only candidates.
//   It calls ~CCharString on this: the class itself and every class whose first member is a CCharString compile alike, so the class stays open.
class CCharString { public:
    ~CCharString();   // 0x0099EAE0 (Ego_r.pdb ??1CCharString@@QAE@XZ)
};
void operator delete(void*);

void* __fastcall ScalarDeletingDestructor_004b77e0(void* self, int edx_unused, unsigned int flags)
{
    ((CCharString*)self)->CCharString::~CCharString();
    if (flags & 1)
        operator delete(self);
    return self;
}