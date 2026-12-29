import re,struct,os,sys,capstone
S=os.environ['S']; d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(va):
    for nm,vs,rv,rs,ro in sec:
        if rv<=va-0x400000<rv+rs: return ro+va-0x400000-rv
K=sys.argv[1]; home={}
for l in open(K+'/DESCRIPTIVE.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and re.fullmatch('[0-9a-f]{8}',q[1]): home[q[1]]=q[2]
F=['IsEqual','IsLess','IsKeyEqual','IsKeyLess',None,'MorphToArray','MorphToTree','Find',None,'Add',None,'GetFirst','GetLast','GetItemByIndex','Reserve','GetCount','TransferAllFrom','FindByKey']
tot=bad=nm=0; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for l in open(K+'/README.md'):
    m=re.match(r'\| (\w+) \| 0x([0-9A-F]{8}) \| (0:.*) \|',l)
    if not m: continue
    t=int(m[2],16); cls=set()
    for s,a in re.findall(r'(\d+):0x([0-9A-F]{8})',m[3]):
        r=struct.unpack_from('<I',d,off(t+4*int(s)))[0]; tot+=1
        if r!=int(a,16): bad+=1; print('BAD',m[1],s,a,hex(r))
        h=home.get(a.lower())
        if h and F[int(s)]:
            nm+=1; f=h[1:].split('@')[0]
            if f!=F[int(s)]: print('NAME',m[1],s,h[:80])
        if s=='3': k=int(a,16); c=[i.mnemonic+' '+i.op_str for i in md.disasm(d[off(k):off(k)+48],k)]; e=next((i for i,x in enumerate(c) if x.startswith('ret')),len(c)); print(m[1],h and re.sub(r'.*?@\?\$','',h,1)[:66],'|','; '.join(c[:e])[:200])
print('slots',tot,'bad',bad,'names in their slot',nm)
