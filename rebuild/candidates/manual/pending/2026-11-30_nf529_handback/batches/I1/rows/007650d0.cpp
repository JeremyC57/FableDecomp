// NShape::CTrack::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over NShape::CShape::~CShape, this copy from one translation unit
// Leaf: ??_GCTrack@NShape@@UAEPAXI@Z
// Naming (NF529, 2026-11-30; NF523 SELF_TARGET_VERDICTS row_self_wrong; ruling R524-3, NF522 0x00BDE860 form): RTTI (0x0126A288 .?AVCTrack@NShape@@, base
//   NShape::CShape@0, ghidra_out/rtti_bases.tsv) and the PDBs (Ego_d carved names ??_GCTrack@NShape@@UAEPAXI@Z; FableWin.pdb ??_ECTrack@NShape@@UAEPAXI@Z) put the class in namespace NShape. No engine header models
//   NShape::CTrack or its base NShape::CShape (engine/NShape.h has only the free functions), so the row-local models move: the
//   base stand-in CBase_00764f70 becomes NShape::CShape, and its `virtual void v00()` slot placeholder becomes the public virtual destructor
//   0x00764F70 (FableWin.pdb ??1CShape@NShape@@UAE@XZ (0x025D8400; public virtual) and ??_GCShape@NShape@@UAEPAXI@Z; Ego_r.pdb ??_ECShape@NShape@@UAEPAXI@Z; RTTI slot 0 of the base vftable 0x0126A208 is its deleting destructor). Same vfptr, same size and offsets (4 bytes, one
//   slot); slot 0 of the emitted ??_7CTrack@NShape@@6B@ is now ??_ECTrack@NShape@@UAEPAXI@Z. Was self ??_GCTrack@@UAEPAXI@Z, base dtor CBase_00764f70.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007650D0, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CTrack::`vftable' ; call CBase_00764f70::~CBase_00764f70 ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor for an empty inline `virtual ~CTrack() {}`: installs this
// class's vtable (0x0126A288, rtti-vtables.tsv), runs the base destructor @ 0x00764F70 (its
// manifest label is kept only when unique) and frees the object when bit 0 of the flag is set
// (operator delete @ 0x00BFE9BC, landed-trusted). Re-emitted per translation unit; this file is the
// copy at this address. One of 9 bodies of this shape.
namespace NShape {
class CShape {
public:
    virtual ~CShape();        // 0x00764F70
};

class CTrack : public CShape {
public:
    virtual ~CTrack() { }
};
}

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
void* MakeOne()
{
    return new NShape::CTrack;
}
