// NShape::CTrack::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over NShape::CShape::~CShape, this copy from one translation unit
// Leaf: ??_GCTrack@NShape@@UAEPAXI@Z
// Name (NF532, 2026-11-30; NF529-2, F529-7; NF523 SELF_TARGET_VERDICTS row_self_wrong): RTTI (0x0126A288 .?AVCTrack@NShape@@, base NShape::CShape@0,
//   ghidra_out/rtti_bases.tsv) and the PDBs (Ego_d carved names ??_GCTrack@NShape@@UAEPAXI@Z; FableWin.pdb ??_ECTrack@NShape@@UAEPAXI@Z) put the class in
//   namespace NShape. The base NShape::CShape is the shared engine/NShape_CClosedShapeBase.h class (its `virtual ~CShape();` 0x00764F70, FableWin.pdb
//   ??1CShape@NShape@@UAE@XZ); no header defines NShape::CTrack, so only CTrack is modelled here, with the overrides retail's vftable 0x0126A288
//   holds (rtti-vtables-full.tsv): slot 0 ??_E (this row), slot 1 GetType 0x007650C0, slot 3 EditorDrawPreparePrimitivesForRendering 0x00761620,
//   slot 4 IsPosInShape 0x00761740; slots 2 (OnSerialise 0x00761C00) and 5 (UpdateSubdivisions 0x00764F60) hold the base's bodies (inherited).
//   Members TrackTraverser +0x20 / TrackLength +0x24 (0x28 bytes, the `new` in 0x007624E0; Ego_r.pdb). Was self ??_GCTrack@@UAEPAXI@Z over the
//   stand-in base CBase_00764f70.
// Unit (NF534 item 0, 2026-11-30; NF532-4): the harness no longer constructs a CTrack, so this object defines no pick-any
//   ??0CTrack@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@... (bound to 0x00761F40, whose landed row defines another spelling); the vftable
//   (slots 0-5 as retail 0x0126A288) and this deleting destructor come from the inline destructor alone. Lands with 0x00764F70.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007650D0, oracle length 36 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CTrack::`vftable' ; call CShape::~CShape ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor for an empty inline `virtual ~CTrack() {}`: installs this class's vtable (0x0126A288), runs the base
// destructor @ 0x00764F70 and frees the object when bit 0 of the flag is set (operator delete @ 0x00BFE9BC). Re-emitted per translation unit;
// this file is the copy at this address.
#include "engine/NShape_CClosedShapeBase.h"

namespace NShape {
class CTrack : public CShape {                                       // vtable 0x0126A288, 0x28 bytes
public:
    virtual ~CTrack() { }
    virtual EShape GetType() const;                                                     // 0x007650C0
    virtual void EditorDrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&, const CWorldMap&, const C3DVector&, const CRGBColour&);   // 0x00761620
    virtual bool IsPosInShape(const C3DVector&) const;                                  // 0x00761740
    long  TrackTraverser;                                                               // +0x20
    float TrackLength;                                                                  // +0x24
};
}

namespace {
// Fidelity: scaffolding, not retail: VC7.1 emits a class's vtable (and the deleting destructor its slot 0 references) in every
// translation unit that runs the inline destructor; this helper is that destruction (a qualified, non-virtual call), never called.
// No constructor is declared here: the retail constructor is out of line at 0x00761F40 (208 bytes; reloc_bindings binds the PDB
// spelling there through 0x007624E0), so this TU must not define a copy of it (NF534 item 0, coordinator NF532-4 hold; was
// `new NShape::CTrack(owner, points)` over an inline ctor).
void DestroyTrack(NShape::CTrack* track)
{
    track->NShape::CTrack::~CTrack();
}
}
