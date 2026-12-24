// CTCObjectAugmentations::AttachAugmentationParticles -- construct periodic and attack attachment sets.
// Inline-budget: T60 plus guarded original find and periodic-vector destructor call boundaries; all bodies remain visible. measured T55..T58 DIFFER, T59 / T60 / T61 match the leaf, T62 / T64 DIFFER; T60 (NF344, 2026-11-24) is the smallest that also gives the leaf-called __uninitialized_copy copies retail's bodies (0x007696E0, 0x007698C0; NF340 /d2inl audit).
// Retail: 007677e0,1467 bytes plus five padding bytes in the assigned extent.
// Leaf: ?AttachAugmentationParticles@CTCObjectAugmentations@@AAEXXZ
// Flags: /d2inlT60
#define FABLE_RETAIL_COMBATRING_ASSIGN_PASS27
#define FABLE_RETAIL_AUGMENTATION_PARTICLES
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAUGMENTATIONDEF_SIZE_BODY   // GetSubDef<CAugmentationDef> pick-any copy = size-mode owner 0x0042B248 (scaffolding, not retail)
#define FABLE_RETAIL_CAUGMENTATIONDEF_STATGETTYPENAME   // the inline class-name body the home expands
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#include "engine/CThing.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CMainGameComponent.h"
template <> void std::vector<ParticleAndEndPoints, std::allocator<ParticleAndEndPoints> >::_M_insert_overflow(ParticleAndEndPoints *, ParticleAndEndPoints const &, std::__false_type const &, unsigned int, bool);   // 0x0076B850
// Fidelity: scaffolding, not retail: the range destroys of the two attachment tables 0x0076BD70 / 0x0076BDD0 with ~vector written out. The
//   budget flag of this row (/d2inlT60) would call ~vector there, retail's bodies expand it; the leaf only calls them.
extern template void __fastcall std::__destroy_aux(std::vector<AttackParticleAndEndPoints>*, std::vector<AttackParticleAndEndPoints>*, const std::__false_type&);
// Fidelity: scaffolding, not retail. An ordinary overload with the text of the shared header's __destroy_aux template, internal to this
//   file: _M_clear and _M_insert_overflow expand it as they expand the template (their copies stay as they were), and no pick-any copy of
//   the template instance is left beside its home 0x0076BD70 (83 bytes there, 35 in this /d2inlT60 file). `extern template` for the
//   instance changes the copy of 0x0076C470; `extern template` for the two _M_insert_overflow changes the row itself.
namespace std {
static inline void __fastcall __destroy_aux(vector<ParticleAndEndPoints>* first, vector<ParticleAndEndPoints>* last, const __false_type&)
{
    for (; first != last; ++first)
        _Destroy(first);
}
}
void CTCObjectAugmentations::AttachAugmentationParticles()
{
 ClearAllParticleEffects();
 if(!GetParentThing().IsInLimbo()&&!GetParentThing().HasTC((ETCInterfaceType)0x77)){
  typedef std::map<EObjectAugmentationType,CObjectAugmentationParticleSet> ParticleMap;
  ParticleMap::const_iterator findit=PDef->AugmentationParticles.find((EObjectAugmentationType)12);
  bool exists_lightning_and_flame_combo=findit!=PDef->AugmentationParticles.end()&&HasCombinationOfAugmentations((EObjectAugmentationType)12);
  ParticleMap::const_iterator it,endit;
  for(it=PDef->AugmentationParticles.begin(),endit=PDef->AugmentationParticles.end();it!=endit;++it){
   if(HasAugmentationOfType((*it).first)){
    long num=(*it).second.StartPoint.size();
    std::vector<ParticleAndEndPoints> peps;
    std::vector<AttackParticleAndEndPoints> apeps;
    for(long i=0;i<num;++i){
     if((*it).second.ParticleEffect>0){
      ParticleAndEndPoints pep;
      pep.PeriodicFrames=(long)((*it).second.PeriodSecs*CMainGameComponent::GetConstantFPS());
      pep.ParticleEffectID=(*it).second.ParticleEffect;
      pep.ParticleEffectIDToBlendTo=(*it).second.ParticleEffectToBlendTo;
      pep.StartPoint=(*it).second.StartPoint[i];
      pep.EndPoint=(*it).second.EndPoint[i];
      peps.push_back(pep);
     }
     if((*it).second.AttackParticleEffect>0&&(!exists_lightning_and_flame_combo||(*it).first==(EObjectAugmentationType)12)){
      AttackParticleAndEndPoints apep;
      apep.ParticleEffect=0;
      apep.ParticleEffectID=(*it).second.AttackParticleEffect;
      apep.ParticleEffectIDToBlendTo=(*it).second.AttackParticleEffectToBlendTo;
      apep.StartPoint=(*it).second.StartPoint[i];
      apep.EndPoint=(*it).second.EndPoint[i];
      apeps.push_back(apep);
     }
    }
    ParticleEffects.push_back(peps);
    AttackParticleEffects.push_back(apeps);
   }
   if(exists_lightning_and_flame_combo&&(*it).first==(EObjectAugmentationType)12){
    long num=(*it).second.StartPoint.size();
    std::vector<AttackParticleAndEndPoints> apeps;
    for(long i=0;i<num;++i){
     AttackParticleAndEndPoints apep;
     apep.ParticleEffect=0;
     apep.ParticleEffectID=(*it).second.AttackParticleEffect;
     apep.ParticleEffectIDToBlendTo=(*it).second.AttackParticleEffectToBlendTo;
     apep.StartPoint=(*it).second.StartPoint[i];
     apep.EndPoint=(*it).second.EndPoint[i];
     apeps.push_back(apep);
    }
    AttackParticleEffects.push_back(apeps);
   }
  }
 }
}
