import re,glob,os,sys
S='SCRATCH'; L=S+'/lanes/CB3/'; X=L+'ne1/'; I=L+'in/C_NENGINE_1/'
rows=open(X+'rows0.txt').read().split(); sys.dont_write_bytecode=True; sys.path.insert(0,L+'in/C_NEWROWS_1/control'); import fill_bytes as F
EQ={l.split('\t')[0] for l in open(X+'retail_n.tsv') if '\tEQUAL\t' in l}
def size(r):       # the section of the own function alone; the number of retail_n.tsv counts tables and unwind blocks too
    lf=re.search(r'^// Leaf: *(\S+)',open(X+'src/%s.cpp'%r).read(),re.M)[1]; d,sec,sy=F.read(X+'obj/n/%s.obj'%r); return sec[[x[2] for x in sy.values() if x[0]==lf and x[2]>0][0]-1][3]
assert set(rows)<=EQ,set(rows)-EQ
SZ={r:size(r) for r in rows}
part={k:set() for k in(1,2,3)}
for k in part:
    for p,_,fs in os.walk(L+'ord/C_NENGINE_%d'%k):
        for f in fs:
            m=re.search(r'([0-9a-f]{8})(?:_test)?\.cpp$',f)
            if m: part[k].add(m[1])
AM='CTCHeroAttachableAppearanceModifiers'; MV='vector<CModifierEntry>'; H='CDefPointer<const CHeroAbilityDef>'; K='CKeyCamera'
T='local class templates give way to the shared STLport'
N={'0047b330':('`CHeroLogBook::CHeroLogBookEntry`, deleting destructor','name; shared class instead of a made-up one'),'005bacec':('`_Rb_tree::_M_lower_bound`, map<EClothingSuitPart, bool>','name; '+T),'005bbb7d':('`map<EClothingSuitPart, bool>::insert(iterator, ..)`','whole name'),'005bbc4e':('`map<EClothingSuitPart, bool>::operator[]`',T+'; its copy of `insert` was wrong'),
'005ee0e7':('`CTCInventoryAbilities::SetAllAbilitiesAsAvailable`','name; shared classes'),'005f4c45':('`CTCInventoryAbilities::GetAvailableAbilityDefs`','name; shared classes'),'005f83d7':('`vector<%s >::_M_allocate_and_copy`'%H,'name; '+T),'005f847f':('`std::__copy<const %s*, ..>`'%H,'whole name; joined (section 2)'),'005f8c0a':('`std::__copy_ptrs<const %s*, ..>`'%H,'name; '+T),'005f9f37':('`vector<%s >::_M_clear`'%H,'name (HEAD: OnReadFinished); '+T),'005f9f5a':('`vector<%s >::operator=`'%H,T),'005fa10a':('`vector<%s >::_M_insert_overflow`'%H,'two copies were wrong'),'005fa3a5':('`vector<%s >::push_back`'%H,T),
'0065b854':('`CTCVillage::AddThingToVillage`','shared classes; 17 copies were wrong'),'0065be6c':('`CTCVillage::UpdateHornTasks`','calls `ReleaseData` by its name')}
for a,t in(('0065d507','Patrol'),('0065d533','PickCrops'),('0065d5a0','Horn'),('0065da6b','Base')): N[a]=('`CCountedPointer<CVillageTask%s>::ReleaseData`'%t,'name (HEAD: the destructor); one shared body')
for a,t in(('0065e935','Horn'),('0065e951','Patrol'),('0065e96d','PickCrops')): N[a]=('`CCountedPointer<CVillageTask%s>`, deleting destructor'%t,'name; shared class' if t=='Horn' else 'shared class')
N['0065ea75']=('`std::__find_if`, torch tasks, CIsThingInvolvedWithTask','whole name; '+T)
TL={'Torch':('0065ead6','00660240','00660787','00660ae2'),'Horn':('0065eb30','00660298','00660894',None),'Patrol':('0065eb8a',None,'0066090a',None),'PickCrops':('0065ebe4',None,'00660980',None),'SecuritySweep':('0065ec3e','006602f0','006609f6','00660cce'),'CarryCrate':('0065ec98','00660348','00660a6c','00660d49')}
for t,q in TL.items():
    for a,n in zip(q,('`std::__find_if`, %s, CIsTask','`list<CCountedPointer<CVillageTask%s> >::remove_if<CIsTask>`','`CTCVillage::RemoveThingFromTaskList<CVillageTask%s>`','`CTCVillage::RemoveThingFromTask<CVillageTask%s>`')):
        if a: N[a]=(n%t if 'find' not in n else n%('list of CVillageTask'+t),'member template of the shared header' if 'CTCVillage' in n else T)
N.update({'0065edba':('`CVillageTaskHorn::CVillageTaskHorn`','unchanged; thin row of 0x0065BE6C'),'0065edf0':('`CVillageTaskHorn`, deleting destructor','unchanged; thin row of 0x0065BE6C'),'0065ee0c':('`CVillageTaskHorn::~CVillageTaskHorn`','unchanged; thin row of 0x0065BE6C'),'0065f116':('`CIsHornTaskWithThisHorn::operator()`','name; shared classes, the expression of FableWin.exe'),'0065f943':('`std::find_if`, torch tasks, CIsThingInvolvedWithTask','whole name; '+T),
'0065ff5e':('`CTCVillage::IsThingInTaskList<CVillageTaskTorch>`','whole name; shared classes'),'0065ff8e':('`CTCVillage::IsTaskTaken<CVillageTaskTorch>`','whole name; shared classes')})
for a,t in(('0065fe69','Horn'),('0065fe9a','Patrol'),('0065fecb','PickCrops')): N[a]=('`_List_base<CCountedPointer<CVillageTask%s> >::clear`'%t,('name; ' if t=='Patrol' else '')+T)
for a,t in(('00660141','Horn'),('0066016b','Patrol'),('00660195','PickCrops')): N[a]=('`list<CCountedPointer<CVillageTask%s> >::erase`'%t,T)
N.update({'006cb010':('`vector<CCompositeBlendDesc>::push_back`','whole name; one copy was wrong'),'006e54d0':('`CLipSyncFrameData::~CLipSyncFrameData`','name (HEAD: `~vector<CLipSyncPhoneme>`); thin row of 0x00A4B020'),
'00706370':('`%s::RemoveAppearanceModifier`'%AM,'whole name; shared classes; both lookups'),'007066a0':('`%s::RemoveAppearanceModifiersCoveringBodyArea`'%AM,'whole name; shared classes; both lookups'),'00706880':('`%s::AddAppearanceModifier`'%AM,'shared classes; both lookups'),'00706950':('`%s::AddAppearanceModifierWithReplace`'%AM,'shared classes; both lookups'),'00706b50':('`%s::GetAppearanceModifierListWithCoversBodyAreaFlags`'%AM,'whole name; shared classes; both lookups, strong as at HEAD'),
'00706d10':('`%s::%s`'%(AM,AM),'shared class'),'00706e00':('`%s::~%s`'%(AM,AM),'shared class'),'00706ec0':('`%s::Copy`'%AM,'shared class'),'00708600':('`%s::erase`'%MV,'whole name; '+T),'00709030':('`std::__uninitialized_copy<const %s*, ..>`'%MV,'name; '+T),'00709090':('`std::__copy<const %s*, ..>`'%MV,'name; '+T),'007092b0':('`vector<%s >::_M_allocate_and_copy`'%MV,'whole name; '+T),'007093c0':('`vector<%s >::vector(size_type)`'%MV,'whole name; '+T),'007094d0':('`std::_Destroy<%s*>`'%MV,'whole name; '+T),'00709510':('`vector<%s >::_M_clear`'%MV,'name; '+T),'00709580':('`vector<%s >::~vector`'%MV,'name; '+T),'00709660':('`vector<%s >::operator=`'%MV,'whole name; three copies were wrong'),'00709970':('`%s`, deleting destructor'%AM,'thin row of 0x00706E00'),
'0070a570':('`CTCTextureDecal::PeekEngineDecals`',T+'; two copies were wrong'),'0070a860':('`_Rb_tree::find`, map<long, CEngineTextureDecal>','member template of the tree; '+T),'0070aaf0':('`std::__uninitialized_fill_n<CEngineTextureDecal*, ..>`','whole name; joined (section 2)'),'0070b240':('`vector<CEngineTextureDecal>::_M_insert_overflow`','whole name; two copies were wrong'),'0070b350':('`vector<CEngineTextureDecal>::push_back`',T),
'0075e460':('`CTCCameraPointScriptedSpline::EditUpdateInsert`','name (HEAD: InsertSample of a made-up class); shared classes'),'0075ef00':('`%s::operator=`'%K,'the class is nested in CTCCameraPointScriptedSpline'),'0075f0e0':('`std::__copy_backward<%s*, ..>`'%K,'the same'),'0075f180':('`%s::%s(position, direction, ..)`'%(K,K),'the same'),'0075f1f0':('`%s::%s(const %s&)`'%(K,K,K),'the same'),'0075f3e0':('`std::__uninitialized_copy<%s*, ..>`'%K,'the same'),'0075f860':('`vector<%s>::_M_insert_overflow`'%K,'the same'),'0075faa0':('`vector<%s>::push_back`'%K,'name; '+T),'0075fae0':('`vector<%s>::insert`'%K,'the same'),
'00a495f0':('`CLipSyncSampleData::ReadFromFile`','only its copies change'),'00a4b020':('`vector<CLipSyncFrameData>::_M_fill_insert`',T+'; compiled with /Gr'),'00a4b1d0':('`vector<CLipSyncFrameData>::resize(size_type)`',T+'; one copy was wrong; compiled with /Gr'),'00b2e830':('`_Rb_tree::_M_lower_bound`, map<pair<long, long>, CEngineTextureMorph>','whole name; joined (section 2)'),'00b2ef70':('`_Rb_tree::_M_create_node`, the same map','name; '+T),'00b2f5e0':('`map<pair<long, long>, CEngineTextureMorph>::operator[]`','whole name; one copy was wrong'),'00bef9c0':('`vector<pair<pair<long, long>, CEngineTextureDecal> >::push_back`','name; '+T),'00befbc0':('`CVectorMap<pair<long, long>, CEngineTextureDecal>::Insert`','name (HEAD: AddEntry of a made-up class); shared class')})
for a in('005bacec','005bbb7d','005bbc4e'): N.pop(a)
for a,k in(('00660b5d','Horn'),('00660bd8','Patrol'),('00660c53','PickCrops')): N[a]=('`CTCVillage::RemoveThingFromTask<CVillageTask%s>`'%k,'member template of the shared header; its copies were wrong')
for a,k in(('0065f9e0','Torch'),('0065fa0a','Horn'),('0065fa34','Patrol'),('0065fa5e','PickCrops'),('0065fa88','SecuritySweep'),('0065fab2','CarryCrate')): N[a]=('`std::find_if`, list of CVillageTask%s, CIsTask'%k,'its copy of `__find_if` calls `ReleaseData` by its name')
N['0075f130']=('`std::__copy<CKeyCamera*, ..>`','name; '+T); N['0075e4c0']=('`CTCCameraPointScriptedSpline::OnSerialseLeaf`','shared classes; two copies are only declared now')
assert set(N)==set(rows),(set(rows)-set(N),set(N)-set(rows))
def P(r): p=[str(k) for k in part if r in part[k]]; return ', '.join(p) or 'joined (section 2)'
tab='\n'.join('| 0x%s | %s | %d | %s | %s |'%(r.upper(),N[r][0],SZ[r],P(r),N[r][1]) for r in rows)
t=open(X+'readme.txt').read().replace('@ROWS@',tab)
open(L+'sh2/README_C_NENGINE_1.md','w').write(t); print(len(rows),len(t),{k:len(v&set(rows)) for k,v in part.items()})
