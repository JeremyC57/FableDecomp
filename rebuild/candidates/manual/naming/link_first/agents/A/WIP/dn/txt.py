import sys,re,capstone,struct,csv
sys.argv,av=['x'],sys.argv
src=open(av[1]+'/oc/dn/verify.py').read().split("F=PE(")[0].replace("S,pre=sys.argv[1:3]","S=''")
exec(src)
P=PE(av[2]); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
exec("def text"+src.split("def text")[1].split("def info")[0] if "def text" in src else open(av[1]+'/oc/dn/verify.py').read().split("def text")[1].split("def info")[0].join(["def text",""]))
for s in av[3:]:
    a,n=s.split(':'); a=int(a,16); n=int(n); r=[]
    for i in md.disasm(P.rd(a,n),a):
        if i.mnemonic=='ret' : r.append('ret '+i.op_str)
        m=re.search(r'(?:^|, )(0x[0-9a-f]{6,8})$',i.op_str)
        if m and i.mnemonic in('push','mov'):
            t=text(P,int(m.group(1),16)); r.append(t or m.group(1))
        if i.mnemonic=='call': r.append('call '+i.op_str)
    print(s,' ; '.join(r))
