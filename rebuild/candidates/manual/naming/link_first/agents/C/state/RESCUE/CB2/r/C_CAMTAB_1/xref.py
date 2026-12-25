import struct,re,bisect
S='/tmp/claude-0/s/912842151751/scratchpad/'
d=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
t=[x for x in sec if x[0].startswith(b'.text')][0]; va=0x400000+t[2]; b=d[t[4]:t[4]+t[3]]
T={0x56d6e0,0x69dfe0,0x7187c0,0x8aae80,0x8aaef0}
nm={int(l[:8],16):l.split('\t')[1][:80] for l in open(S+'wt_cb2_h/rebuild/oracles/self_symbols.tsv',errors='replace') if re.match(r'[0-9a-f]{8}\t',l)}
st=sorted(nm); f=lambda a:(lambda s:'%08x %s'%(s,nm[s]))(st[bisect.bisect_right(st,a)-1])
for m in re.finditer(rb'[\xe8\xe9]',b):
    i=m.start()
    if i+5>len(b): break
    x=va+i+5+struct.unpack_from('<i',b,i+1)[0]
    if x in T: print('call' if b[i]==0xe8 else 'jmp','%08x'%x,'at %08x'%(va+i),'in',f(va+i))
for l in open(S+'lanes/CB2/r/C_CAMTAB_1/tables.tsv'):
    if not re.search('CScriptedControl|GoToLookAt|CScriptModuleDolly',l): continue
    a=re.search(r'\b01[0-9a-f]{6}\b',l)[0]; k=struct.pack('<I',int(a,16)); i=b.find(k); print('TABLE',l[:110].strip())
    while i>=0: print('    %08x in %s'%(va+i,f(va+i))); i=b.find(k,i+1)
