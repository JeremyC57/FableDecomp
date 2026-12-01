#!/usr/bin/env python3
# definer.py <addr>... : every external symbol the strict object defines (llvm-readobj), its COMDAT selection, crossed with landed
# definitions (self_symbols.tsv symbols at other addresses + `// Leaf:` lines of rebuild/src/compiled). Output work/pay/<addr>/definer.tsv
import sys, os, re, subprocess, csv, glob
P='/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfm2/P1'; R='/home/user/FableDecomp'
landed={}
for r in csv.DictReader(open(R+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'),delimiter='\t'):
    if r['symbol']: landed.setdefault(r['symbol'],set()).add(('self_symbols',r['address'].lower()))
out=subprocess.run(['grep','-rH','-m1','^// Leaf: ',R+'/rebuild/src/compiled','--include=*.cpp'],capture_output=True,text=True,errors='replace').stdout
for l in out.splitlines():
    f,_,rest=l.partition(':// Leaf: '); m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if m and rest.strip(): landed.setdefault(rest.strip().split()[0],set()).add(('leaf',m.group(1)))
print('landed symbols',len(landed),file=sys.stderr)
def syms(obj):
    t=subprocess.run(['llvm-readobj','--symbols','--sections',obj],capture_output=True,text=True,errors='replace').stdout
    secs={}; res=[]
    # sections: Number, Characteristics LNK_COMDAT ; symbols: Name, Section (n), StorageClass, AuxSectionDef Selection
    cur=None
    for blk in re.split(r'\n  Symbol \{', t)[1:]:
        nm=re.search(r'Name: (\S+)',blk).group(1); sec=re.search(r'Section: (\S+) \((-?\d+)\)',blk); sc=re.search(r'StorageClass: (\w+)',blk).group(1)
        sel=re.search(r'Selection: (\w+)',blk); val=re.search(r'Value: (\d+)',blk).group(1)
        secn=int(sec.group(2)); 
        if sel: secs[secn]=sel.group(1)
        res.append((nm,sec.group(1),secn,sc,val))
    comdat=set(int(x) for x in re.findall(r'Number: (\d+)\n(?:.*\n)*?    Characteristics \[[^\]]*IMAGE_SCN_LNK_COMDAT',t))
    o=[]
    for nm,sname,secn,sc,val in res:
        if sc!='External' or secn<=0: continue
        kind=('comdat:'+secs.get(secn,'?')) if secn in secs and secs[secn]!='0x0' else 'strong(non-COMDAT)'
        o.append((nm,sname,kind))
    return o
for a in sys.argv[1:]:
    obj=f'{P}/work/pay/{a}/wd_st/{a[:2]}/{a[2:4]}/{a}/{a}.obj'
    leaf=re.search(r'^//\s*Leaf:\s*(\S+)',open(f'{P}/rows/{a}.cpp',encoding='utf-8',errors='replace').read(),re.M).group(1)
    S=syms(obj); rows=[]; nstrong=0; dup_strong=[]; dup_pick=[]
    for nm,sname,kind in S:
        own=sorted(x for x in landed.get(nm,()) if x[1]!=a)
        isstrong = not kind.startswith('comdat:Any') and not kind.startswith('comdat:Largest') and not kind.startswith('comdat:SameSize') and not kind.startswith('comdat:ExactMatch')
        if isstrong: nstrong+=1
        rows.append((nm,sname,kind,'SELF' if nm==leaf else '', ','.join(sorted(set(x[1] for x in own)))))
        if own and nm!=leaf: (dup_strong if isstrong else dup_pick).append((nm,kind,sorted(set(x[1] for x in own))))
    open(f'{P}/work/pay/{a}/definer.tsv','w').write('symbol\tsection\tkind\tself\tlanded_definer_rows\n'+''.join('\t'.join(r)+'\n' for r in rows))
    print(f'== {a} defined externals {len(S)} strong {nstrong} (leaf defined: {any(r[3] for r in rows)}) strong_dups {len(dup_strong)} pickany_also_landed_self {len(dup_pick)}')
    for nm,kind,ad in dup_strong: print('   STRONGDUP',kind,ad,nm[:120])
    for nm,kind,ad in dup_pick: print('   pick',kind,ad,nm[:120])
    for r in rows:
        if not r[2].startswith('comdat:Any'): print('   nonpickany',r[2],r[1],r[3],r[0][:110])
