// CTCObjectAugmentations::AttachAugmentationParticles -- construct periodic and attack attachment sets.
// Inline-budget: T60 plus guarded original find and periodic-vector destructor call boundaries; all bodies remain visible. measured T55..T58 DIFFER, T59 / T60 / T61 match the leaf, T62 / T64 DIFFER; T60 (NF344, 2026-11-24) is the smallest that also gives the leaf-called __uninitialized_copy copies retail's bodies (0x007696E0, 0x007698C0; NF340 /d2inl audit).
// Retail: 007677e0,1467 bytes plus five padding bytes in the assigned extent.
// Leaf: ?AttachAugmentationParticles@CTCObjectAugmentations@@AAEXXZ
// Flags: /d2inlT60 /Gr
// Inline-budget: FABLE_FORCEINLINE -- __uninitialized_copy and __uninitialized_fill_n for the two tables of rows: Fable.exe expands them in _M_insert_overflow 0x0076C470 / 0x0076C590, this file's /d2inlT60
//   would call them; inline_depth(0) -- round the copy of the tail there, which Fable.exe calls (0x0076A930 at 0x0076C549, 0x0076A990 at 0x0076C669). Each was measured: without it both copies differ.
// /Gr: __uninitialized_fill_n<ParticleAndEndPoints*> 0x00769810 takes its first two arguments in ecx / edx (0x0076B8F5..0x0076B901), as the other STLport helpers of this unit.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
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
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27   // 0x004292C0 as in Fable.exe
#include "engine/CThing.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CMainGameComponent.h"
namespace std {
typedef vector<ParticleAndEndPoints> CParticleRow;
typedef vector<AttackParticleAndEndPoints> CAttackParticleRow;
template<> void FABLE_FASTCALL __destroy_aux(CParticleRow* first, CParticleRow* last, const __false_type&);               // 0x0076BD70: called, no copy here
template<> void FABLE_FASTCALL __destroy_aux(CAttackParticleRow* first, CAttackParticleRow* last, const __false_type&);   // 0x0076BDD0: called, no copy here
template<> FABLE_FORCEINLINE CParticleRow* FABLE_FASTCALL __uninitialized_copy(CParticleRow* first, CParticleRow* last, CParticleRow* result, const __false_type&)
{
    CParticleRow* cur = result;
    for (; first != last; ++first, ++cur) _Construct(&*cur, *first);
    return cur;
}
template<> FABLE_FORCEINLINE CParticleRow* FABLE_FASTCALL __uninitialized_fill_n(CParticleRow* first, size_t n, const CParticleRow& x, const __false_type&)
{
    CParticleRow* cur = first;
    for (; n > 0; --n, ++cur) _Construct(&*cur, x);
    return cur;
}
template<> inline void vector<CParticleRow>::_M_insert_overflow(iterator position, const CParticleRow& x, const __false_type&, size_type fillLength, bool atEnd)   // 0x0076C470
{
    const size_type oldSize = size();
    const size_type newLength = oldSize + (max)(oldSize, fillLength);
    iterator newStart = this->_M_end_of_storage.allocate(newLength);
    iterator newFinish = __uninitialized_copy(this->_M_start, position, newStart, __false_type());
    if (fillLength == 1) { _Construct(newFinish, x); ++newFinish; }
    else newFinish = __uninitialized_fill_n(newFinish, fillLength, x, __false_type());
    if (!atEnd) {
        const __false_type& tag = __false_type();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        newFinish = __uninitialized_copy(position, this->_M_finish, newFinish, tag);   // 0x0076A930
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    _M_clear();
    _M_set(newStart, newFinish, newStart + newLength);
}
template<> FABLE_FORCEINLINE CAttackParticleRow* FABLE_FASTCALL __uninitialized_copy(CAttackParticleRow* first, CAttackParticleRow* last, CAttackParticleRow* result, const __false_type&)
{
    CAttackParticleRow* cur = result;
    for (; first != last; ++first, ++cur) _Construct(&*cur, *first);
    return cur;
}
template<> FABLE_FORCEINLINE CAttackParticleRow* FABLE_FASTCALL __uninitialized_fill_n(CAttackParticleRow* first, size_t n, const CAttackParticleRow& x, const __false_type&)
{
    CAttackParticleRow* cur = first;
    for (; n > 0; --n, ++cur) _Construct(&*cur, x);
    return cur;
}
template<> inline void vector<CAttackParticleRow>::_M_insert_overflow(iterator position, const CAttackParticleRow& x, const __false_type&, size_type fillLength, bool atEnd)   // 0x0076C590
{
    const size_type oldSize = size();
    const size_type newLength = oldSize + (max)(oldSize, fillLength);
    iterator newStart = this->_M_end_of_storage.allocate(newLength);
    iterator newFinish = __uninitialized_copy(this->_M_start, position, newStart, __false_type());
    if (fillLength == 1) { _Construct(newFinish, x); ++newFinish; }
    else newFinish = __uninitialized_fill_n(newFinish, fillLength, x, __false_type());
    if (!atEnd) {
        const __false_type& tag = __false_type();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        newFinish = __uninitialized_copy(position, this->_M_finish, newFinish, tag);   // 0x0076A990
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    _M_clear();
    _M_set(newStart, newFinish, newStart + newLength);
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
