// Leaf: ??0CPhysicsDef@@QAE@XZ
// CPhysicsDef::CPhysicsDef() -- base CSubDefClassBase() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044C146, oracle length 18 bytes.
// Name fix (NF380): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI base list (ghidra_out/rtti_bases.tsv) and the FableWin (debug) caller agree; was CShoveHaPennyRegionDef, whose own ctor is 0x007D10F0).
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CSubDefClassBase::CSubDefClassBase ; mov dword ptr [esi],offset CPhysicsDef::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0044C0C0 runs, then the compiler stores this class's vtable (0x01231E34
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
class CSubDefClassBase { public:
    virtual void v00();
    CSubDefClassBase();                           // 0x0044C0C0
};

class CPhysicsDef : public CSubDefClassBase { public:
    virtual void v00();                    // this class has its own vtable
    CPhysicsDef();
};

inline CPhysicsDef::CPhysicsDef()
    : CSubDefClassBase()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CPhysicsDef(); }
#pragma inline_depth()
}
