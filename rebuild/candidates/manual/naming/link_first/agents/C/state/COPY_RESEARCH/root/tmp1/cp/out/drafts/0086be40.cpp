// CRandomAppearanceMorph::GetRandomBodyParts(unsigned long& seed, CMorphSet& morph_set, bool ignore_head) const -- pick a random texture group, then for each of the three body-part types with meshes pick a random mesh and its random texture morphs (the mesh's own and the type's), and add the set to the morph set (the head is skipped when ignore_head)
// Leaf: ?GetRandomBodyParts@CRandomAppearanceMorph@@IBEXAAKAAVCMorphSet@1@_N@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086BE40, 294 bytes, thiscall, `ret 0Ch`.
// Identity: Ego_r.pdb / FableWin.pdb (protected const); Ego_d.pdb random_appearance_morph.obj record (locals seed, morph_set, ignore_head;
//   texture_group_id; cbody_part_type; mesh_texture_set; body_part, body_part_index -- spelled here in the same scopes).
// Callees: GFRandom (engine/GFRandom.h inline, GFROR13 0x00497890), CRandomAppearanceMorph::GetRandomTextureMorphs 0x0086B810 (same TU,
//   body below), vector<CMorphSet::CMeshTextureSet>::push_back 0x0086E7C0, free 0x00BFEA14 (the set's TextureMorphs destructor).
// Shape (e01): the empty test is `!BodyParts[cbody_part_type].empty()`; retail loads the element's begin / end BEFORE mesh_texture_set's
//   zero stores (0x0086BE87..0x0086BE9A) only when c2 sees that no callee keeps the set's address: the same-TU body of
//   GetRandomTextureMorphs (defined after the row, Ego_d's object order) and visible STLport push_back / _M_insert_overflow bodies.
// Inline-budget: FABLE_FORCEINLINE vector<CMeshTextureSet>::_M_insert_overflow -- retail's push_back<CMeshTextureSet> 0x0086E7C0 has the growth
//   expanded in it and is itself called at the end of the loop; with plain inline push_back is expanded here and the function has 485 v 294 bytes.
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE (the _vector.c bodies visible, noinline) stays for the other element: GetRandomTextureMorphs
//   0x0086B810 calls vector<CMorphSetTextureMorph>::_M_insert_overflow 0x0086CA20, without it that function has 364 v 230 bytes. No /d2inlT: the
//   former /d2inlT49 kept the copy loops of 0x0086B2A0 and 0x0086CA20 as calls, retail expands them.
//   FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: __uninitialized_copy<CMeshTextureSet> 0x0086D4A0 is __fastcall.
// NF98 (round 8, q11251, one definition): the same-TU GetRandomTextureMorphs body moved unchanged into engine/CRandomAppearanceMorph.h
//   (FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_GETRANDOMTEXTUREMORPHS_BODY, inline __declspec(noinline): retail calls it out of line); this TU still
//   sees the body, now emitted as a pick-any COMDAT like row 0x0086B810's (its owner), so the PDB spelling has one definition.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE

#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_TEXTUREMORPH_CTOR
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_GETRANDOMTEXTUREMORPHS_BODY
#include "engine/CRandomAppearanceMorph.h"
#include "engine/GFRandom.h"
typedef CRandomAppearanceMorph::CMorphSet::CMeshTextureSet TMeshTextureSet;
template<> FABLE_FORCEINLINE void std::vector<TMeshTextureSet>::_M_insert_overflow(TMeshTextureSet* __position,const TMeshTextureSet& __x,const __false_type&,size_type __fill_len,bool __atend) {
    const size_type __old_size=size();
    const size_type __len=__old_size+(std::max)(__old_size,__fill_len);
    TMeshTextureSet* __new_start=this->_M_end_of_storage.allocate(__len);
    TMeshTextureSet* __new_finish=__new_start;
    __new_finish=__uninitialized_copy(this->_M_start,__position,__new_start,__false_type());
    if(__fill_len==1) {_Construct(__new_finish,__x);++__new_finish;}
    else __new_finish=__uninitialized_fill_n(__new_finish,__fill_len,__x,__false_type());
    if(!__atend) __new_finish=__uninitialized_copy(__position,this->_M_finish,__new_finish,__false_type());
    _M_clear();_M_set(__new_start,__new_finish,__new_start+__len);
}
void CRandomAppearanceMorph::GetRandomBodyParts(unsigned long& seed,CMorphSet& morph_set,bool ignore_head) const
{
 unsigned long texture_group_id=0;
 if(MaxTextureGroupID)
  texture_group_id=GFRandom(MaxTextureGroupID,&seed)+1;
 for(long cbody_part_type=0;cbody_part_type!=3;++cbody_part_type) {
  CMorphSet::CMeshTextureSet mesh_texture_set;
  if(!BodyParts[cbody_part_type].empty()) {
   long body_part_index=GFRandom(BodyParts[cbody_part_type].size(),&seed);
   const CBodyPartMesh& body_part=BodyParts[cbody_part_type][body_part_index];
   mesh_texture_set.MeshIndex=body_part.MeshIndex;
   GetRandomTextureMorphs(seed,texture_group_id,body_part.TextureMorphs,mesh_texture_set.TextureMorphs);
   GetRandomTextureMorphs(seed,texture_group_id,BodyPartTextureMorphs[cbody_part_type],mesh_texture_set.TextureMorphs);
   if(!(ignore_head && cbody_part_type==0))
    morph_set.BodyParts.push_back(mesh_texture_set);
  }
 }
}
