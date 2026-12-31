// CRandomAppearanceMorph::TransferBinaryOut(CDataOutputStream& out) const -- write the morph: the three body parts' mesh lists, the three per-part texture-morph maps, the skeletal morphs, the general texture morphs and the max texture group id
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Leaf: ?TransferBinaryOut@CRandomAppearanceMorph@@QBEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086B6D0, length 308 bytes, `ret 4`.
// Callees: CDataOutputStream::WriteULONG 0x00993EA0, WriteLong 0x00993EB0, WriteBool 0x00993E30 (the skeletal morph's
// flag byte), GFWriteVectorMapMemDump<CTextureMorph, unsigned long, ...>(CDataOutputStream*, const CVectorMap&)
// 0x0086B210 (`__fastcall`).
// Layout (retail; Ego_r.pdb 76 bytes): BodyParts (CArray<CArray<CBodyPartMesh>>, data pointer +0x00, always 3 parts),
// BodyPartTextureMorphs (CArray<CVectorMap<unsigned long, CTextureMorph>>, data pointer +0x0c, 3 maps of 16 bytes),
// SkeletalMorphs (CVectorMap<long, CSkeletalMorph>, 16-byte entries) +0x18, GeneralTextureMorphs +0x28,
// MaxTextureGroupID +0x38. CBodyPartMesh: two longs + a texture-morph map (24 bytes); skeletal entry: key, two
// longs, a flag byte.
// Shape: fixed-count part loops (`< 3`, strength-reduced to byte offsets), size() loops with unsigned `jbe` guards
// and down-counted trip counts.
class CDataOutputStream { public:
public:
    void WriteEBOOL(bool);   // 0x00993E30
    void WriteSLONG(long);   // 0x00993EB0
    void WriteULONG(unsigned long);   // 0x00993EA0
};

#include "engine/CArray.h"

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_TRANSFERBINARYOUT_ONE
#include "engine/CRandomAppearanceMorph.h"

template <class V, class K, class C>
void __fastcall GFWriteVectorMapMemDump(CDataOutputStream& stream, const CVectorMap<K, V, C>& map);   // 0x0086B210

void CRandomAppearanceMorph::TransferBinaryOut(CDataOutputStream& out) const
{
    out.WriteULONG(3);
    for (unsigned long part = 0; part < 3; ++part) {
        const CArray<CBodyPartMesh>& meshes = BodyParts[part];
        unsigned long count = meshes.size();
        out.WriteULONG(count);
        for (unsigned long i = 0; i < count; ++i) {
            const CBodyPartMesh& mesh = meshes[i];
            out.WriteSLONG(mesh.MeshIndex);
            out.WriteSLONG(mesh.Priority);
            GFWriteVectorMapMemDump(out, mesh.TextureMorphs);
        }
    }
    for (unsigned long part = 0; part < 3; ++part)
        GFWriteVectorMapMemDump(out, BodyPartTextureMorphs[part]);
    unsigned long count = SkeletalMorphs.size();
    out.WriteULONG(count);
    for (unsigned long i = 0; i < count; ++i) {
        out.WriteSLONG(SkeletalMorphs[i].first);
        const CSkeletalMorph& morph = SkeletalMorphs[i].second;
        out.WriteSLONG(morph.GroupID);
        out.WriteSLONG(reinterpret_cast<const long&>(morph.Name));
        out.WriteEBOOL(morph.AllowVariation);
    }
    GFWriteVectorMapMemDump(out, GeneralTextureMorphs);
    out.WriteULONG(MaxTextureGroupID);
}