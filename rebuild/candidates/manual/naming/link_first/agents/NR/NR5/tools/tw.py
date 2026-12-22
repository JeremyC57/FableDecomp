import re,dos,struct,sys
va,rs,ro=dos.secs[0]; TXT=dos.d[ro:ro+rs]
def pat(a):
    p=b''; L=dos.body(a)
    for ins in L:
        b=bytes(ins.bytes); m=[False]*len(b)
        if b[0] in(0xE8,0xE9): m[1:5]=[True]*4
        elif b[0]==0x0F and b[1]&0xF0==0x80 and False: pass
        for off,sz in((ins.disp_offset,ins.disp_size),(ins.imm_offset,ins.imm_size)):
            if sz==4 and off:
                v=struct.unpack('<I',b[off:off+4])[0]
                if 0x401000<=v<0x1500000+0x400000: m[off:off+4]=[True]*4
        p+=b''.join(b'.' if x else re.escape(b[i:i+1]) for i,x in enumerate(m))
    return p
def twins(a):
    return [va+m.start() for m in re.finditer(b'(?s)(?='+pat(a)+b')',TXT)]
def callees(a):
    r=[]
    for ins in dos.body(a):
        if ins.mnemonic in('call','jmp') and ins.op_str.startswith('0x'):
            t=int(ins.op_str,16)
            if not(a<=t<a+4000 and ins.mnemonic=='jmp' and t>a and t<a+200): r.append(t)
    return r
