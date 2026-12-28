"""copysearch.py ROWLIST OUT: compile each row, take every used differing copy (realcall.tsv), look for its bytes (relocated fields masked) anywhere in Fable.exe's .text;
prints the addresses other than the home, with the name of the row there. Also checks every direct call against Fable.exe itself."""
import os,sys,re,struct,collections,bisect
from concurrent.futures import ThreadPoolExecutor
S='/tmp/claude-0/s/912842151751/scratchpad'; import lib
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
vs,va,rs,rp=struct.unpack_from('<4I',b,o+8); T=b[rp:rp+rs]; B=0x400000+va
def obj(p):
    d=open(p,'rb').read(); _,ns,_,ps,nsy,oh,_=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*nsy
    nm=lambda x:x.rstrip(b'\0').decode('latin-1') if x[:4]!=b'\0\0\0\0' else d[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0].decode('latin-1')
    sec=[struct.unpack_from('<8sIIIIIIHHI',d,20+oh+40*k) for k in range(ns)]; sy={}; i=0; F={}
    while i<nsy:
        x=d[ps+18*i:ps+18*i+18]; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',x,8); sy[i]=nm(x[:8])
        if sc>0 and cl in(2,3) and ty==0x20 and sec[sc-1][9]&0x20: F.setdefault(sc,[]).append((v,sy[i]))
        i+=1+na
    R={}
    for sc,l in F.items():
        s=sec[sc-1]; raw=d[s[4]:s[4]+s[3]]; rel=[struct.unpack_from('<IIH',d,s[5]+10*k) for k in range(s[7])]; l.sort()
        for j,(v,n) in enumerate(l):
            e=l[j+1][0] if j+1<len(l) else len(raw); R[n]=(raw[v:e].rstrip(b'\xcc'),[(r[0]-v,sy.get(r[1],'?'),r[2]) for r in rel if v<=r[0]<e])
    return R
if __name__=='__main__':
    lib.cat(); rows=open(sys.argv[1]).read().split(); need=collections.defaultdict(list)
    for l in open(S+'/tmp1/realcall.tsv'):
        q=l.rstrip('\n').split('\t'); need[q[3]].append(q)
    rows=[r for r in rows if r in need]; nam={}
    for l in open(S+'/research/gs/leafhomes_new.tsv'):
        a,n=l.rstrip('\n').split('\t')[:2]; nam[a]=n
    for l in open(S+'/wt_coord/rebuild/oracles/self_symbols.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1: nam.setdefault(q[0],q[1])
    D=sys.argv[2]+'.obj'; os.makedirs(D,exist_ok=True)
    with ThreadPoolExecutor(3) as x: list(x.map(lambda a:lib.cc(lib.src(a),D+'/%s.obj'%a,lib.flags(a)),rows))
    memo={}; out=open(sys.argv[2],'w'); ok=bad=0
    for r in rows:
        try: O=obj(D+'/%s.obj'%r)
        except Exception as e: print('NOOBJ',r,e,file=out); continue
        for q in need[r]:
            n=q[7]; H=q[4].split(',')
            if q[1]=='direct' and q[5]:                    # the row's own function: read the call in Fable.exe
                for m,(raw,rel) in O.items():
                    if m==n: continue
                    f=int(r,16)-B
                    if len(raw)<8 or f<0: continue
                    for off,s,t in rel:
                        if s==n and t==0x14:
                            mk=set(); [mk.update(range(x[0],x[0]+4)) for x in rel]
                            if all(k in mk or raw[k]==T[f+k] for k in range(len(raw))):
                                a='%08x'%(int(r,16)+off+4+struct.unpack_from('<i',T,f+off)[0]); good=a in H; ok+=good; bad+=not good
                                if not good: print('CALL ELSEWHERE',r,n[:120],a,q[4],sep='\t',file=out)
            c=O.get(n)
            if not c: print('NOCOPY',r,n[:100],sep='\t',file=out); continue
            raw,rel=c; mk=set(); [mk.update(range(x[0],x[0]+4)) for x in rel]
            key=bytes(0 if k in mk else raw[k] for k in range(len(raw)))+bytes([len(mk)&255])
            if key not in memo:
                pat=b''.join(b'[\\s\\S]' if k in mk else re.escape(raw[k:k+1]) for k in range(len(raw)))
                memo[key]=[B+m.start() for m in re.finditer(b'(?='+pat+b')',T) if (B+m.start())%16==0 or T[m.start()-1] in(0xcc,0xc3,0x90) or T[m.start()-3]==0xc2] if len(raw)-len(mk)>=8 else None
            h=memo[key]
            if h is None: print('SHORT',r,q[4],len(raw),n[:120],sep='\t',file=out)
            elif h: print('FOUND',r,q[2],q[4],len(raw),len(h),n[:130],' '.join('%08x=%s'%(a,nam.get('%08x'%a,'-')[:90]) for a in h[:3]),sep='\t',file=out)
            else: print('NOWHERE',r,q[2],q[4],len(raw),n[:130],sep='\t',file=out)
    print('rows',len(rows),'direct calls read in Fable.exe: to the home',ok,'elsewhere',bad)
