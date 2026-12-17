import sys,os
sys.path.insert(0,os.environ['LTC'])
from objeq_rename import coff
for p in sys.argv[1:]:
    secs,syms=coff(p); print('==',os.path.basename(p))
    for s in syms.values():
        if s['cls']==2 and (s['typ']==0x20 or s['sec']>0):
            sec=secs[s['sec']-1] if s['sec']>0 else None
            print(' ', 'DEF %4d'%sec['size'] if sec else 'EXT     ', s['name'])
