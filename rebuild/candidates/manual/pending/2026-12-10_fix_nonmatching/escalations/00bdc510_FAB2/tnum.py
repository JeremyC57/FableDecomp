#!/usr/bin/env python3
"""tnum.py <dump2.json> <maxline>: lowering-time IL of UpdateForeground with each temp's kind and number (kind-15 as #n = index from 0x200)"""
import json,struct,sys
t=json.load(open(sys.argv[1])); ev=t['events']; syms=t.get('syms',{}); mx=int(sys.argv[2])
pi=[i for i,e in enumerate(ev) if e[0]=='pipe']; ti=[i for i in pi if 'UpdateForeground@CEngineLandscapeMap' in (ev[i][1] or '')][0]; prev=max([i for i in pi if i<ti] or [-1])
seen=set()
def opd(o):
    d=struct.unpack('<12I',bytes.fromhex(o[1])); k=d[1]; s=syms.get('%x'%d[6])
    if k in (0x24f,0x250,0x252) and s:
        w=struct.unpack('<12I',bytes.fromhex(s[3])); kind=s[0]
        if s[2]: return s[2][:14]
        if w[7]>=0x200 and w[7]<0x400: seen.add(w[7]-0x200); return '%s#%d'%('I' if k==0x252 else '',w[7]-0x200)
        return 'k%d.%x'%(kind,w[7])
    if k==0x24b: return 'i%x'%d[6]
    if k==0x252: return 'IND'
    return 'K%x'%k
for e in ev[prev+1:ti]:
    if e[0]!='t': continue
    d=struct.unpack('<12I',bytes.fromhex(e[2])); line=d[5]&0xffff
    if line>mx or line==0: continue
    print('L%-3d %3x  %s <- %s'%(line,d[1],' '.join(opd(o) for o in e[4]),' , '.join(opd(o) for o in e[3])))
print('k15 indices seen:',sorted(seen))
