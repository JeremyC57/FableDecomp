import os,sys
# selfs.py KIT : where the names of a kit's functions stand (PDBs, DESCRIPTIVE.tsv, HEAD), and descriptive names that a PDB has
S=os.environ['S'];K='rebuild/candidates/manual/naming/link_first/agents/C/kits/%s/'%sys.argv[1]
pub=set(l.rstrip('\n') for l in open(S+'/oc/pub.txt',encoding='latin1'))
desc={l.split('\t')[1]:l.split('\t')[2:] for l in open(K+'DESCRIPTIVE.tsv').read().split('\n')[1:] if l} if os.path.exists(K+'DESCRIPTIVE.tsv') else {}
head={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv').read().split('\n') if '\t' in l}
n=d=h=0;m=[]
rows=[l.split('\t') for l in open(K+'SELF_SYMBOLS.tsv').read().split('\n') if l] if os.path.exists(K+'SELF_SYMBOLS.tsv') else []
for r in rows:
    s=r[1]
    if s in pub: n+=1
    elif r[0] in desc and s==desc[r[0]][0]: d+=1
    elif head.get(r[0])==s: h+=1
    else: m.append((r[0],s,head.get(r[0])))
print('selves',len(rows),'PDB',n,'descriptive',d,'as HEAD',h,'other',len(m))
for a in m[:60]: print(a[0],a[1][:150],'| HEAD',(a[2] or '')[:80])
print('-- descriptive', len(desc), '; of them in a PDB:', [a for a,v in desc.items() if v[0] in pub])
for a,v in desc.items(): print(a,v[0][:85],'|',v[1][:32],'|',(v[2] if len(v)>2 else '')[:110])
