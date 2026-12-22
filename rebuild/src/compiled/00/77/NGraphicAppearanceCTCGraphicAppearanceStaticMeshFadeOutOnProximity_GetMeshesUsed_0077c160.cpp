// NGraphicAppearance::CTCGraphicAppearanceStaticMeshFadeOutOnProximity::GetMeshesUsed(vector<CMeshInfo>& meshes) const -- add the appearance def's fade-out-when-close graphic (as the primary mesh) when it has one
// Leaf: ?GetMeshesUsed@CTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@UBEXAAV?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077C160, length 167 bytes (+ int3 padding). __fastcall, `ret 4`; `this` is the
//         CAGraphicAppearanceComponent subobject at +0x0C (ParentThing read as [ecx-8]).
//         Ego_r.pdb: `?GetMeshesUsed@CTCGraphicAppearanceStaticMeshFadeOutOnProximity@NGraphicAppearance@@UBEXAAV?$vector@...`.
// Callees: CDefClassBase::GetSubDef<CAppearanceDef>(CDefPointer<const T>*) const @ 0x0042B0A2,
//          vector<CMeshInfo>::_M_insert_overflow(pos, const T&, const __true_type&, size_type, bool) @ 0x007091A0,
//          the defs' virtual slot 1 (destroy on the last release).
// Shape: the owner's base def is copied by hand (`d = PBaseDef; out = 0; if (d) ++count;`: the out slot's zero store lands
//        between the load and its null test) and released right after GetSubDef; the CMeshInfo is filled member by member
//        (the PrimaryMesh bit set on the uninitialised byte) and pushed through the inline STLport push_back (placement
//        copy, else _M_insert_overflow with the tag in the dead argument slot); the appearance def's release needs no
//        null test after its flag was read.
// Layout: retail CThing PBaseDef.Object +0x70; retail CAppearanceDef (PDB -4): FadeOutWhenCloseGraphic.BankIndex +0x5C,
//         .RenderSizeX +0x64, HasFadeOutWhenCloseGraphic +0x6A; CMeshInfo {Index, SizeX, PrimaryMesh:1} (12 bytes).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAppearanceDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"

class CThing {
public:
    unsigned char _pad00[0x70];
    CDefPointer<const CThingBaseDef> PBaseDef;      // +0x70
    CDefPointer<const CThingBaseDef> GetPBaseDef() const { return PBaseDef; }
};

class CTCBase {
public:
    virtual void v00();
    CThing* ParentThing;                            // +0x04
    bool ToBeRemoved;                               // +0x08
    bool IsInGlobalUpdateTCs;                       // +0x09
};

namespace NGraphicAppearance {

class CAGraphicAppearanceComponent {
public:
    virtual void GetMeshesUsed(std::vector<CMeshInfo>& meshes) const;
};

class CTCGraphicAppearanceStaticMeshFadeOutOnProximity : public CTCBase, public CAGraphicAppearanceComponent {
public:
    void* PrimHandle;                               // +0x10 CPrimitive*
    virtual void GetMeshesUsed(std::vector<CMeshInfo>& meshes) const;
};

void CTCGraphicAppearanceStaticMeshFadeOutOnProximity::GetMeshesUsed(std::vector<CMeshInfo>& meshes) const
{
    CDefPointer<const CAppearanceDef> def;
    ParentThing->GetPBaseDef()->GetSubDef(&def);
    if (def->HasFadeOutWhenCloseGraphic) {
        CMeshInfo info;
        info.Index = def->FadeOutWhenCloseGraphic.BankIndex;
        info.SizeX = def->FadeOutWhenCloseGraphic.RenderSizeX;
        info.PrimaryMesh = true;
        meshes.push_back(info);
    }
}

}
