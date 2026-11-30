// CEngineLocalDetailGeneratorDef::Copy(const CDefClassBase*) -- copy every member of another generator def: `*this = *(const CEngineLocalDetailGeneratorDef*)other;`
// Leaf: ?Copy@CEngineLocalDetailGeneratorDef@@UAEXPBVCDefClassBase@@@Z
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n6, R520-2 (ii): the vfptr comes from the engine header, not a row-local base model):
//   the base is the real CParentDefClassBase of engine/CParentDefClassBase.h (over engine/CDefClassBase.h, FABLE_RETAIL_DEF_CLASS_BASE;
//   RTTI .?AVCEngineLocalDetailGeneratorDef@@ : CParentDefClassBase, ghidra_out/rtti_bases.tsv). CEngineLocalDetailGeneratorDef has no
//   engine header, so the derived class stays row-local (DEBT): Copy (slot 19, the Ego_r.pdb / FableWin.pdb spelling) and Layers, the
//   Ego_r.pdb member vector<CEngineLocalDetailLayerDef> (struct_layouts_egor.tsv; retail +0x3c). The implicit operator= expands in place, as
//   in the landed 0x0046F4EB CSkyDef::Copy form: CParentDefClassBase::operator= 0x00431ED0, then the STLport vector operator= 0x004772A7
//   (landed row, FABLE_RETAIL_STLP_VECTOR_ASSIGN: declared out of line). Was a local CDefClassBase model with the vfptr and stand-in
//   callees ?Copy_00431ed0@CDefClassBase / ?Copy@MemberSub (NF520 B1, held by R520-2 (ii)).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "rebuild_abi.h"
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"

class CEngineLocalDetailLayerDef;

class CEngineLocalDetailGeneratorDef : public CParentDefClassBase {
public:
    virtual void Copy(const CDefClassBase* other);
    std::vector<CEngineLocalDetailLayerDef> Layers;                  // +0x3c
};

void CEngineLocalDetailGeneratorDef::Copy(const CDefClassBase* other)
{
    *this = *(const CEngineLocalDetailGeneratorDef*)other;
}
