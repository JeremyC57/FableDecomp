// `vector destructor iterator'(void* ptr, unsigned int size, int count, void (__thiscall* dtor)(void*)) -- compiler helper: destroy `count` array elements of `size` bytes, last to first
// Leaf: ??_I@YGXPAXIHP6EX0@Z@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00401400, 49 bytes. No direct callees (the element destructor is called through the pointer in ebp).
// Identity: ??_I, the helper VC7.1 emits itself (pick-any) in every object without /EHsc that destroys an array of class objects; the walk starts one past
//   the end and steps back before every call, `ret 10h`. It is the non-EH twin of the CRT's __ehvec_dtor. The compiler writes the body; the row only
//   gives it an array to destroy.
// Fidelity: scaffolding, not retail: the element class and the function that destroys the array.
namespace {
class CElement { public:
    ~CElement();
    int Value;
};
struct CArrayOwner { CElement Elements[4]; };
void DestroyArray(CArrayOwner* owner)
{
    owner->~CArrayOwner();
}
void (*const s_destroy)(CArrayOwner*) = DestroyArray;
}
