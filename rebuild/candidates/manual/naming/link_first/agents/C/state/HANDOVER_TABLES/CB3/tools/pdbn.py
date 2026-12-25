# pdbn.py KIT [readme]: of the virtual functions the kit declares (table slots that name another function now), how many stand in both PDB name lists and how many in one; `readme` puts the sentence in place of "both PDBs, or the one named in SLOTS.tsv"
import sys,os,re,collections; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
L=os.environ['L'];K=sys.argv[1];D=os.environ['KITS']+'/'+K;os.chdir(os.environ['W'])
rd=lambda f:{l.rstrip('\n').split('\t')[1] for l in open('ghidra_out/'+f) if '\t' in l}
E,F=rd('egor_pdb_names.tsv')|{q for g in('egor_publics_noproc','egor_obj_functions') for l in open(f'ghidra_out/{g}.tsv',errors='replace') for q in l.rstrip('\n').split('\t') if q[:1]=='?'},rd('fablewin_pdb_names.tsv')
def tab(p):
    s,y=DC.read(p); d={}
    for k,i in DC._key(s).items():
        if isinstance(k[2],str) and k[2].startswith('??_7'): d[k[2]]={o:y[j]['name'] for o,j,t in s[i]['rel']}
    return d
O={q for l in open('ghidra_out/egor_obj_functions.tsv',errors='replace') for q in l.rstrip('\n').split('\t') if q[:1]=='?'}
U={l.split('\t')[5] for l in open('ghidra_out/egor_obj_functions.tsv',errors='replace') if l.count('\t')>5}
def und(v):
    q=re.match(r'\?(\w+)@((?:\w+@)+)@',v); return '::'.join(q[2].strip('@').split('@')[::-1]+[q[1]]) if q else v
n=collections.Counter(); one=[]; Fo=[]; AL=[]
for a in open(D+'/rows.txt').read().split():
    p=f'{L}/b/{K}/_work/obj/{a}'
    if not os.path.exists(p+'.new.obj'): continue
    h,w=tab(p+'.head.obj'),tab(p+'.new.obj')
    for t,x in w.items():
        for o,v in x.items():
            u=h.get(t,{}).get(o)
            if v!=u and not v.startswith('??_E') and not v.startswith('??_G'): k=('E' if v in E else 'e' if und(v) in U else '')+('F' if v in F else ''); n[k]+=1; k=="F" and Fo.append(v); k=='' and one.append((a,v)); k=='EF' and AL.append(v)
print(K,dict(n),one[:5])
if "list" in sys.argv: print("\n".join(sorted(Fo)))
if 'readme' in sys.argv:
    r=D+'/README.md'; t=open(r).read(); T=sum(n.values()); assert not n[''] and set(n)<={'EF','eF','F','E'},n
    s=f"- Names: all {T-n['E']} declared functions stand in FableWin.pdb with exactly this symbol. Ego_r.pdb has {n['EF']} of them with the same symbol"+(f": {sum(v in O for v in AL)} in `egor_obj_functions.tsv` and {sum(v not in O for v in AL)} more only in `egor_pdb_names.tsv`" if any(v not in O for v in AL) else " (`egor_obj_functions.tsv`)")+"; "+(f"for {n['eF']} it has the same class and function name (`egor_obj_functions.tsv`), but the release build folded equal bodies and the list gives the symbol of another function there" if n['eF'] else '')+(f"; {n['F']} stand in FableWin.pdb only (one PDB)" if n['F'] else "; none stands in one PDB only")+(f"; {n['E']} in Ego_r.pdb only (one PDB)" if n['E'] else '')+"."
    t,k=re.subn(r"- Names: (?:both PDBs, or the one named in RS1 `SLOTS\.tsv`\.|(?:of the )?\d+ .*?names the source of each\.)",lambda m:s,t,count=1); assert k==1; open(r,'w').write(t)
