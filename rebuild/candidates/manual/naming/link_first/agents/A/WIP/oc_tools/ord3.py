import struct,os,sys,capstone,glob,re
S=os.environ['S'];d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def off(va):
    for nm,vs,rv,rs,ro in sec:
        if rv<=va-0x400000<rv+rs: return ro+va-0x400000-rv
nm={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    p=l.split('\t')
    if re.fullmatch('[0-9a-f]{8}',p[0]): nm[int(p[0],16)]=p[1].strip()
T=[s for s in sec if s[0].startswith(b'.text')][0]
call={}
for i in range(T[4],T[4]+T[3]-5):
    if d[i] in(0xe8,0xe9):
        v=0x400000+T[2]+i-T[4]; t=v+5+struct.unpack_from('<i',d,i+1)[0]
        call.setdefault(t,[]).append(v)
for lo,hi in ((0xc44e40,0xc45800),(0xc46840,0xc46e00),(0xc47300,0xc47ea0)):
    print('-----')
    for a in range(lo,hi,16):
        p=d[off(a)-3:off(a)]
        if p[2] in(0xcc,0xc3) or p[0]==0xc2:
            print('%x'%a,nm.get(a,'?')[:75],['%x'%c for c in call.get(a,[])][:5],'word' if d.find(struct.pack('<I',a))>=0 else '')
