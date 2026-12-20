import os,sys
K='kits/B_TREEITER_1'
T=dict(l.rstrip('\n').split('\t') for l in open('iter_targets.tsv'))
CS='#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n'
VT={ # addr: (value C++, value text, extra preamble, caller evidence, pdb evidence)
'vec':('std::pair<const CCharString, std::vector<unsigned long> >','pair<const CCharString, vector<unsigned long> >',CS,None),
'con':('std::pair<const CCharString, CCountedPointer<CConsoleInputBase> >','pair<const CCharString, CCountedPointer<CConsoleInputBase> >',CS+'#include "engine/CCountedPointer.h"\nclass CConsoleInputBase;\n','Ego_r.pdb member type CConsole::RegisteredConsoleInputs'),
'sec':('std::pair<const unsigned long, CCodeSectionManager::CSectionDesc>','pair<const unsigned long, CCodeSectionManager::CSectionDesc>','#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC\n#include "engine/CCodeSectionManager.h"\n','Ego_r.pdb member type CCodeSectionManager::SectionDesc (CSectionDesc a struct: pdb_class_keys U)'),
'lip':('std::pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry> >','pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry> >',CS+'#define FABLE_RETAIL_CRESOURCE_RESOURCELIST\n#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD\n#define FABLE_RETAIL_CRESOURCELIST\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER\n#define FABLE_RETAIL_SCOPED_PTR\n#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS\n#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY\n#define FABLE_RETAIL_CMESHDATABANK\n#define FABLE_RETAIL_CMESHDATABANK_BASES\n#define FABLE_RETAIL_CMESHDATABANK_CTOR\n#define FABLE_RETAIL_CMESHDATABANKENTRY\n#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27\n#define FABLE_RETAIL_C3DANIMATIONINFO\n#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX\n#define FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29\n#define FABLE_RETAIL_C3DMESHINFO_RESET\n#define FABLE_RETAIL_C3DMESHINFO_RTTI_DECLS\n#define FABLE_RETAIL_MESH_BOOTSTRAP_BOUNDS_PASS28\n#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL\n#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT\n#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY\n#define FABLE_RETAIL_STLP_VECTOR\n#define FABLE_RETAIL_CARRAY\n#define FABLE_RETAIL_C3DMESHINFO_DESTRUCTOR\n#include "engine/CMeshDataBank.h"\n','Ego_r.pdb member type CMeshDataBank::LipSyncAnimations'),
'ctr':('std::pair<const unsigned long, QuadricOptimiserInternals::CContractionReference>','pair<const unsigned long, QuadricOptimiserInternals::CContractionReference>','namespace QuadricOptimiserInternals { class CContractionReference; }\n','Ego_r.pdb member type COptimisedVertex::PairContractions'),
'vpc':('std::pair<const std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >','pair<const pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >','#include "engine/CCountedPointer.h"\nnamespace QuadricOptimiserInternals { class CVertexPairContraction; }\n','Ego_r.pdb type map<pair<long,long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >'),
'grp':('std::pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>','pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>','#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30\n#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO\n#include "engine/CVertexGroupBlockOptimiser.h"\n','Ego_r.pdb type map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>'),
'rls':('std::pair<const EEngineRenderLayer, CEngineSceneRenderStats>','pair<const EEngineRenderLayer, CEngineSceneRenderStats>','enum EEngineRenderLayer;\nclass CEngineSceneRenderStats;\n','Ego_r.pdb member type CEngineScene::RenderStats'),
'set':('unsigned long','unsigned long (set<unsigned long>)','','Ego_r.pdb member type set<unsigned long>: CCRCSymbolMap::NamesUsed, CDebugManager::ErrorsOff'),
'msm':('std::pair<const long, std::map<long, CCountedPointer<CEngineSceneMap> > >','pair<const long, map<long, CCountedPointer<CEngineSceneMap> > >','#include "engine/CCountedPointer.h"\nclass CEngineSceneMap;\n',None),
'csm':('std::pair<const long, CCountedPointer<CEngineSceneMap> >','pair<const long, CCountedPointer<CEngineSceneMap> >','#include "engine/CCountedPointer.h"\nclass CEngineSceneMap;\n',None),
}
R=[ # addr, op, key, callers note
('009d23a0','--','vec','called from 0x009D41B0 (std::_Rb_tree::insert_unique of this map, agree_std) and 0x009D4380 (its hinted insert_unique)'),
('009d1f90','++','vec','called from 0x009D4380, the hinted insert_unique of this map, which also calls 0x009D23A0 (this map\'s operator--, bound by 0x009D41B0 agree_std)'),
('009ee8a0','--','con','called from 0x009EFB80 (std::_Rb_tree::insert_unique of this map, agree_std)'),
('009f0b50','--','sec','called from 0x009F1040 / 0x009F1180 (this map\'s insert_unique pair)'),
('009f09f0','++','sec','called from 0x009F1180 (this map\'s hinted insert_unique), which also calls 0x009F0B50'),
('00a2a550','--','lip','called from 0x00A2DD90 / 0x00A2DEF0 (this map\'s insert_unique pair)'),
('00ad1800','--','ctr','called from 0x00AD52A0 (std::_Rb_tree::insert_unique of this map, agree_std) and 0x00AD4480'),
('00ad0c40','++','ctr','called from 0x00AD52A0 (std::_Rb_tree::insert_unique of this map, agree_std)'),
('00ad18a0','--','vpc','called from 0x00AD4720 (std::_Rb_tree::insert_unique of this map, agree_std) and 0x00AD5630'),
('00adae60','--','grp','called from 0x00ADB740 / 0x00ADBA40 (this map\'s insert_unique pair)'),
('00b960c0','--','rls','called from 0x00B97370 (std::_Rb_tree::insert_unique of this map, agree_std) and 0x00B96E40'),
('00b95570','++','rls','called from 0x00B97370 (std::_Rb_tree::insert_unique of this map, agree_std)'),
('00ad07f0','++','set','called from 0x00AD28E0 (std::_Rb_tree::insert_unique of this set, agree_std)'),
('00b95b20','++','msm','called from 0x00B985D0 (std::_Rb_tree::insert_unique of this map, agree_std)'),
('00b95b70','++','csm','called from 0x00B975E0 (std::_Rb_tree::insert_unique of this map, agree_std)'),
]
kit=open(K+'/ROWS.tsv','w')
for a,op,k,cn in R:
    cx,vt,pre,pdb=VT[k]; s=T[a]
    word='pre-decrement (_Rb_global::_M_decrement inlined)' if op=='--' else 'pre-increment (_Rb_global::_M_increment inlined)'
    was='CRetailTreeIterator::Decrement' if op=='--' else 'CRetailTreeIterator::Increment'
    szdef='#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY' if op=='--' else '#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27'
    it='std::_Rb_tree_iterator<%s, std::_Nonconst_traits<%s > >'%(cx,cx)
    own='0x004294E2' if op=='--' else '0x004292C0'
    src=f'''// std::_Rb_tree_iterator::operator{op}() -- STLport 4.6 tree iterator {word}, value type {vt}
// Leaf: {s}
// Identity: {cn}; the caller's object emits this exact spelling as its own pick-any copy of the iterator step it calls{(" ("+pdb+")") if pdb else ""}.
//   Retail has no identical-code folding, so each byte-identical body is one instantiation (one value type). The body is STLport 4.6
//   _Rb_tree_iterator::operator{op} (the 0x0056CD10 / 0x004AA220 form). Was the invented stand-in {was} (group-1 collision: one
//   spelling defined strongly at {('8' if op=='--' else '7')} addresses).
// Model: stlport/fable_map.h + the explicit instantiation of the member (its own COMDAT, as retail). The size-body opt-in makes the
//   _Rb_global<bool> pick-any copy the TU also emits the owner's (row {own}) body.
#define FABLE_RETAIL_STLP_MAP
{szdef}
{pre}#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template {it}& {it}::operator{op}();
'''
    open(f'{K}/src/{a}.cpp','w').write(src)
    kit.write(f'{a}\t{s}\n')
