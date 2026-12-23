// CGameScriptInterfaceBase::CGameScriptInterfaceBase() -- base CBase() then this class's vtable
// Leaf: ??0CGameScriptInterfaceBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E7150, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClassNonCopyable::CBaseClassNonCopyable ; mov dword ptr [esi],offset CGameScriptInterfaceBase::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0099A2F0 runs, then the compiler stores this class's vtable (0x0126009C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();   // 0x0099A300
    CBaseClassNonCopyable();                           // 0x0099A2F0
};

class CGameScriptInterfaceBase : public CBaseClassNonCopyable { public:
    CGameScriptInterfaceBase();
};

inline CGameScriptInterfaceBase::CGameScriptInterfaceBase()
    : CBaseClassNonCopyable()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CGameScriptInterfaceBase(); }
#pragma inline_depth()
}
