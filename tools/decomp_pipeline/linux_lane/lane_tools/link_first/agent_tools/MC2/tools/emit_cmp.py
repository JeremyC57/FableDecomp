#!/usr/bin/env python3
"""emit_cmp.py MYOBJ SYMBOL ADDR... : compile each landed row ADDR (catalog flags) and comdat_cmp SYMBOL vs MYOBJ"""
import sys,re,subprocess,os
W=os.environ['W']; LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools'; KT=LT+'/coordinator/kit'
obj,sym=sys.argv[1],sys.argv[2]
ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
d=os.environ['FABLE_P5_WORK']+'/emit'; os.makedirs(d,exist_ok=True)
for a in sys.argv[3:]:
    eo=f'{d}/{a}.obj'
    if not os.path.exists(eo):
        m=re.search(r"Address = '%s'(.*?)\n    \}"%a.lower(),ps,re.S)
        if not m: print(a,'no catalog entry'); continue
        src=re.search(r"Source = '([^']+)'",m.group(1)).group(1); fl=re.search(r"CompilerFlags = '([^']*)'",m.group(1))
        fl=[f for f in (fl.group(1).split() if fl else []) if f not in ('/O2','/Oy','/W3')]
        r=subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+src,eo]+fl,cwd=W,capture_output=True,text=True)
        if r.returncode: print(a,'compile fail',r.stdout[-300:]); continue
    r=subprocess.run(['python3',KT+'/comdat_cmp.py',sym,obj,eo],cwd=W,capture_output=True,text=True)
    print(a,r.returncode,(r.stdout+r.stderr).strip().splitlines()[-1:] )
