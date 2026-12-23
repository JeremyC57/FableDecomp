"""objfn.py OBJ.. : functions and class tables an object defines (section, class, bytes, selection)"""
import sys; sys.path.insert(0,'LANEROOT/p9_b7/krw/toolpatch/new/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); sys.path.insert(0,sys.path[0]+'/kit')
from objeq_rename import coff
from leafeq_eh import defs
for p in sys.argv[1:]:
    s,y=coff(p); d=defs(p); print('==',p)
    for q in y.values():
        if q['typ']==32 or '??_7' in q['name']: print(q['name'][:110],q['sec'],q['cls'],s[q['sec']-1]['size'] if q['sec']>0 else '-',d.get(q['sec'],('',))[0])
