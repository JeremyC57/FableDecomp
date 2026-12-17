# span.py OBJ... : retail span of each FableWin object (its unique agree_pdb anchors), and every row start in it whose 36 bytes = the Adopt body
import json,collections,sys,glob,os
exec(open('rb.py').read().split('for a in sys.argv')[0])
R='/tmp/claude-0/s/998039617953/scratchpad/wt_p4b15'
r=json.load(open('rec.json')); fw=collections.defaultdict(set)
for l in open(R+'/ghidra_out/fablewin_obj_functions.tsv',errors='replace'):
    f=l.rstrip('\n').split('\t')
    if len(f)>6 and f[6]: fw[f[6]].add(f[0].split('\\')[-1])
an=collections.defaultdict(list)
for k,e in r.items():
    if e['status']=='agree_pdb' and e['pdb_spelling'] and len(fw.get(e['pdb_spelling'],()))==1: an[next(iter(fw[e['pdb_spelling']]))].append(int(k,16))
body=bytes.fromhex('568bf18b0e85c9741aff490475058b01ff50048b4c2408c70600000000890e5ec20400')
starts=sorted(int(k,16) for k in r)
for o in sys.argv[1:]:
    a=sorted(an[o]); lo,hi=a[0],a[-1]
    hits=[s for s in starts if lo-0x2000<=s<=hi+0x2000 and rd(s,len(body))==body]
    print(o,'%08x-%08x'%(lo,hi),len(a),' '.join('%08x:%s:%s'%(h,r['%08x'%h]['status'],r['%08x'%h]['self_leaf'][:30]) for h in hits))
