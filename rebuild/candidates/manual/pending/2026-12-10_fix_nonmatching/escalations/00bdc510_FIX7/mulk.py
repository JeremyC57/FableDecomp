#!/usr/bin/env python3
"""mulk.py <dump2.json> : integer/float mul tuples (0x27a) of FN with operand raw words (kind, +0x10 key, sym ptr) and the symbol numbers"""
import json,struct,sys,os
t=json.load(open(sys.argv[1])); ev=t['events']; syms=t.get('syms',{})
pi=[i for i,e in enumerate(ev) if e[0]=='pipe']; ti=[i for i in pi if os.environ['FN'] in (ev[i][1] or '')][0]; prev=max([i for i in pi if i<ti] or [-1])
for e in ev[prev+1:ti]:
    if e[0]!='t': continue
    d=struct.unpack('<12I',bytes.fromhex(e[2]))
    if d[1]!=0x27a: continue
    out=[]
    for o in e[3]:
        od=struct.unpack('<12I',bytes.fromhex(o[1])); s=syms.get('%x'%od[6])
        out.append('k%x key=%04x off=%x sym=%x(%s)'%(od[1],od[4]&0xffff,od[4]>>16,od[6],(s[1] if s else '-')))
    print('%06x L%d ty=%04x | %s'%(e[1],d[5]&0xffff,d[2]>>16,' ; '.join(out)))
