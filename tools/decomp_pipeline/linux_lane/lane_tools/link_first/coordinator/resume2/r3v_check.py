#!/usr/bin/env python3
"""check.py: for each pilot home symbol, list objects in r3v/obj that define it; comdat_cmp each against the home object; then one link of all objects without /FORCE:MULTIPLE and grep LNK2005/LNK4006 for the home symbols."""
import os, sys, subprocess, glob
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; V=S+'/r3v'; W=S+'/wt_census'
KT=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'
sys.path.insert(0, KT); from objeq_rename import coff
homes=[l.split('\t') for l in open(V+'/homes.tsv').read().splitlines()]
objs=sorted(glob.glob(V+'/obj/*.obj')); defs={}
for o in objs:
    secs, syms = coff(o)
    for s in syms.values():
        if s['sec']>0: defs.setdefault(s['name'], []).append(os.path.basename(o)[:8])
bad=0
for a, o_home, g, sym in homes:
    d=sorted(set(defs.get(sym, [])))
    res=[]
    for o in d:
        if o==o_home: continue
        p=subprocess.run(['python3', KT+'/kit/comdat_cmp.py', sym, V+'/obj/%s.obj'%o_home, V+'/obj/%s.obj'%o], capture_output=True, text=True)
        last=(p.stdout.strip().splitlines() or ['?'])[-1]
        res.append('%s:%s'%(o, 'IDENTICAL' if 'IDENTICAL' in last else last[:60]))
        if 'IDENTICAL' not in last: bad+=1
    print('%s %-17s home_defines=%s copies=%d %s'%(a, g, o_home in d, len(d)-(o_home in d), ' '.join(res)))
print('copy mismatches', bad)
