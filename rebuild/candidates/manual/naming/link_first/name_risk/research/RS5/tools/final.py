"""final.py: writes the hand-back files from work/edits.pkl"""
import sys; sys.argv=['x']
import uselist
from make_edits import *
from uselist import conflicts
assert not conflicts(RN)
ALLB=lambda a: 'B:'+BLINE[a] if isinstance(BLINE,dict) and a in BLINE else who(a)
ORDER=['done at HEAD','class of the table','libpk visitors','libpk typed lists','variables: thin rows','own destructors','link-only names','companion names','retail destructors','typed names','deleting destructors','pointer tables','calls by hand','static pairs','variables by hand','one unit']
# no edit of an open B line
for e in E: assert not(e[1]=='auto_respell' and e[5] in BLINE and not e[0].startswith('variables')),e
dropped=[e for e in E if e[5] in BLINE and e[0].startswith('variables')]
key=lambda e:(e[1]!='auto_respell',ORDER.index(e[0].replace('NE4: ','')),e[0].startswith('NE4'),-len(set(e[8])),e[5])
E.sort(key=key)
# each input entry is counted once: at the last edit that touches it (it closes when all its edits are done)
last={}
for k,e in enumerate(E):
    for x in e[8]: last[x]=k
for k,e in enumerate(E): e[8]=sorted(set(e[8]),key=lambda s:(s[0],int(s[1:]))); e[7]=sum(last[x]==k for x in e[8])
closed=[x for x in last if last[x] is not None]
want={'C%d'%i for i,v in CD.items() if v[0] in('auto','hand')}|{'S%d'%s for s,v in SC.items() if v in('auto','hand')}|{'V%d'%k for k in VS}
extra=set(last)-want
for k,e in enumerate(E): e[7]=sum(last[x]==k and x in want for x in e[8])
assert want<=set(last),sorted(want-set(last))[:5]
assert sum(e[7] for e in E)==len(want)
W1=lambda p,h,r: open(ME+'/'+p,'w',encoding='utf-8',errors='replace').write('\t'.join(h)+'\n'+''.join('\t'.join(re.sub(r'[\t\n\r]+',' ',str(x)) for x in l)+'\n' for l in r))
W1('EDITS.tsv',['group','method','file_or_row','old','new','retail_address','evidence','closes','entries','ready_file','claim'],[e[:8]+[' '.join(e[8]),e[9],who(e[5]) if e[5] else ''] for e in E])
# balance
W1('ENTRIES.tsv',['entry','class','group','right_name','note'],[('C%d'%i,v[0],v[1],v[3] or '',v[4]) for i,v in sorted(CD.items())]+[('S%d'%s,SC[s],SH[s][0][:200],'',' '.join('%s:%s'%(a,rowstate(a,SH[s][0])[0]) for a in SH[s][2])) for s in sorted(SC)]+[('V%d'%k,VS[k],V[k][0],'',V[k][2][:120]) for k in sorted(VS)])
# groups
RISK={'companion names':'name only; USES in the same kit','done at HEAD':'none','pointer tables':'none seen: 244 of 244 rows equal after the edit; tables and pointer copies change name only','own destructors':'the class model gets one declaration; the pick-any deleting destructors call another function: 130 of 130 rows and 134 of 136 copies equal','libpk visitors':'a base class with inline destructor is added: 13 of 13 equal; a base without an inline constructor changes bytes under auto_inline(off)','libpk typed lists':'one class level is added: 14 of 14 equal','class of the table':'name only','retail destructors':'real STLport templates replace stand-in classes; 91 of 100 tree rows equal. The uses in USES.tsv must change in the same kit','deleting destructors':'the row changes its own identifier; equal. 28-byte forms need #pragma optimize("s",on)','typed names':'template bodies from the shared headers; hand rows: inline budget and register order','link-only names':'name only','variables: thin rows':'the row is compiled with the owner\'s flags; an owner edit regrades its includers; the owner needs a full Leaf line (s_unit_check)','calls by hand':'the caller\'s type changes: argument passing and inlining must be compared','static pairs':'the initializer must define the real class with its inline destructor','variables by hand':'as static pairs; extern declarations can change nothing but the name','one unit':'whole files join: inlining of the static functions changes'}
FIRST={'companion names':'same kit as the rows that call them (retail destructors, typed names)','retail destructors':'USES.tsv rows of the same address in the same kit','deleting destructors':'retail destructors of the same class','class of the table':'closes C21 C26 C33 only together','calls by hand':'names of the called rows','variables by hand':'static pairs (same rows)','own destructors':'rows that get the called name: 00456FD8, 00458A4F (B), 004E3C6E, 00781CE0, 0077EE70, 0066A4F0','libpk typed lists':'the D1 rows of 0x00C2xxxx (retail destructors), whose new names the patches use'}
RN_=collections.Counter(); g=[]
uses=[l.split('\t') for l in open(ME+'/USES.tsv').read().split('\n')[1:] if l]; ub=collections.defaultdict(list)
for u in uses: ub[u[0]].append(u)
for o,m in [(o,m) for m in('auto_respell','hand') for o in ORDER]:
    for pre in('','NE4: '):
        if 1:
            l=[e for e in E if e[0]==pre+o and e[1]==m]
            if not l: continue
            files={f for e in l for f in e[2].split()}; us={u[3] for e in l for u in ub.get(e[5],()) if u[7]=='no'} if o!='own destructors' else set()
            cl=collections.Counter(re.sub(r':.*','',who(f)) for f in {e[5] for e in l if e[5]} if f in src)
            g.append((pre+o,m,sum(e[7] for e in l),len(l),len(files),len(files|{src.get(u,u) for u in us}),RISK[o],' '.join('%s %d'%x for x in cl.items()),FIRST.get(o,'')))
W1('GROUPS.tsv',['group','method','closes','edits','files_touched','rows_to_recompile_with_uses','risk','claims','must_come_first'],g)
# proven
pr=[]
for (gg,a),v in sorted(PV.items()): pr.append((a,gg,v[0],v[1],v[2],v[3],v[4]))
for a,v in sorted(TR.items()): pr.append((a,'tree','retail template file',{'equal':'yes'}.get(v[0],'yes' if v[0].startswith('callee') else 'no'),v[0],str(v[1])[-200:],'rows/%s.cpp'%a))
for a,v in sorted(IP.items()): pr.append((a,'iptr','typed pointer table',v[0]=='auto' and 'yes' or 'no',v[4] if len(v)>4 else '',v[1] or ' '.join('%s -> %s'%z for z in (v[2] or {}).items()),'patches/%s.iptr.diff'%a if v[0]=='auto' else ''))
pr=[x[:6]+(x[6] if x[6] and os.path.exists(ME+'/'+x[6]) else '',) for x in pr]
W1('PROVEN.tsv',['row','proof','edit','compiled','own_function','other','ready_file'],pr)
# open
op=[('C%d'%i,Q[i][3],Q[i][4],v[4]) for i,v in CD.items() if v[0]=='open']
WHAT={'006a2ba0':'the class of the source pointer: a caller, or the order of the converting constructors in FableWin','0080dec0':'as 006a2ba0','0080e1a0':'as 006a2ba0','006d4d10':'as 006a2ba0 (between the functions of CTCFollowed)','004b6830':'which class (no caller): the PDB order of quest_manager.obj','006c4ce0':'as 004b6830, opinion files','0080def0':'the second type of the pair: the neighbours use long; a PDB instance with another type','00a2d050':'a reader of the set (none calls it)','00514620':'the key type: the landed insert_unique 0x00514xxx says char, the caller CWorldMap::GetSoundThemesUsedInCurrentRegion passes set<unsigned long>; but _Rb_tree<unsigned long> is 0x004D0740 and _Rb_tree<char> is 0x00999E50','005159e0':'as 00514620'}
rowsopen=[]
for s,(n,_,rs) in enumerate(SH):
    for a in rs:
        st=rowstate(a,n)
        if st[0]=='open': rowsopen.append(('S%d'%s,a,n[:150],st[2],WHAT.get(a,'')))
q5=[('Q1','','owner','File statics and anonymous-namespace types whose name is right on both sides (48 entries of CALLS): does "one retail object = one unit" (Option S) apply to all of them now, or do they wait?','Proposal: wait. The build has one storage and one function for each today; join them when the file is worked on.'),
('Q2','','owner','Equal code, several addresses, no caller and no PDB instance: which one keeps the proven name?','Proposal: the called one; if none is called the lowest address; the others get a link-only name with the address. 11 rows here keep a name by this choice (marked "choice, not proof").'),
('Q3','','owner','Deleting destructors of classes without RTTI: a real `??_G` would make VC write a wrong table copy.','Proposal: keep the landed form ScalarDeletingDestructor_<addr>, count it as link-only (123 rows here).'),
('Q4','','owner','libpk classes: one class name per table (CVtable_<addr>) or the meaning (typed list of X)?','Proposal: CVtable_<addr> now, because tables and destructors already say it; rename per class later with one respell each.')]
W1('OPEN.tsv',['entry','address','name_now','reason','what_would_settle_it'],[(a,b,c,d,'settled when the rows below are') for a,b,c,d in op]+rowsopen+q5)
# for B
fbx=[]
PL=collections.defaultdict(list)
for p in (1,2,3,4):
    for r in tsv(BP+'/PLAN%d.tsv'%p): PL[r[0]].append(r[2])
for r in tsv(BP+'/FINISHED.tsv'): PL[r[0]].append(r[5])
callers={}
for i in Q:
    if Q[i][3]: callers.setdefault(Q[i][3],[]).append((i,Q[i][4]))
CONF={'0043ffa0':'conflict: two callers pass different pointer types (00438570 a CPlayerGuiDef, 00665510 a CHeroAbilityDef); GetDef<CCreatureAbilityDef> (FableWin only) fits neither. Keep GetDef_0043ffa0 or settle by the caller'}
HINT={'0099a0f0':'~set<char> or its ~_Rb_tree: 0x00999E50 frees the nodes of CAFile::DebugReadOnlyDrives (set<char>, PDB)','00923cb0':'not CTCShotDefinitionBase::IsToDie: that is 0x007BED10; this one reads +0x34','0098d910':'map of CShaderStats: key pair<CCharString,CCharString>','0098dbe0':'as 0098d910, the upper of the two (~map above ~_Rb_tree in 58 of 58 pairs)',
'00936860':'converting constructor from CThingDeadCreature*?: placed among the dead-creature functions; FableWin has U = CThing, CThingAICreature, CThingCreatureBase, CThingDeadCreature, CThingObject, CThingPlayerCreature','00910bb0':'U = CThingCreatureBase or CThingObject by its neighbours'}
def verdict(a):
    b=[x for x in dict.fromkeys(PL.get(a,())) if x]; m=callers.get(a,[])
    if a in CONF: return 'conflict',CONF[a]
    if not b: 
        return 'no plan of B',('the callers say '+m[0][1]) if m else 'no caller; only the pattern (equal code) is known'
    if any(bl(x)==bl(y) for _,x in m for y in b): return 'agree','B gives the row the callers\' name'
    if any(bl(selfn.get(a,''))==bl(y) for y in b): return 'agree','the row name stays, the callers change'
    if not m: return 'not contradicted','no use names it'
    cs=list(dict.fromkeys(x for _,x in m)); inp=lambda n: '/'.join(sorted(pdb.get(bl(n),()))) or 'no set'
    w='callers\' spelling is in a PDB set and the name of B is not: ' if any(pdb.get(bl(x)) for x in cs) and not any(pdb.get(bl(y)) for y in b) else 'B\'s name is in a PDB set, the callers must take it: ' if any(pdb.get(bl(y)) for y in b) else 'neither is in a PDB set: '
    return 'differs from the callers',w+'callers '+' | '.join('%s [%s]'%(x,inp(x)) for x in cs[:3])+' ; B '+' | '.join('%s [%s]'%(y,inp(y)) for y in b[:2])
for a in sorted(HOT): v=verdict(a); fbx.append((a,'the 185',v[0],selfn.get(a,''),' | '.join(dict.fromkeys(PL.get(a,()))),v[1]+('; '+HINT[a] if a in HINT else ''),' '.join('C%d'%i for i,_ in callers.get(a,()))))
hs=set(HOT); seen=set()
for a,w,ev in fb:
    if a in hs or not a: continue
    if (a,w) in seen: continue
    seen.add((a,w)); fbx.append((a,'row of a B plan or claim','finding',selfn.get(a,''),' | '.join(dict.fromkeys(PL.get(a,()))),w+('; '+ev if ev else '')+('; '+HINT[a] if a in HINT else ''),' '.join('C%d'%i for i,_ in callers.get(a,()))))
W1('FOR_B.tsv',['row','why_here','verdict','row_name_now','name_in_B_plans','what_I_found','entries'],fbx)
# curve
tot=len(want); cum=0; cur=[]
srt=sorted(E,key=lambda e:-e[7]); 
order_c=[]; 
for k,e in enumerate(E,1):
    cum+=e[7]
    if k in(25,50,100,200,300,400,500,600,879,1000,len(E)): cur.append('%d:%d%%'%(k,100*cum//tot))
au=sum(e[7] for e in E if e[1]=='auto_respell')
print(len(E),'edits; entries to close',tot,'curve in file order',cur); print('auto edits',sum(e[1]=='auto_respell' for e in E),'hand',sum(e[1]=='hand' for e in E),'extra',len(extra),[x for x in extra][:5])
print('verdicts',collections.Counter(x[2] for x in fbx),len(fbx)); print('proven',len(pr),collections.Counter(p[4] if p[4]=='equal' else 'other' for p in pr)); print('open rows',len(rowsopen),len(op))
for r in g: print(*r[:6],r[7],sep=' | ')
