# c4b.py: the pair / record construct rows as explicit instantiations of the shared STLport _Construct, and level_script_base's vector rows. Run in headtree after C_STRINGS_4's (and C_STRINGS_1's four rows') old edits are dropped.
import subprocess,re
def F(a,k='src'):
    pat='rebuild/src/compiled/*_%s.cpp'%a if k=='src' else 'rebuild/tests/*_%s_test.cpp'%a
    f=subprocess.run(['git','ls-files',pat],capture_output=True,text=True).stdout.split(); assert len(f)==1,(a,f); return f[0]
CS=['FABLE_RETAIL_CCHARSTRING']; CI=['fable_string.h','stlport/fable_containers.h']
T={
'00518b60':('CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc','UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@','1',29,CS+['FABLE_RETAIL_STLP_VECTOR','FABLE_RETAIL_CARRAY','FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32'],['fable_string.h','engine/CStaticMapGenerationVisibiilityInfo.h'],[],
  'FableWin.pdb has std::_Construct of this class in world_map.obj (0x01CE9500). The two rows after 0x00518B80 are __uninitialized_copy 0x00518C00 and __uninitialized_fill_n 0x00518C90 of it.','the identifier, then the CArray<long> of maps (std::vector<long>(const std::vector<long>&) @ 0x00514160)'),
'00511f10':('std::pair<const CCharString, long>',None,'0',25,CS,CI,[],
  'CWorldMap holds a std::map<CCharString,long> (Ego_r.pdb: LoadedScriptedMapBrushes), the only map or record of world_map.obj / region.obj with a string and 4 bytes. The next function, 0x00511F30, is the one of the C2DVector map of the same file.','the key, then the value'),
'00511f30':('std::pair<const CCharString, C2DVector>',None,'0',0,CS+['FABLE_RETAIL_C2DVECTOR'],CI+['engine/C2DVector.h'],[],
  'CRegion holds a std::map<CCharString,C2DVector> (Ego_r.pdb: MiniMapRegionExitTextOffsets); FableWin.pdb constructs such pairs in region.obj and world_map.obj and in no other file. The neighbour 0x00511F10 is the one of the long map.','the key, then the two floats'),
'006fb1a0':('std::pair<CCharString, float>',None,'0',25,CS,CI,[],
  'The next function, 0x006FB1C0, is __uninitialized_copy of this pair, 0x006FB200 its __uninitialized_fill_n. FableWin.pdb has std::_Construct of the pair (0x0323ED20).','the string, then the float'),
'00a2a330':('CMeshDataBank::CLipSyncEntry','VCLipSyncEntry@CMeshDataBank@@','1',25,['FABLE_RETAIL_CCHARSTRING', 'FABLE_RETAIL_CWIDESTRING', 'FABLE_RETAIL_CRESOURCELIST', 'FABLE_RETAIL_DEF_CLASS_BASE', 'FABLE_RETAIL_CIVCOUNTEDPOINTER', 'FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES', 'FABLE_RETAIL_SCOPED_PTR', 'FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS', 'FABLE_RETAIL_CBANKFILE_ENTRYQUERY', 'FABLE_RETAIL_CMESHDATABANK', 'FABLE_RETAIL_CMESHDATABANK_BASES', 'FABLE_RETAIL_CMESHDATABANK_CTOR', 'FABLE_RETAIL_CMESHDATABANKENTRY', 'FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27', 'FABLE_RETAIL_CARRAY_PUSHBACK_VALUE_DECL_PASS27', 'FABLE_RETAIL_CARRAY_AT', 'FABLE_RETAIL_C3DVECTOR', 'FABLE_RETAIL_C3DVECTOR_PACKED', 'FABLE_RETAIL_C3DANIMATIONINFO', 'FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX', 'FABLE_RETAIL_C3DBOUNDINGSPHERE', 'FABLE_RETAIL_C3DBOUNDINGBOX', 'FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX', 'FABLE_RETAIL_CDATAINPUTSTREAM', 'FABLE_RETAIL_CMEMORYDATAINPUTSTREAM', 'FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE'],['fable_string.h', 'fable_assert.h', 'engine/CMeshDataBank.h', 'engine/C3DMeshInfo.h', 'engine/C3DAnimationInfo.h'],[],
  'FableWin.pdb has std::_Construct of this class in lib_mesh_data_bank.obj (0x03161930). Ego_r.pdb: 8 bytes, PhonemeName +0, AnimationIndex +4. The rows around it are of the same file (C3DMeshInfo, C3DAnimationInfo, the map of CArray<CLipSyncEntry>).','the phoneme name, then the animation index'),
'00a537d0':('std::pair<const CCharString, float>',None,'0',25,CS,CI,[],
  'The timing-event tree of C3DAnimation2 (map<CCharString,float>, 0x00A54620, 0x00A54950, 0x00A54E50) is the only container of the file with such an element; FableWin.pdb constructs the pair in lib_3d_animation_2.obj (0x0323BBF0). 0x006FB1A0 is the pair without the const.','the key, then the float'),
'005e0f40':('std::pair<const CCharString, CIVCountedPointer<CAnimComponentBase> >',None,'0',0,CS+['FABLE_RETAIL_ANIMCOMPONENT','FABLE_RETAIL_DEF_CLASS_BASE','FABLE_RETAIL_CIVCOUNTEDPOINTER'],['fable_string.h','stlport/fable_containers.h','engine/CAnimComponentBase.h','engine/CIVCountedPointer.h'],[],
  'CAnimationSet maps names to components; FableWin.pdb constructs this pair in animation_set.obj (0x01FADB10), and only there. The rows around it are of the same file.','the key, then the counted pointer (Data, and one more reference when it is not null)'),
'00a6ed60':('std::pair<CCharString, C3DDummyObject>',None,'0',34,CS,CI+['engine/C3DDummyObject.h'],[],
  'FableWin.pdb has std::_Construct of the pairs with C3DHelperPoint and C3DDummyObject in this order in lib_physics_mesh_2.obj (0x0310A600, 0x0310A6C0); here they are 0x00A6ED30 and 0x00A6ED60. C3DDummyObject has 52 bytes (Ego_r.pdb), the 13 dwords copied. __uninitialized_copy of the pair is 0x00A6EE30.','the name, then the 52 bytes of the dummy object'),
'004b82d0':('std::pair<CCharString, unsigned long>',None,'0',25,CS,CI,[],
  'CQuestManager holds a std::list of this pair (Ego_r.pdb: PendingQuestsToDeactivate); FableWin.pdb constructs it in quest_manager.obj (0x01C759E0). The rows around it are of the same file, and no other element of it is a string and 4 bytes.','the quest name, then the number'),
'006f0560':('std::pair<const CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>',None,'0',25,CS,CI,['class CCombatSequenceBase;','class CThingCreatureBase;'],
  'The combat manager maps names to the functions that create a sequence; FableWin.pdb constructs this pair in combat_manager.obj (0x0243E4E0), and only there. The iterator of that map is 0x006F00F0.','the key, then the function pointer'),
'0086aaf0':('CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph','VCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@','2',25,['FABLE_RETAIL_CARRAY','FABLE_RETAIL_CDEFSTRINGTABLE']+CS,['engine/CRandomAppearanceMorph.h','stlport/fable_containers.h'],[],
  'FableWin.pdb has std::_Construct of this class in random_appearance_morph.obj (0x028AC320). The next functions, 0x0086AB10 and 0x0086AB50, are __uninitialized_copy and __uninitialized_fill_n of it.','the name, then the 4 bytes after it'),
}
import os,sys
LEAF=json=None
if __name__=='__main__':
    L=os.environ['L']; import json
    lf=json.load(open(L+'/k/c4b_leaf.json')) if os.path.exists(L+'/k/c4b_leaf.json') else {}
    cat=open('rebuild/build_candidates.ps1',errors='replace').read()
    for a,(ty,_,_,n,df,inc,dec,ev,what) in T.items():
        if inc is None: continue
        t='// std::_Construct(%s* p, const %s& value) -- copy-construct %s in place (STLport stl/_construct.h)\n'%(ty,ty,'one element')
        t+='// Leaf: %s\n'%lf.get(a,'?')
        t+='// Retail: Fable.exe @ 0x%s, __fastcall (p in ecx, value in edx), nothing for a null p.\n'%a.upper()
        t+='// Name: %s\n'%ev
        t+='// Copies %s. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.\n'%what
        t+='// Form: explicit instantiation of the shared STLport header on the real element type.\n'
        t+=''.join('#define %s\n'%d for d in df+['FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL'])+''.join('#include "%s"\n'%i for i in inc)+''.join(d+'\n' for d in dec)
        t+='template void __fastcall std::_Construct(%s*, const %s&);\n'%(ty,ty)
        open(F(a),'w').write(t)
    H='#define FABLE_RETAIL_CCHARSTRING\n%s#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n#include "stlport/fable_containers.h"\nclass CEntityScriptBindingBase;\n\ntypedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > TEntry;\n'
    P='U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@'; Q='U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@'
    EV='// Name: FableWin.pdb has std::_Construct of this pair in level_script_base.obj (0x0359CC50). The caller 0x00CBC940 releases the old elements with\n//   __destroy_aux 0x00CBB200 of the same pair; the sort family of the same map (0x00CBC3C0, 0x00CBCF70) is landed under it.\n'
    D='#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N\n'
    open(F('00cba4a0'),'w').write('// std::__uninitialized_copy for pair<CCharString,CCountedPointer<CEntityScriptBindingBase> > -- copy-construct [first, last) at result and return the end\n// Leaf: ??$__uninitialized_copy@PA'+P+'PA'+'U12@@std@@YIPA'+Q+'0@PAU10@00ABU__false_type@0@@Z\n// Retail: Fable.exe @ 0x00CBA4A0, 64 bytes, __fastcall, `ret 8`.\n'+EV+'// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30. The counted pointer takes one more reference when it has a count.\n// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.\n'+H%D+'template TEntry* __fastcall std::__uninitialized_copy(TEntry*, TEntry*, TEntry*, const std::__false_type&);\n')
    open(F('00cba4e0'),'w').write('// std::__uninitialized_fill_n for pair<CCharString,CCountedPointer<CEntityScriptBindingBase> > -- copy-construct n elements from value and return the end\n// Leaf: ??$__uninitialized_fill_n@PA'+P+'IU12@@std@@YIPA'+Q+'0@PAU10@IABU10@ABU__false_type@0@@Z\n// Retail: Fable.exe @ 0x00CBA4E0, 60 bytes, __fastcall, `ret 8`.\n'+EV+'// Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30. The counted pointer takes one more reference when it has a count.\n// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.\n'+H%D+'template TEntry* __fastcall std::__uninitialized_fill_n(TEntry*, unsigned int, const TEntry&, const std::__false_type&);\n')
    open(F('00cbc940'),'w').write('// std::vector<std::pair<CCharString,CCountedPointer<CEntityScriptBindingBase> > >::_M_insert_overflow -- grow the vector and insert n elements\n// Flags: /O2 /Oy /W3\n// Leaf: ?_M_insert_overflow@?$vector@'+P+'V?$allocator@'+P+'@2@@std@@IAEXPA'+Q+'2@ABU32@ABU__false_type@2@I_N@Z\n// Retail: Fable.exe @ 0x00CBC940. The element has 12 bytes: the string, then the counted pointer (Data, Info).\n'+EV+'// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x00CBA4A0 (twice), CCharString::CCharString(const CCharString&) 0x0099EC30 (the one-element\n//   case), __uninitialized_fill_n 0x00CBA4E0, __destroy_aux 0x00CBB200, free 0x00BFEA14.\n// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.\n'+H%('#define FABLE_RETAIL_STLP_VECTOR\n'+D+'#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL\n')+'template void std::vector<TEntry>::_M_insert_overflow(TEntry*, const TEntry&, const std::__false_type&, unsigned int, bool);\n')
