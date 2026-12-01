#!/usr/bin/env python3
# ownerkind.py <addr>... : for each pick-any symbol of the row object that a landed row also defines, read the COMDAT selection of that
# symbol in the landed row's HEAD object (work/head/wd). Any + Any links; Any + NoDuplicates / non-COMDAT is LNK2005.
import sys, re, subprocess, csv, os
P='/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfm2/P1'
cache={}
def syms(obj):
    if obj in cache: return cache[obj]
    t=subprocess.run(['llvm-readobj','--symbols',obj],capture_output=True,text=True,errors='replace').stdout
    secs={}; res={}
    blks=re.split(r'\n  Symbol \{', t)[1:]
    for blk in blks:
        sec=re.search(r'Section: (\S+) \((-?\d+)\)',blk); sel=re.search(r'Selection: (\w+)',blk)
        if sel: secs[int(sec.group(2))]=sel.group(1)
    for blk in blks:
        nm=re.search(r'Name: (\S+)',blk).group(1); sec=re.search(r'Section: (\S+) \((-?\d+)\)',blk); sc=re.search(r'StorageClass: (\w+)',blk).group(1)
        n=int(sec.group(2))
        if sc=='External' and n>0: res[nm]=secs.get(n,'non-COMDAT')
    cache[obj]=res; return res
for a in sys.argv[1:]:
    out=[]; bad=0
    for r in csv.DictReader(open(f'{P}/work/pay/{a}/definer.tsv'),delimiter='\t'):
        if r['self'] or not r['landed_definer_rows']: continue
        for o in r['landed_definer_rows'].split(','):
            obj=f'{P}/work/head/wd/{o[:2]}/{o[2:4]}/{o}/{o}.obj'
            if not os.path.exists(obj): k='NO_HEAD_OBJ'
            else: k=syms(obj).get(r['symbol'],'NOT_DEFINED_IN_OWNER_OBJ')
            mine=r['kind']
            v='ok' if (mine=='comdat:Any' and k=='Any') else ('DUPLICATE' if k in('NoDuplicates','non-COMDAT') or mine!='comdat:Any' else k)
            if v!='ok': bad+=1
            out.append((r['symbol'],mine,o,k,v))
    open(f'{P}/work/pay/{a}/ownerkind.tsv','w').write('symbol\tmine\towner_row\towner_selection\tverdict\n'+''.join('\t'.join(x)+'\n' for x in out))
    print(f'== {a}: pairs {len(out)} not-ok {bad}')
    for x in out:
        if x[4]!='ok': print('   ',x[4],x[1],x[2],x[3],x[0][:110])
