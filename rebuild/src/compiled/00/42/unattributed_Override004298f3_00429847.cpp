// Leaf: ?Override_004298f3@CMulti_004298f3@@WBI@AEXXZ
// [thunk] CMulti_004298f3::Override_004298f3 `adjustor{24}' -- second-base override entry: this -= 24, jump to CMulti_004298f3::Override_004298f3 @ 0x004298F3
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00429847, oracle length 8 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub ecx,24 ; jmp CMulti_004298f3::Override_004298f3
// Compiler-generated adjustor thunk: CMulti_004298f3 inherits two polymorphic bases that both declare the
// virtual; the override sits in the primary vtable and the SECOND base's vtable (at +24) gets this thunk; calls through that base's vtable arrive with `this` pointing at
// the base subobject, so the thunk rebases `this` and tail-jumps to the real override
// @ 0x004298F3 (named from the manifest when its label is unique). The override itself is a
// separate catalog row; the empty body here only makes the thunk exist. One of 18 bodies.
// Both bases declare the virtual: the override lands directly in the primary (first-base) vtable
// and the second base's vtable gets this adjustor thunk.
struct CFirstBase {
    virtual void Override_004298f3();
    unsigned char _body[0x14];           // the second base sits at +0x18
};

struct CSecondBase {
    virtual void Override_004298f3();
};

struct CMulti_004298f3 : CFirstBase, CSecondBase {
    virtual void Override_004298f3();
};

void CMulti_004298f3::Override_004298f3()
{
}

// The vtables (and with them the adjustor thunk) are emitted in a translation unit that
// constructs the object; this helper is that construction, nothing more. The lander grades the
// largest symbol carrying the method name: the 8-byte thunk, not the 1-byte empty override.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CMulti_004298f3;
}
}