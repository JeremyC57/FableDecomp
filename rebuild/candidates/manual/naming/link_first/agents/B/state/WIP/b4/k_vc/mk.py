import re
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'
V='std::vector<%s>'; C='_M_clear'
E={'00460d67':'CAtmosBankEntry','0046131b':'CObjectFamilyEntry','0046f68c':'CLensFlareElementDef','00478469':'CAppearanceModifierScalingDef','004786ac':'CAbilityTrackDef','00478a02':'CAbilityTrackLevelDef','004e1bfb':'std::pair<CCharString,CTCBase::CRegisteredTCInfo>','006568cf':'std::pair<C3DVector,CCharString>','007890c7':'std::pair<CIntelligentPointer<CThing>,long>','00cd325f':'CScriptGameResourceObjectScriptedThingBase','00cd3d0b':'CScreenFilterSThingByPass'}
R={a:(V%(t+' ' if t.endswith('>') else t),C,'called only by operator= and _M_insert_overflow of this vector, which are landed under their full names') for a,t in E.items()}
for a,t in(('0047832d','CAppearanceModifierScalingDef'),('0047857d','CAbilityTrackDef'),('004788ca','CAbilityTrackLevelDef')): R[a]=(V%t,'operator=','STLport 4.6 operator= of this vector, instantiated from the shared header; element from the vftable and the PDB member type')
R['0042b636']=('std::list<NUISystem::CActionParam*,std::allocator<NUISystem::CActionParam*>_>','size','FableWin.pdb 0x01B11232; only caller 0x0041E6D3, on CAction::UIActionParams')
R['0042b677']=('std::list<long,std::allocator<long>_>','size','FableWin.pdb 0x01B1156E; only caller 0x0041E6D3, on CAction::ThingActionParams')
cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def fld(a,f):
    i=cat.index("Address = '%s'"%a); b=cat[i:cat.index('\n    }',i)]; m=re.search(f+r" = '([^']*)'",b); return m[1] if m else '-'
man={l.split('\t')[0]:l.split('\t') for l in open(W+'rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace')}
ce=[];mr=[];la=[]
for a,(m,n,ev) in sorted(R.items()):
    if fld(a,'Module')!=m: ce.append((a,'Module',fld(a,'Module'),m))
    if (man[a][1],man[a][2])!=(n,m): mr.append((a,m,n,man[a][1],man[a][2]))
    if (man[a][1],man[a][2])!=(n,m): la.append((a,m+'::'+n,ev))
for a in('0047832d','0047857d','004788ca'): ce.append((a,'CompilerFlags',fld(a,'CompilerFlags'),'/O2 /Oy /W3'))
def w(f,h,L): open(B+'k_vc/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew',sorted(ce)); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',mr); w('LABELS.tsv','address\tname\tevidence',la)
