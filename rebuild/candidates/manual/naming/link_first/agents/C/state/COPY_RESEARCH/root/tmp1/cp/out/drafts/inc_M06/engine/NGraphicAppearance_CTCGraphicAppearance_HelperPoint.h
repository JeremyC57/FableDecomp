#ifndef FABLE_ENGINE_CTCGRAPHICAPPEARANCE_HELPERPOINT_BODY_H
#define FABLE_ENGINE_CTCGRAPHICAPPEARANCE_HELPERPOINT_BODY_H
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
namespace NGraphicAppearance {
inline void CTCGraphicAppearance::GetAllMeshes(std::vector<CMeshInfo>& meshes) const
{
    meshes.reserve(4);
    for (std::list<CAGraphicAppearanceComponent*>::const_iterator it = Components.begin(); it != Components.end(); ++it)
        (*it)->GetMeshesUsed(meshes);
}
inline bool CTCGraphicAppearance::IsResourcesLoadedForMesh(const CMeshInfo& mesh, bool begin_loading) const
{
    const C3DMeshInfo* mesh_info = PMeshBank->PeekMeshInfo(mesh.Index);
    bool loaded = mesh_info->IsLoaded();
    if (!loaded && begin_loading)
        mesh_info->BeginLoading((unsigned long)-1, false, false);
    return loaded;
}
}
#include "engine/CThing.h"
#ifndef FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#endif
#include "engine/CTCAnimationComplex.h"
#include "engine/C3DAnimationInterpolator.h"
#include "engine/C3DMeshObject.h"
#include "engine/CWorld.h"
#include "stlport/fable_algorithm.h"
namespace { C3DVector FABLE_FASTCALL GetRenderPositionForThing(const CThing&,float); }
// Original complete ordinary definition, donor01D0C5D0 and native004C0560..004C08B3.
// Diagnostic-only debug reporting is absent in retail; GetAnims still executes.
// The body of the landed owner 0x004C0560 in view of its callers 0x004C1060 / 0x004C10E0 (declared only, both rows differ): inline, so that the
// unit writes a pick-any copy with the owner's bytes and no second strong definition. VC7.1 calls it by itself. The includer sets the
// owner's switches.
inline bool NGraphicAppearance::CTCGraphicAppearance::GetHelperPoint(const CCharString& name,long n,unsigned long flags,C3DVector& point,float interpolate)const {
 bool reduced_lod=false;
 bool force_accurate=true;
 if(flags&1)force_accurate=false;
 bool ignore_animation=false;
 if(flags&4)ignore_animation=true;
 if(!force_accurate&&IsToReduceLODForDummiesAndHelpers()) {
  const CTCAnimationComplex* ptc_anim;
  if(GetParentThing().PeekTC(&ptc_anim)) {
   if(ptc_anim->PeekAnimation().AnimsCanBeIgnored())reduced_lod=true;
  }
 }
 std::vector<CMeshInfo> meshes_used;
 GetAllMeshes(meshes_used);
 if(flags&8)std::sort(meshes_used.begin(),meshes_used.end(),CSortPrimaryMeshesFirst());
 else if(flags&16)std::sort(meshes_used.begin(),meshes_used.end(),CSortPrimaryMeshesLast());
 std::vector<CMeshInfo>::iterator it=meshes_used.begin();
 while(it!=meshes_used.end()) {
  CMeshInfo& mesh_info=*it;
  if(mesh_info.Index!=0) {
   bool start_loading=(flags&2)==0;
   bool return_if_not_loaded=!start_loading||(flags&32)!=0;
   if(!IsResourcesLoadedForMesh(mesh_info,start_loading)&&return_if_not_loaded)return false;
   C3DMeshObject object;
   GetMeshObject(mesh_info,interpolate,object);
   if(object.HasHelperPoint(name)) {
    if(n>=object.GetNoHelperPoints(name))return false;
    if(object.IsAnimated()&&!ignore_animation) {
     if(reduced_lod)point=GetRenderPositionForThing(GetParentThing(),1.0f);
     else {
      C3DAnimationInterpolator anims;
      GetAnims(anims);
      C3DAnimationManager* anim_manager=PeekWorld().GetAnimationManager();
      point=object.GetHelperPointPositionAnimated(name,n,anims.StartState,anims.EndState,interpolate,*anim_manager);
     }
    }else point=object.GetHelperPointPositionStatic(name,n);
    return true;
   }
  }
  ++it;
 }
 return false;
}
#endif
