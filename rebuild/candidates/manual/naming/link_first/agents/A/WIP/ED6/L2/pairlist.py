"""pairlist.py : logs text: the 78-byte ~pair copy of 00d11930 at HEAD beside Fable.exe 0x00CD27B4 and 0x007E74D0"""
import os,sys,capstone,subprocess
S=os.environ['S']; src=open(S+'/keep/ED6/cmp3.py').read(); exec(src[:src.index('\nimport re')])
m=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); P='??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ'; seen=set()
for a in '00d11930 00d2d930 00d4dea0 00d52e90 00d58490 00d5ae70 00d5e0c0 00d6d670 00d77690 00d8abf0 00d8bcd0 00d92940 00d93c30 00d95910 00db97a0 00dbb310 00ddf090 00e25f70 00ce7670'.split():
    s,b,R=funcs('w/LEFT2/oh/obj/%s.obj'%a)[P]; seen.add((bytes(b),tuple(R)))
print('forms of the copy at HEAD in the 19 objects:',len(seen))
b,R=seen.pop(); D=dict(R); print('== HEAD, copy of ~pair,',len(b),'bytes')
for i in m.disasm(b,0): print('%04x  %s %s  %s'%(i.address,i.mnemonic,i.op_str.replace('ptr ',''),next((D[o] for o in range(i.address,i.address+i.size) if o in D),'')))
