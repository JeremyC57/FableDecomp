import sys,re
sys.path.insert(0,'/tmp/claude-0/s/998039617953/scratchpad/missing_code/tools')
from xdis import rd, md
def cstr(a):
    b=rd(a,200); return b[:b.index(b'\0')].decode('latin1')
for line in open(sys.argv[1]):
    s,e,name=line.rstrip('\n').split('\t')[:3]
    a=int(s,16); n=int(e,16)-a
    flags=[];ids=[];lits=[];slots=[];calls=[]
    prev=None
    for i in md.disasm(rd(a,n),a):
        m=re.search(r'byte ptr \[(e..) \+ (0x[0-9a-f]+)\]',i.op_str)
        if m and i.mnemonic in('mov','cmp','test') and int(m.group(2),16)>0x50: flags.append(m.group(2))
        if i.mnemonic=='push':
            try:
                v=int(i.op_str,16)
                if 0x1200000<v<0x1400000: lits.append(cstr(v))
                elif v<100: ids.append(v)
            except: pass
        m=re.search(r'call dword ptr \[e.. \+ (0x[0-9a-f]+)\]',i.mnemonic+' '+i.op_str)
        if m: slots.append(int(m.group(1),16)//4)
        if i.mnemonic=='call' and i.op_str.startswith('0x'): calls.append(i.op_str)
    print(s,n,name.split('@')[0][1:] if name.startswith('?') else name,'flags',sorted(set(flags)),'ids',sorted(set(ids)),'slots',sorted(set(slots)),'calls',sorted(set(calls)),'lits',lits)
