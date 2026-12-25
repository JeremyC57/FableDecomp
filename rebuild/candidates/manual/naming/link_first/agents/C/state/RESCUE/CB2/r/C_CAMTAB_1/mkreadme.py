import re,sys,collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; M=L+'r/C_CAMTAB_1/'
rows=open(M+'in.txt').read().split(); u=lambda a:'0x'+a.upper(); h8=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def tabs(k):
    D={}
    for a in rows:
        f=M+'vt6/%s_%s.txt'%(k,a); cur=None
        if not os.path.exists(f): continue
        for l in open(f):
            m=re.match(r'\S+\.obj (\?\?_7\S+) retail (\w+) slots (\d+) (\w+)',l)
            if m: cur=(a,m[2].lower()); D[cur]=[m[1],int(m[3]),m[4],0]
            elif cur and re.match(r'\s+\d+ BAD',l): D[cur][3]+=1
    return D
H,N=tabs('head'),tabs('now')
import subprocess
W=S+'wt_cb2_g'
dem=lambda t: subprocess.run(['c++filt'],input=t,capture_output=True,text=True).stdout.strip()
def nm(t):
    t=t[4:-4]; t=re.sub(r'^\?\$CPhysicsLeaf@.*ForceModelGotoOutsideSimple.*','CPhysicsLeaf&lt;.., CPhysicsForceModelGotoOutsideSimple, CPhysicsCoordCartesian&gt;',t); t=re.sub(r'^\?\$CPhysicsLeaf@.*','CPhysicsLeaf&lt;.., CPhysicsForceModelRigid, CPhysicsCoordRigid&gt;',t)
    return re.sub('@$','',t.replace('@NCameraModes','')).replace('?$CIntelligentPointer@$$CBVCThing@@','CIntelligentPointer&lt;const CThing&gt;').replace('?$CIntelligentPointer@VCThing@@','CIntelligentPointer&lt;CThing&gt;')
ad=sorted({k[1] for k in N}); GH={k[1] for k in H}-set(ad)
print('tables now',len(ad),'at HEAD but not now',GH)
out='| Table | Class | Slots in Fable.exe | Slots at HEAD | Slots now | Rows that write it now |\n|---|---|---|---|---|---|\n'
for x in ad:
    r=[a for a in rows if (a,x) in N]; hr=[a for a in rows if (a,x) in H]; assert all(N[a,x][2]=='OK' for a in r),x; sl={N[a,x][1] for a in r}; assert len(sl)==1
    if 'CIntelligentPointer' in N[r[0],x][0]: ptr=globals().setdefault('ptr',[]); ptr.append((x,nm(N[r[0],x][0]),len(hr),len(r))); continue
    out+='| %s | %s | %d | %s | %d | %s |\n'%(u(x),nm(N[r[0],x][0]),*sl,', '.join(map(str,sorted({H[a,x][1] for a in hr}))) or 'not written',*sl,' '.join(map(u,r)) if len(r)<12 else '%d rows'%len(r))
print(out); print(ptr)
nt=out.count('\n')-2
HN=[l.rstrip('\n').split('\t') for l in open(M+'HAND0.tsv') if l.strip()]
ren='| Row | Name before | Name now |\n|---|---|---|\n'+''.join('| %s | `%s` | `%s` |\n'%(u(q[0]),q[1],q[2]) for q in HN)
lc=[l.rstrip('\n').split('\t') for l in open(M+'lcl.tsv')]
npl='| Row | Local classes at HEAD that are gone |\n|---|---|\n'+''.join('| %s | %s |\n'%(u(q[0]),q[1]) for q in lc if q[1]!='-')
kept=[(q[0],q[2]) for q in lc if q[2]!='-']; assert [k[0] for k in kept]==['00636e90','00715a70'],kept
gone=[l.rstrip('\n').split('\t') for l in open(L+'extra/C_CAMTAB_1/VT_GONE.tsv')][1:]
gt='| Row | Table at HEAD | Row that writes it now | Its table there |\n|---|---|---|---|\n'+''.join('| %s | `%s` | %s | `%s` |\n'%(u(q[0]),q[1],u(q[2]),q[3]) for q in gone)
sys.path.insert(0,L+'tools'); import swlist
sw,new=swlist.swl('C_CAMTAB_1'); by=collections.defaultdict(list)
for x,m,r in sw: by[m].append(x)
allh=sorted('engine/'+os.path.basename(f) for f in glob.glob(M+'inc/engine/*.h')); old=[x for x in allh if x not in new]
nosw=[x for x in old if x not in {q[0] for q in sw}]
assert not nosw; print('headers',len(allh),'new',len(new),'old without a new switch',nosw)
swt='| Switch | Headers | What it does |\n|---|---|---|\n'; TXT={
'FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR':'the constructors of the leaf class and its parts',
'FABLE_RETAIL_NCAMERAMODES_CCAMERAPOINTMODEBASE_DTOR_INLINE':'the destructor with its body in the class, for the deleting destructor 0x0056E2F0 that has it expanded',
'FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL':'the whole virtual list of the camera modes',
'FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS':'the constructors of the script modules',
'FABLE_RETAIL_NCAMERAMODES_CSIMPLEPOINTBASE_CTOR_INLINE':'the constructor with its body in the class, for its own row 0x00873A10'}
for m in sorted(by): swt+='| %s | %s | %s |\n'%(m,', '.join(sorted(set(by[m]))),TXT[m])
A=' '.join(open(M+'A_1411.txt').read().split()); q=A[A.index('- **I read it:**')+2:A.index('- **What has to hold')].strip()

open(M+'readme.txt','w').write(f"""[title]
the class tables of the camera modes and camera script modules are whole
[intro]
Account C link-first kit, from A's list of wrong and short class tables (group CAMERA). No function changes: every row's own bytes are Fable.exe's before and after.
[more]
**Not a plain rename.** The rows wrote the class tables of the camera code too short, or with a wrong name in a slot: each row had its own small copy of a class, mostly with one virtual function. A call through a missing slot would read the bytes behind the table. The classes now come from the shared headers, with every virtual function in the order of the PDBs.

**Tables, slots before and after.** The length was read in Fable.exe, up to the next word that is no code address. All {nt} tables now have Fable.exe's length and Fable.exe's function in every slot:

{out}
The one-slot tables 0x01237F1C and 0x01238C6C of CIntelligentPointer&lt;const CThing&gt; and CIntelligentPointer&lt;CThing&gt; are right too. No wrong table line of HEAD stays in any row. 0x007187C0 wrote 0x01237F1C at HEAD under the name `??_7CIntelligentPointer@@6B@`, which HEAD binds to eleven addresses; it writes the same table now under its own name, with the one slot that Fable.exe has.

**Tables that a row no longer writes** (VT_GONE.tsv). Each is written whole by a row of this kit, or by the landed row 0x00A01C50:

{gt}
**0x0056E2F0 has a line in VT_ACCEPT.tsv.** At HEAD its object also held the table `??_7CIntelligentPointer@@6B@`, a name that HEAD binds to eleven addresses, so the table check cannot say which one was meant. A read the case (2026-12-25 14:11 UTC): "{q}" VTBETTER_0056e2f0.txt has this one STOP line and no other, and no table line of the row stays wrong.

**Renamed homes.** {len(HN)} functions take the name that the PDBs have; namespace, access, parameter types or the kind of function were wrong or made up:

{ren}
- 0x0056D6E0 is not the destructor of a pair of CMusicManager, as HEAD says. It destroys two lists at +0x24 and +0x28, where Ego_r.pdb and FableWin.pdb have the members Attractors and IncidentalAttractors of NCameraModes::CPhysicsState. Both class records hold ~CPhysicsState, marked as written by the compiler, and ~CBase (0x0056E0E0) expands the body twice.
- 0x0056CF20 had three names at HEAD: dtor_0056cf20 at its home, Release_0056cf20 in 0x0056D6E0 and ~CAttractorList in 0x0056E0E0. Home and callers now have the one name of the destructor of list&lt;pair&lt;C3DVector, float&gt; &gt;.
- 0x008AAE80 and 0x008AAEF0: the third value is a `float&` in FableWin.pdb, HEAD had a const one, and 0x008AAEF0 takes a CThing* first, not a void*.
- 0x00851ED0 writes no table. It is here because three constructors of the kit call it: they use the PDB name now, with the namespace and private access, and the home must have the same name. Its parameters, and those of the three constructors, have the names that the two PDBs hold in the records of these four functions' parameters: start_look_at, end_look_at, start_pos, end_pos, world_frames, fov. The code of 0x00851ED0 agrees: it stores the first argument in LookAtPos (+0x6C) and the third in StartPos (+0x78).

**One line of the catalogue changes** (ORACLE_EDITS.tsv, rebuild/oracles/auto-re-candidates.tsv): the entry of 0x0085CA40 had the made-up name CPhysicsLeaf_0085ca40. The right one is NCameraModes::CPhysicsLeaf&lt;CPhysicsTargetModelGoTo, CPhysicsForceModelRigid, CPhysicsCoordRigid&gt;: the RTTI name of the class table 0x01276AEC, which this function writes, and the name of the deleting destructor in Ego_r.pdb and FableWin.pdb.

**Homes that go from strong to pick-any** (HOME_CHANGE.tsv; all six are on A's list): 0x007187C0, 0x008AAE80, 0x008AAEF0, 0x0056D6E0, 0x0084FCF0 and 0x0056E2D0. The first three are constructors written in the class: FableWin.pdb has them in the objects of their users, tc_scripted_control.obj and game_script_interface_actions.obj, while the other functions of these classes stand in cm_scripting_controls.obj, and the user has the constructor expanded (0x007165C7 in 0x00715A70, 0x00892C50 in 0x00892C20, 0x00892B8B in 0x00892B50). The fourth is the destructor that the compiler makes. 0x0084FCF0, the constructor of CPhysicsTargetModelGoTo with the two references, is written in the class: the leaf constructors of two source files have it expanded, 0x00850580 (cm_camera_point_base.obj in both PDBs) and 0x0085C950 (cm_move_on_cylinder.obj, where FableWin.pdb has 0x0084FCF0 too). Fable.exe's RTTI has CPhysicsTargetModelGoTo as a base of the classes of the tables 0x01275974 and 0x01276AEC, and the two constructors set the members at +4 and +8 themselves and call no base constructor. The table 0x01275918 is stored in 0x0084FCF0 only, since the store in the leaves is overwritten and dropped. 0x0056E2D0, the destructor of CCameraPointModeBase, is written in the class: FableWin.pdb has it in game_camera_manager.obj, but the class's functions Update, OnInit and OnDie in cm_camera_point_base.obj. Ego_r.pdb has no entry for it; there the class table, GetDefaultFOV and GetLookDirection come from tc_boast_ui.obj and the deleting destructor from game_camera_manager.obj. So two builds took the inline functions of the class from two users, and neither from cm_camera_point_base.obj. The deleting destructor 0x0056E2F0 has it expanded. 0x0056CF20 and 0x00874CC0 become pick-any too: they are destructors of the list template, which the compiler makes in every object that uses them.

**The constructor 0x0069DFE0 stays strong.** FableWin.pdb has CScriptedControl's constructor in game_camera_manager.obj, the object of its user CGameCameraManager::PreloadScriptedCamera (0x00699B00), and no expansion of it exists in Fable.exe. So it is declared in the class and written in the file of 0x00699B00; the rows 0x0069DFE0 and 0x0069E700 include that file and add no code.

**Local classes replaced by shared headers.** 0x00636E90 keeps {kept[0][1].replace(' ',' and ')}, and 0x00715A70 keeps {kept[1][1].replace(' ',', ')}. All other local classes go:

{npl}
**Headers.** {len(new)} new ones: {', '.join(new)}. {len(old)} edited ones. Every edit stands behind a new switch that is off by default, so no other row changes:

{swt}
**Tests.** Two tests change. 0x0056E2D0 now gives empty bodies to the functions that the whole table names, or it could not be linked. The test of 0x00852E10 names three more functions of the table of CScriptModuleBase that must never be called, for the same reason. Both check the same as before. Every row's test was run with the new text and passes.

**Scaffold classes** (`local_models.py`, two REVIEW lines). CReference in 0x0056E2F0 is there because the destructor it has to call is protected, and CSimplePoint in 0x00873A10 because CSimplePointBase is abstract. Both derive from the shared class, stand in the file's unnamed namespace, stand for no class of Fable.exe, carry the mark `// Fidelity: scaffolding, not retail` and are never called. CSimplePoint is `__declspec(novtable)`: without that, its constructor would write a class table that Fable.exe does not have.

**0x00852E10** (the constructor of CScriptModuleFOVZoomStayRelative) has one more switch of the shared header. Its object holds a copy of ~CScriptModuleFOVZoom that nothing uses; at HEAD the copy calls ~CScriptModuleBase, while the home 0x00854380 has it expanded. The home gets that name here, so the copy has to be the same, and with the switch it is.
[open]
- 0x00636E90 and 0x00715A70 keep the local classes named above, as at HEAD.
[subject]
land: the camera modes and the camera script modules have whole class tables
[body]
Eighty-four rows wrote or used the tables of the camera classes with their own small copies of these classes, so that the tables were short. The classes now come from the shared headers, and all {nt} tables have Fable.exe's length and functions. {len(HN)} functions get their PDB names. No function changes.
[checks]
CHECKS?
""")
