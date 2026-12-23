"""inputs.py : (worktree root, clean) the kit's hand files from pairs.txt, thin.tsv and rows.txt"""
import os,re,glob
I=os.path.dirname(os.path.abspath(__file__)); K='NE3_MORPHABLE_1'; F=os.environ['L']+'/fa/'
rows=open(I+'/rows.txt').read().split(); thin=dict(l.split() for l in open(I+'/thin.tsv'))
H={'00c17b10':('PKCTRMorphable','~PKCTRMorphable'),'00c185b0':('PKCTRMorphable','PKCTRMorphable'),'00c18a20':('PKCTRMorphable',"`scalar deleting destructor'"),'00c17ad0':('PKCContainer_00c17b70','~PKCContainer_00c17b70'),'00c17af0':('PKCContainer_00c17b70',"`scalar deleting destructor'")}
lf={a:open(F+a+'.leaf').read().split() for a in H}
def leaf(a):
    if a in H: return lf[a][1]
    import sys; sys.path.insert(0,I); import edit
    if a in edit.LEAF: return edit.LEAF[a]
    t=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read(); return re.search(r'^// Leaf: (\S+)',t,re.M)[1]
T={'??1PKCTRMorphable@@UAE@XZ':'00c17b10','??0PKCTRMorphable@@QAE@J@Z':'00c185b0','??0PKCTRRedblackTree@@QAE@PAUPKCTRAllocator@@@Z':'00c194f0','??0PKCTRArray@@QAE@I@Z':'00c32ba0','??1PKCContainer_00c17b70@@UAE@XZ':'00c17ad0','??_7PKCTRMorphable@@6B@':'012b2dec','??_7PKCContainer_00c17b70@@6B@':'012b2db0','?g_pfnAssertHook@@3P6IXPBD@ZA':'0143bb2c'}
P={}
for l in open(I+'/pairs.txt'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and not q[2].startswith('$T') and (q[2],q[3]) not in P.setdefault(q[0],[]): P[q[0]].append((q[2],q[3]))
own=[a for a in rows if not a.startswith('0121')]; out=[]
for a in own:
    if a in H: out.append((a,lf[a][0],lf[a][1],a))
for a in own:
    for o,n in P.get(a,[]): out.append((a,o,n,T.get(n,'-')))
    if a in('00c19250','00c19660'): out.append((a,'??_7PKCContainer_00c17b70@@6B@','??_7PKCContainer_00c17b70@@6B@','-'))
for f,p in sorted(thin.items()):
    if not f.startswith('0121'): continue
    q=([tuple(lf[p])] if p in H else [])+P.get(p,[]) or [('??_7PKCContainer_00c17b70@@6B@','??_7PKCContainer_00c17b70@@6B@')]
    out+=[(f,o,n,'-') for o,n in q]
def w(n,h,L): open(I+'/'+n,'w').write('\t'.join(h.split())+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w(K+'.tsv','address family kind side route target_spelling owner_rows flags',[(a,'NE4','self','self','hand_port',leaf(a),a,'') for a in own])
w('HAND.tsv','owner old new target',out)
why={'00c17b10':'deletes the container held at +4; stores table 0x012B2DEC, whose 14 other slots are landed as PKCTRMorphable','00c185b0':"makes the container held at +4 (tree or array); stores table 0x012B2DEC and logs as .\\PKCTRMorphable.cpp",'00c18a20':'slot 14 of table 0x012B2DEC: calls 0x00C17B10, then operator delete','00c17ad0':'empty destructor of the container interface: stores table 0x012B2DB0 (_purecall in slots 0 to 13)','00c17af0':'slot 14 of table 0x012B2DB0: stores that table, then operator delete'}
desc={l.split('\t')[0] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace')}; assert not desc&set(H)
w('DESCRIPTIVE.tsv','action address symbol basis note',[('add',a,lf[a][1],'style','libpk, no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '+why[a]) for a in sorted(H)])
w('LABELS.tsv','address name evidence',[(a,'%s::%s'%H[a],'descriptive (libpk, no PDB or RTTI): '+why[a]) for a in sorted(H)])
man={l.split('\t')[0]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace') if l[:8] in H}; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now',[(a,H[a][0],H[a][1],man[a][0],man[a][1]) for a in sorted(H)])
w('CATALOG_EDITS.tsv','address field old new',[(a,'Module',re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1],H[a][0]) for a in sorted(H)]+[(a,'CompilerFlags','-','/O2 /Oy /W3 /EHsc') for a in('00c17ad0','00c17af0','00c18a20')])
w('HOME_CHANGE.tsv','address from to rule',[('00c17ad0','NODUPLICATES','ANY','inline-dtor header opt-in (EXTRA_RULES, confirmed form); coordinator 2026-12-23, dcca8461b7')])
st={'00c17b10':'split_unknown','00c185b0':'split_unknown','00c18a20':'agree_unverified','012b2dec':'split_fixable'}
w('EXPECTED_MOVES.tsv','address from to',[(a,s,'agree_descriptive') for a,s in sorted(st.items())]+[('01211f10','agree_unverified','agree_std')]+[(a,'standin','agree_std') for a in('01211ffb','01212003','0121200e','01212019')])
print(len(own),'rows',len(out),'hand lines')
