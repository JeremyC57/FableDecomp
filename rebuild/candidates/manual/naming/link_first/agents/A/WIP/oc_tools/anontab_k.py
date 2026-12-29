import struct,os,re,glob,collections
S=os.environ['S'];X=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',X,0x3c)[0]; n=struct.unpack_from('<H',X,pe+6)[0]; o=pe+24+struct.unpack_from('<H',X,pe+20)[0]
sec=[struct.unpack_from('<8sIIII',X,o+40*i) for i in range(n)]
def W(va):
    for nm,vs,rv,rs,ro in sec:
        if rv<=va-0x400000<rv+max(vs,rs): return struct.unpack_from('<I',X,ro+va-0x400000-rv)[0]
M=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s).replace('??_E','??_G',1) if s.startswith('??_E') else re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
K='rebuild/candidates/manual/naming/link_first/agents/C/kits/C_KRAKEN_1/'
home=collections.defaultdict(set); own={}
for f in ('rebuild/oracles/self_symbols.tsv',K+'SELF_SYMBOLS.tsv'):
    for l in open(f):
        p=l.split('\t')
        if re.fullmatch('[0-9a-f]{8}',p[0]): own[int(p[0],16)]=M(p[1])
for a,s in own.items(): home[s].add(a)
for f in ('rebuild/oracles/reloc_bindings.tsv',K+'TABLE_CHANGES.tsv'):
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if f.endswith('CHANGES.tsv'):
            if p[0]!='add': continue
            p=p[1:]
        if len(p)>1 and re.fullmatch('[0-9a-f]{8}',p[1].lower()): home[M(p[0])].add(int(p[1],16))
T={'KrakenRiseUp': 19465620, 'KrakenReturnToWater': 19465972, 'KrakenLowPoseInto': 19466324, 'KrakenLowChargeLoop': 19466692, 'KrakenLowAttackInto': 19467020, 'KrakenLowAttackLoop': 19467364, 'KrakenLowAttackOutOf': 19467708, 'KrakenHighAttackInto': 19468060, 'KrakenHighAttackLoop': 19468412, 'KrakenHighAttackOutOf': 19468764, 'KrakenRoarInto': 19469116, 'KrakenRoarLoop': 19469460, 'KrakenRoarOutOf': 19469804}
tot=bad=0; cnt=collections.Counter(); seen=set()
for r in [l[:8] for l in open(K+'rows.txt')]:
    b=open(S+'/oc/%s.obj'%r,'rb').read(); ps,ns=struct.unpack_from('<II',b,8); st=ps+18*ns; N={}; i=0; V=[]
    while i<ns:
        q=ps+18*i; v,sc,ty,cl,ax=struct.unpack_from('<IhHBB',b,q+8); z=b[q:q+8]
        N[i]=(b[st+struct.unpack('<I',z[4:])[0]:].split(b'\0',1)[0] if z[:4]==b'\0\0\0\0' else z.rstrip(b'\0')).decode('latin1')
        m=re.fullmatch(r'\?\?_7CCreatureAction_(\w+)@\?A0x[0-9a-f]{8}@@6B@',N[i])
        if m and sc>0: V.append((m[1],sc,v))
        i+=1+ax
    for c,sc,v in V:
        h=20+struct.unpack_from('<H',b,16)[0]+40*(sc-1); sz,raw,rl,_,nr=struct.unpack_from('<IIIIH',b,h+16)
        R={struct.unpack_from('<I',b,rl+10*k)[0]-v:N[struct.unpack_from('<I',b,rl+10*k+4)[0]] for k in range(nr)}
        k=(sz-v)//4; cnt[(c,k)]+=1
        for j in range(k):
            w=W(T[c]+4*j); s=M(R[4*j]); tot+=1
            if w not in home.get(s,()):
                bad+=1
                if (c,j) not in seen: seen.add((c,j)); print(r,c,j,'%x'%w,R[4*j][:110],['%x'%x for x in home.get(s,())],own.get(w,'')[:90])
        nx=W(T[c]+4*k); 
        if j==k-1 and 0x401000<=nx<0x1220000 and (c,'n') not in seen: seen.add((c,'n')); print(c,'next word looks like code %x'%nx)
print(dict(cnt)); print('slots',tot,'not right',bad)
