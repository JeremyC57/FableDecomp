"""eraselist.py : listing of the 70-byte copy of _M_erase in 00dc1770 and 00e27e90 at HEAD, with the copies that it calls"""
import os,capstone
S=os.environ['S']; src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')]); m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); T='CScriptGameResourceObjectScriptedThingBase'; seen={}
for a in ('00dc1770','00e27e90'):
    for s,(x,b,R) in funcs('w/LEFT2/oh/obj/%s.obj'%a).items() if os.path.exists('w/LEFT2/oh/obj/%s.obj'%a) else funcs('w/h5/on/obj/%s.obj'%a).items():
        if T in s and (s.startswith('?_M_erase@?$_Rb_tree') or s.startswith('??$_Destroy@U?$pair') or s.startswith('??_G?$pair') or s.startswith('??1?$pair')): seen.setdefault((s,bytes(b),tuple(R)),[]).append(a)
for (s,b,R),w in sorted(seen.items(),key=lambda q:-len(q[0][1])):
    D=dict(R); print('==',s[:60],len(b),'bytes in',*w)
    for i in m.disasm(b,0): print('%04x  %s %s  %s'%(i.address,i.mnemonic,i.op_str.replace('ptr ',''),next((D[o][:70] for o in range(i.address,i.address+i.size) if o in D),'')))
