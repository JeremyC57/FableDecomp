"""extra.py ROOT : the CGlobalDef unit (constructor, implicit destructor, deleting destructor) and the three map::clear rows held out of E1_CLEAR_1 (harmless copy); writes part_ex.json"""
import os,sys,glob,re,json,subprocess
root=sys.argv[1]; KK=os.environ['KEEP']+'/'; src=lambda a:glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
open(root+'/rebuild/include/engine/CGlobalDef.h','w').write(open(KK+'CGLOBALDEF/CGlobalDef.h').read()); u=src('00458994'); open(root+'/'+u,'w').write(open(KK+'CGLOBALDEF/00458994.cpp').read())
inc='#include "../src/compiled/00/45/%s"\n'%os.path.basename(u)
thin='''// Option S thin row (owner ruling 2026-11-24): the landed constructor 0x00458994 stores CGlobalDef's vftable, and its unit emits this function with the
//   retail bytes and call targets; it is included below with no code of its own and compiled with that unit's catalog flags.
'''
common='''// Implicit destructor (EXTRA_RULES 2026-12-19): Ego_r.pdb and FableWin.pdb flag ~CGlobalDef as compiler-generated, so the shared class declares none
//   under FABLE_RETAIL_CGLOBALDEF_DTOR_IMPLICIT and the unit that stores the vftable makes it.
'''
X={'00458a4f':('''// CGlobalDef::~CGlobalDef() -- the compiler's: the members of the global definition in reverse order, then ~CParentDefClassBase
// Leaf: ??1CGlobalDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458A4F, 88 bytes.
// Identity: CGlobalDef's deleting destructor 0x00458A33, slot 0 of its vftable 0x01234C8C, calls it. FableWin.pdb and Ego_r.pdb both list
//   CGlobalDef::~CGlobalDef in definition_manager.obj, 88 bytes in Ego_r.
''','??1CGlobalDef@@UAE@XZ','CGlobalDef','~CGlobalDef','// Was the free function @CGlobalDef_dtor@4, a stand-in.\n'),
'00458a33':('''// CGlobalDef::`scalar deleting destructor'(unsigned int) -- ~CGlobalDef 0x00458A4F, then operator delete when bit 0 is set
// Leaf: ??_GCGlobalDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458A33, 28 bytes.
// Identity: slot 0 of CGlobalDef's vftable 0x01234C8C (rebuild/manifest/rtti-vtables.tsv); FableWin.pdb and Ego_r.pdb list it in definition_manager.obj.
''','??_GCGlobalDef@@UAEPAXI@Z','CGlobalDef',"`scalar_deleting_destructor'",'// Was ?CGlobalDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in.\n')}
T=[];D=[];B=[];M=[]; man={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'): q=l.split('\t'); man[q[0]]=(q[1],q[2])
for a,(h,s,mod,nm,was) in X.items():
    open(root+'/'+src(a),'w').write(h+common+thin+was+inc); T.append('\t'.join((a,'ED1','self','self','hand_port',s,a,''))); B.append('\t'.join((a,mod+'::'+nm,'FableWin.pdb, Ego_r.pdb')))
    if man[a]!=(nm,mod): M.append('\t'.join((a,mod,nm,man[a][0],man[a][1])))
# ~CModeStandBase over the shared classes (ED2's name and slots)
a='0073d860'; open(root+'/'+src(a),'w').write(open(KK+'TYPED_1/0073d860.cpp').read())
T.append('\t'.join((a,'ED1','self','self','hand_port','??1CModeStandBase@@UAE@XZ',a,'')))
# CTCBoastingCrowdControl: implicit destructor, deleting destructor thin on the constructor's unit
h_='rebuild/include/engine/CTCBoastingCrowdControl.h'; t=subprocess.run(['git','show','HEAD:'+h_],capture_output=True,text=True).stdout; o=' virtual ~CTCBoastingCrowdControl();\n'; assert t.count(o)==1
open(root+'/'+h_,'w').write(t.replace(o,'#ifndef FABLE_RETAIL_CTCBOASTINGCROWDCONTROL_DTOR_IMPLICIT   // the PDBs flag it compiler-generated: the unit that stores the table makes it\n'+o+'#endif\n'))
a='00784180'; s='??_GCTCBoastingCrowdControl@@UAEPAXI@Z'
open(root+'/'+src(a),'w').write('''// CTCBoastingCrowdControl::`scalar deleting destructor'(unsigned int) -- the destructor expanded (the map at +0x10, then ~CTCBase), operator delete when bit 0 is set
// Leaf: ??_GCTCBoastingCrowdControl@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00784180, 40 bytes.
// Identity: slot 0 of CTCBoastingCrowdControl's vftable 0x0126B3AC (rebuild/manifest/rtti-vtables.tsv); FableWin.pdb lists the deleting destructor in
//   tc_boasting_crowd_control.obj. The body is scalar, so the kind is ??_G.
// Callees: ~map<unsigned __int64, CIntelligentPointer<CThing> > 0x00783FF0, ~CTCBase 0x00686830, operator delete 0x00BFE9BC.
// Implicit destructor (EXTRA_RULES 2026-12-19): compiler-generated in Ego_r.pdb, Ego_d.pdb and FableWin.pdb; it stores no vftable of its own class.
// Option S thin row (owner ruling 2026-11-24): the constructor 0x007837C0 stores the vftable and its unit emits this function with the retail bytes and
//   call targets; it is included below with no code of its own and compiled with that unit's catalog flags.
// Was ?CTCBoastingCrowdControl_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in with a class CTCBase of its own.
#include "../src/compiled/00/78/%s"
'''%os.path.basename(src('007837c0'))); T.append('\t'.join((a,'ED1','self','self','hand_port',s,a,''))); B.append('\t'.join((a,"CTCBoastingCrowdControl::`scalar_deleting_destructor'",'FableWin.pdb')))
# the three clears: text and basis of CLEAR_1/edit.py with its hold lifted
c=open(KK+'CLEAR_1/edit.py').read(); i=c.index("t_=txt('00638e50')"); a0,a1=sys.argv,root; sys.argv=['x',root]
g={'__name__':'x'}; exec(c[:i].replace('a not in LATER+HOLD','a in HOLD'),g); sys.argv=a0; OUT,BA=g['OUT'],g['BASIS']; assert sorted(OUT)==['006daec0','00801570','008015b0'],sorted(OUT)
E={v[0][0]:(s,v[0][1]) for s,v in json.load(open(KK+'CLEAR_1/emitters.json')).items()}
have={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace')}
for a in OUT:
    s,h=E[a]; j=OUT[a].index('#define')
    OUT[a]=OUT[a][:j]+'// Pick-any: %s -- a 51-byte copy in this unit that nothing refers to; the linker keeps its home 0x%s, the 41-byte size form (EXTRA_RULES 2026-12-23, harmless copy; proof in the kit E1_TYPED_1)\n'%(s,h.upper())+OUT[a][j:]
    open(root+'/'+src(a),'w').write(OUT[a]); leaf,kind,mod,name,why,e=BA[a]; T.append('\t'.join((a,'ED1','self','self','hand_port',leaf,a,'')))
    D.append('\t'.join(('replace' if a in have else 'add',a,leaf,'one-source:callee-tree','%s::clear over the _M_erase 0x%s. %s No PDB set lists this STLport instance.%s'%(mod.split('::')[1],e.upper(),why,'; was:'+have[a] if a in have else ''))))
    B.append('\t'.join((a,mod+'::'+name,'descriptive (callee tree)')))
    if man[a]!=(name,mod): M.append('\t'.join((a,mod,name,man[a][0],man[a][1])))
json.dump(dict(rows=['00458994','0073d860','00784180']+sorted(X)+sorted(OUT),T=T,D=D,B=B,M=M),open(KK+'TYPED_1/part_ex.json','w')); print('extra',5+len(OUT),'rows')
