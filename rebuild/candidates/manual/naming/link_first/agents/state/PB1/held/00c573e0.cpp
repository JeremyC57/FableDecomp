// CGroupB_00c3ee10::CGroupB_00c3ee10() -- base CNavigationLayer() then this class's vtable
// Leaf: ??0CGroupB_00c3ee10@@QAE@XZ
// Name fix (PB1, kit PB1_TOKRESP_2): self respelt by token rename from ??0C3DAnimationUtil@@QAE@XZ to ??0CGroupB_00c3ee10@@QAE@XZ, the
//   spelling the landed caller 0x00C3EE10 binds here. ??0C3DAnimationUtil@@QAE@XZ is proven at 0x00C3F660 / 0x00C3F7B0 (agree_pdb), so here
//   it is a propagated label; no PDB or map name for this address: the cheaper edit takes the caller-bound spelling. Rename-only: the object
//   is bit-identical apart from the symbol name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C573E0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CNavigationLayer::CNavigationLayer ; mov dword ptr [esi],offset CGroupB_00c3ee10::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00C57780 runs, then the compiler stores this class's vtable (0x012B8E20
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
namespace N_00c57780 { struct CNavigationLayer {
    virtual void v00();
    CNavigationLayer();                           // 0x00C57780
}; } using N_00c57780::CNavigationLayer;

struct CGroupB_00c3ee10 : CNavigationLayer {
    virtual void v00();                    // this class has its own vtable
    CGroupB_00c3ee10();
};

CGroupB_00c3ee10::CGroupB_00c3ee10()
    : CNavigationLayer()
{
}