// CCoda3DSource::CCoda3DSource() -- base CIcicleData() then this class's vtable
// Leaf: ??0CCoda3DSource@@QAE@XZ
// Cleanup: the token respell names this row's local class model CCoda3DSource, which has a shared header (engine/CCoda3DSource.h);
//   owner decision b8b2bf130d 'allow, mark for cleanup', listed in LOCAL_MODEL_CLEANUP.tsv. Port onto the shared header later.
// Name fix (PB1, kit PB1_TOKRESP_2): self respelt by token rename from ??0C3DAnimationUtil@@QAE@XZ to ??0CCoda3DSource@@QAE@XZ, the
//   spelling the landed caller 0x00C3DFD0 binds here. ??0C3DAnimationUtil@@QAE@XZ is proven at 0x00C3F660 / 0x00C3F7B0 (agree_pdb), so here
//   it is a propagated label; the caller-bound CCoda3DSource is the GameCODA SDK class of this run (no PDB set): the cheaper edit takes it.
//   Rename-only: the object is bit-identical apart from the symbol name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D970, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CIcicleData::CIcicleData ; mov dword ptr [esi],offset CCoda3DSource::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00C42D60 runs, then the compiler stores this class's vtable (0x012B5AB0
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
struct CIcicleData {
    virtual void v00();
    CIcicleData();                           // 0x00C42D60
};

struct CCoda3DSource : CIcicleData {
    virtual void v00();                    // this class has its own vtable
    CCoda3DSource();
};

CCoda3DSource::CCoda3DSource()
    : CIcicleData()
{
}
