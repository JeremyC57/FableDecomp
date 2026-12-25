#ifndef FABLE_ENGINE_NGRAPHICAPPEARANCE_CMESHINFO_H
#define FABLE_ENGINE_NGRAPHICAPPEARANCE_CMESHINFO_H
#include "rebuild_abi.h"
// Original complete public12-byte mesh entry, both PDBs and native helper iterator stride12.
#ifdef FABLE_RETAIL_CMESHINFO_CTOR
// Opt-in (row 0x00727C20 CTCRandomAppearanceMorph::GetMeshesUsed): FableWin.pdb ??0CMeshInfo@NGraphicAppearance@@QAE@JM_N@Z, inline in retail.
// No default constructor is added: a user of this opt-in builds the entry with its three values. No layout change.
namespace NGraphicAppearance { class CMeshInfo { public: long Index;float SizeX;unsigned char PrimaryMesh:1;
 CMeshInfo(long index,float size_x,bool primary_mesh):Index(index),SizeX(size_x) { PrimaryMesh=primary_mesh; } }; }
#else
namespace NGraphicAppearance { class CMeshInfo { public: long Index;float SizeX;unsigned char PrimaryMesh:1; }; }
#endif
FABLE_STATIC_ASSERT(sizeof(NGraphicAppearance::CMeshInfo)==12);
#ifdef FABLE_RETAIL_CLOTHING_MESH_LOOKUP_PASS33
#include "engine/CEngineTextureMorph.h"
class CIsMeshInfoWithIndex {
public:
    explicit CIsMeshInfoWithIndex(long index) : Index(index) {}
    bool operator()(const NGraphicAppearance::CMeshInfo& mesh) const { return mesh.Index == Index; }
private:
    long Index;
};

class CIsMeshAndMorphInfoWithIndex {
public:
    explicit CIsMeshAndMorphInfoWithIndex(long index) : Index(index) {}
    bool operator()(const std::pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>& mesh) const {
        return mesh.first.Index == Index;
    }
private:
    long Index;
};
#endif
// Original global comparator classes, both PDBs; the real sort COMDATs call them.
class CSortPrimaryMeshesFirst { public: bool operator()(const NGraphicAppearance::CMeshInfo& lhs,const NGraphicAppearance::CMeshInfo& rhs) { return lhs.PrimaryMesh; } };
class CSortPrimaryMeshesLast { public: bool operator()(const NGraphicAppearance::CMeshInfo& lhs,const NGraphicAppearance::CMeshInfo& rhs) { return !lhs.PrimaryMesh; } };
#endif
