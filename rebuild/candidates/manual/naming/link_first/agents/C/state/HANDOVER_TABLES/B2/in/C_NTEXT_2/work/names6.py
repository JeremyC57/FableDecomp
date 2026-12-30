# descriptive lines of C_NTEXT_2: own names that stand in none of the three PDB files (pdbraw.py)
_N='; in none of the three PDB files (raw search)'
_T={
'0059330e':('_list.h list::_M_create_node','pair<CCharString, CCharString>'),
'0059332f':('_list.h list::_M_create_node','pair<CComponent*, CComponent*> of NUISystem'),
'005ba23a':('_algobase.c __find_if','NGraphicAppearance::CMeshInfo* with CIsMeshInfoWithIndex'),
'005ba2a3':('_algobase.c __find_if','pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>* with CIsMeshAndMorphInfoWithIndex'),
'005bc29e':('_construct.h __destroy_aux','pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>'),
'005bbdcc':('_construct.h __destroy_aux','vector<pair<long, long> >'),
'005f7d85':('_heap.c __push_heap','pair<long, EHeroAbility> with CKeyPairCompareLess'),
'005f7dd4':('_heap.c __push_heap','pair<long, long> with CKeyPairCompareLess'),
'005fa0c3':('_algo.h partial_sort','pair<long, EHeroAbility> with CKeyPairCompareLess; calls __partial_sort 0x005F9D4E'),
'005fa0d5':('_algo.h partial_sort','pair<long, long> with CKeyPairCompareLess; calls __partial_sort 0x005F9DA3'),
'00619b40':('_tree.c _Rb_tree::_M_insert','map<long, CRegion>'),
'0062f6d0':('_construct.h _Construct','CCountedPointer<CCombatActionBase::CStrikeEvent>'),
'00672210':('_algobase.h __copy_backward_ptrs','ENavigatorType with __false_type'),
'006c91e0':('_list.h list::push_back','CWitnessesSearchingDeed'),
'006f2200':('_tree.c _Rb_tree::_M_insert','map<CThingCreatureBase*, CAttackingCombatantInfo*>'),
'00708540':('_vector.h vector::_M_allocate_and_copy','CTCHeroAttachableAppearanceModifiers::CModifierEntry'),
'0071fdf0':('_algobase.h swap','pair<long, CTCHeroMorph::CTextureLayer>'),
'00720c00':('_algo.c __unguarded_partition','pair<long, CTCHeroMorph::CTextureLayer> with CKeyPairCompareLess'),
'00721740':('_vector.h vector::push_back','pair<long, CTCHeroMorph::CTextureLayer>'),
'00ae4ea0':('_uninitialized.h __uninitialized_copy','CParticleConstraintDebugLine; called by vector::_M_insert_overflow 0x00AE6C70 of the same element'),
'00ae4ee0':('_uninitialized.h __uninitialized_fill_n','CParticleConstraintDebugLine; called by vector::_M_insert_overflow 0x00AE6C70 of the same element'),
'00ae6c70':('_vector.c vector::_M_insert_overflow','CParticleConstraintDebugLine (12 bytes: two indices and a float; the element of the vector that CParticleProgram::GetDebugLines 0x00AE2550 fills in the same unit)'),
}
N={}; GONE={}
ADD={a:('one-source:stlport-member','STLport 4.6 stl/%s for %s%s'%(m,e,_N)) for a,(m,e) in _T.items()}
_D='style'
ADD['0073d250']=(_D,'CVectorMap::UpperBound, beside LowerBound of the same class, for map CTCCreatureModeManager::CRegisteredModeInfo; the first pair with a greater key'+_N)
ADD['006b1580']=(_D,'virtual function of CAtmosProcess::CMyAtmosMap: the sound theme of a block'+_N)
ADD['006b15c0']=(_D,'virtual function of CAtmosProcess::CMyAtmosMap: the height of the ground at a block'+_N)
ADD['006eb9f0']=(_D,'whether the creature has a combat sequence against the one it attacks'+_N)
