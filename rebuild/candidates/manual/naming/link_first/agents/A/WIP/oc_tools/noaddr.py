import glob,os,re,collections
S=os.environ['S']; pdb={}
for f in ('ghidra_out/egor_obj_functions.tsv','ghidra_out/fablewin_obj_functions.tsv'):
    for l in open(f,errors='replace'):
        for m in re.findall(r'\?\S+',l): pdb.setdefault(m,set()).add('R' if 'egor' in f else 'W')
o=collections.defaultdict(list)
own={}
for f in glob.glob(S+'/land_c_C_CTCTAB_1/pk/pk_0*.tsv'):
    a=os.path.basename(f)[3:11]
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if p[0]=='NOADDR' and len(p)>8 and p[8] in pdb and re.match(r'\?\?[01](?!\?\$)',p[8]): o[p[8]].append((a,p[4],p[5]))
for k,v in sorted(o.items()): print(k,'bytes',v[0][2],v[0][1],[x[0] for x in v])
print(len(o))
