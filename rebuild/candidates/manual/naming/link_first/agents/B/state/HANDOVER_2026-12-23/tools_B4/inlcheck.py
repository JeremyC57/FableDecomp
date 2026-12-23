"""inlcheck.py HOME:PLACE,PLACE.. : the home's retail footprint (call targets, absolute addresses, this-offset set) against each place's retail code; prints what the place shares, and whether it calls the home"""
import sys,re,subprocess,glob
W='LANEROOT/p9_b4/w2'
sz={}
for l in open(W+'/rebuild/oracles/function_catalog.tsv',errors='replace') if glob.glob(W+'/rebuild/oracles/function_catalog.tsv') else []:
    q=l.split('\t'); sz[q[0].lower().replace('0x','')]=q
def dis(a):
    t=subprocess.run(['bash','LANEROOT/p9_b4/tools/rdis.sh',a,'1500'],capture_output=True,text=True).stdout.split('\n'); out=[]; far=0
    for l in t:
        m=re.match(r'\s*([0-9a-f]+):\t[^\t]*\t(.*)',l)
        if not m: continue
        ad=int(m[1],16); x=m[2].strip()
        if x.startswith('int3') and ad>=far: break
        j=re.match(r'j\w+\s+0x([0-9a-f]+)',x)
        if j and ad<int(j[1],16)<ad+1500 and not x.startswith('jmp'): far=max(far,int(j[1],16))
        elif j and ad<int(j[1],16)<ad+400: far=max(far,int(j[1],16))
        out.append((ad,x))
        if re.match(r'ret|jmp',x) and ad>=far: break
    return out
def foot(d,me):
    c=[];
    for _,x in d:
        m=re.match(r'(call|jmp)\s+0x([0-9a-f]+)',x)
        if m and not(d[0][0]<=int(m[2],16)<=d[-1][0]): c.append(m[2].zfill(8))
        for g in re.findall(r'ds:0x([0-9a-f]+)|,0x(1[0-9a-f]{6})\b',x): c.append('@'+(g[0] or g[1]))
    return c
for arg in sys.argv[1:]:
    h,p=arg.split(':'); hd=dis(h); hf=foot(hd,h); print('HOME',h,len(hd),'instr; footprint',' '.join(hf))
    if len(hd)<45: print('   ',' | '.join(re.sub(r'\s+',' ',x).replace('DWORD PTR ','') for _,x in hd))
    for q in p.split(','):
        f=foot(dis(q),q); S=set(hf); print('  %s calls home: %s; shares %d of %d: %s'%(q,h in f,len(S&set(f)),len(S),' '.join('%s x%d'%(x,f.count(x)) for x in sorted(S&set(f)))))
