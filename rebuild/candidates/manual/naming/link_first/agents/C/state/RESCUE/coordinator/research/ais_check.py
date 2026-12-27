import csv,os,re,struct,subprocess,sys,glob
S=os.environ['S']; T='tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/tpi_flags.py'
R=[]
for k in (3,4): R+=[(k,r) for r in csv.DictReader(open(S+'/lanes/CB2/r/C_AISTATE_%d/CLAIMLIST.tsv'%k),delimiter='\t')]
fl={}
for p in ('Ego_r','FableWin'):
    f=[x for x in glob.glob(S+'/pdb/debug tlc/**/*',recursive=True) if os.path.basename(x).lower()==p.lower()+'.pdb'][0]
    o=subprocess.run(['python3',T,'^('+'|'.join(r['class'] for _,r in R)+')$',f],capture_output=True,text=True).stdout; c=None
    for l in o.split('\n'):
        m=re.match(r'== (\S+)',l)
        if m: c=m[1]
        elif c and l.strip().startswith(c+' void ()') and 'COMPGEN' in l: fl.setdefault(c,set()).add(p)
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
for i in range(n):
    if d[o+40*i:o+40*i+5]==b'.text': vs,va,rs,rp=struct.unpack_from('<IIII',d,o+40*i+8)
b=lambda a,L: d[rp+a-va-0x400000:rp+a-va-0x400000+L]
u=lambda a: struct.unpack('<I',next(d[q[3]+a-q[1]-0x400000:][:4] for q in [struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)] if q[1]+0x400000<=a<q[1]+0x400000+q[2]))[0]
cl={}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    p=l.split('\t')
    if len(p)>4:
        for a in p[2].split(','): cl[a.strip()]=(p[1],p[4])
bad=0; need=[]; out=[]
for k,r in R:
    e=[]; c=int(r['ctor_row'],16); al=int(r['Alloc_row'],16)
    if fl.get(r['class'],set())!={'Ego_r','FableWin'}: e.append('flags')
    j=[a for a in range(al,al+32) if b(a,1)==b'\xe9' and a+5+struct.unpack('<i',b(a+1,4))[0]==c]
    if len(j)!=1: e.append('no jump')
    if struct.pack('<I',int(r['table'],16)) not in b(c,64): e.append('table not stored near')
    if u(int(r['table'],16))!=int(r['slot0_row'],16): e.append('slot0')
    for a in (r['ctor_row'],r['Alloc_row'],r['slot0_row'],r['header']):
        if cl.get(a,('',''))!=('C','claimed'):
            if a in cl and cl[a][0]=='A' and cl[a][1]=='claimed': e.append('A holds '+a)
            need.append((k,a))
    if e: bad+=1; print(r['class'],e)
    out.append('0x%s\t%s\tcompiler-generated\tcompiler-generated\t0x%s\t0x%08X\tC_AISTATE_%d'%(r['ctor_row'].upper(),r['class'],r['Alloc_row'].upper(),j[0] if j else 0,k))
print(len(R),'classes, with a remark',bad,'claims needed',len(need))
D='rebuild/candidates/manual/naming/link_first/agents/C/state/AISTATE_3_4_MAY.tsv'
open(D,'w').write('constructor\tclass\tEgo_r.pdb\tFableWin.pdb\tAlloc\tjump at\tkit\n'+'\n'.join(out)+'\n')
for k in (3,4): print('CLAIM%d '%k+','.join(sorted({a for q,a in need if q==k})))
