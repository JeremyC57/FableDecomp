"""README_draft.md of E4_CALLS_2 from HAND.tsv and rows.txt (the rows that are in)"""
import os,subprocess,collections,re
E=os.environ['KEEP']+'/CALLS_2/'; R=open(E+'rows.txt').read().split(); S=set(R); H=[l.rstrip('\n').split('\t') for l in open(E+'HAND.tsv')][1:]
X=lambda a:'0x'+a.upper()
def u(n):
    if n.startswith('_'): return n
    o=subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    o=re.sub(r'\b(public|private|protected): |__thiscall |__fastcall |__cdecl |\b(class|struct|enum) ','',o); o=re.sub(r'`anonymous namespace\'|\?A0x\w+','(anonymous)',o); return (o if len(o)<115 else o[:112]+'...').replace('|','\\|')
own=[h for h in H if h[0]==h[3]]; cal=[h for h in H if h[0]!=h[3]]; inc=lambda *a:[x for x in a if x in S]
T=['# E4_CALLS_2: %d rows call functions and read variables by their original names'%len(R),'','Built at BASE with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.','',
"**Problem.** These rows call a function or read a variable under a made-up name, or have a made-up own name, although the PDBs have the original. A linker then sees two names for one address.",'',
'**Change.** Each line below takes the PDB name, through the shared class where one exists. For each line the address in Fable.exe was read again: it is the address in the table.','',
'| | |','|---|---|','| rows | %d |'%len(R),'| rows that change their own name | %d |'%len(own),'| calls and variables renamed | %d, at %d addresses |'%(len(cal),len({h[3] for h in cal})),'']
if own:
    T+=['## Own names','| row | name at HEAD | now |','|---|---|---|']+['| %s | `%s` | `%s` |'%(X(o),u(a),u(b)) for o,a,b,t in own]+['']
    if '00ae8810' in S: T+=['0x00AE8810 is `Save` and not `GenerateHeaderFile`: its first argument goes to `CCharString::SaveToFile(CAFile&)` (0x0099E5F0), and its only caller is the function at 0x00AE8D50, which opens that file.','']
    if inc('0122a4d0','01229270'): T+=['The `_$E2` rows are exit destructors, which the compiler writes for a static variable. Each is now a thin row that includes the row of the initializer, where the variable is defined (the form of 0x0122A9E0).'+(' 0x01223D20 defines `CThreadedFile::Manager` under its PDB name.' if '01223d20' in S else ''),'']
P=[]
if '00419680' in S: P.append('- 0x00419680 `CBulletTimeManager::IsBulletTimeActive`: both PDBs have it in main_game_component.obj, the class\'s own functions in bullet_time_manager.obj; Fable.exe expands it at 0x005DC260, 0x0073A6B1 and 0x007EA302. The five landed objects that write a copy (0x0051EAB0 0x005DC230 0x0073A690 0x007EA580 0x007EA2F0) were compared with the new home: identical.')
if '00b31d10' in S: P.append('- 0x00B31D10 `CEngineInternalPrimitiveBase::SetCurrentInterpolateInfo`: FableWin.pdb has it in Engine_Primitive_Renderer.obj; Fable.exe expands it at 0x00B3270C. The copy of 0x00B32660 is identical to the new home. It is a rename too: at HEAD the row has a made-up name of a class `CBlock112`.')
if P: T+=['## Homes that become pick-any (HOME_CHANGE.tsv, on the MAY list)']+P+['Both bodies come from the shared header now; a helper that takes the address makes the compiler write the copy. The helper is scaffolding and marked so in the row.','']
T+=['## Per line','| row | name at HEAD | now | Fable.exe |','|---|---|---|---|']+['| %s | `%s` | `%s` | %s |'%(X(o),u(a),u(b),X(t)) for o,a,b,t in cal]+['']
if os.path.exists(E+'others.md'): T+=[open(E+'others.md').read().rstrip(),'']
if os.path.exists(E+'notes.md'): T+=[open(E+'notes.md').read().rstrip(),'']
T+=['## Landing','- Queue subject: `land: %d rows call functions and read variables by their original names (E4_CALLS_2)`'%len(R),'- Body: `The rows use the names of the PDBs, through the shared classes. %d of them get their own original name. No function byte changes.`'%len(own)]
open(E+'README_draft.md','w').write('\n'.join(T)+'\n'); print(len(T),'lines')
