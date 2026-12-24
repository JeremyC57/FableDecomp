# hdrcompact.py KIT [HEADER...]: joins comment lines in in/KIT/hdr/*.h so that every line with FABLE_STATIC_ASSERT / __LINE__ keeps its line number of HEAD; writes in/KIT/hdr.base (header, sha1 of the HEAD text it was cut from)
import sys,os,re,subprocess,difflib,hashlib
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4'; K=sys.argv[1]; d=f'{L}/in/{K}/hdr'; only=sys.argv[2:]; base=[]
E=dict(encoding='utf-8',errors='surrogateescape',newline='')
isA=lambda x: re.search(r'FABLE_STATIC_ASSERT\(|FABLE_STATIC_ASSERT \(|__LINE__',x) and not x.lstrip().startswith(('//','#define'))
com=lambda x: re.match(r'\s*//',x) and not x.rstrip().endswith('\\')
for h in sorted(os.listdir(d)):
    p=[x for x in subprocess.run(['git','ls-files',f'rebuild/include/*{h}'],capture_output=True,text=True).stdout.split() if x.endswith('/'+h)]
    if not p: continue
    base.append(f"{h}\t{hashlib.sha1(open(p[0],'rb').read()).hexdigest()}")
    if only and h not in only: continue
    o=open(p[0],**E).read().replace('\r\n','\n').split('\n'); raw=open(d+'/'+h,**E).read(); n=raw.replace('\r\n','\n').split('\n')
    ins=set()
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,o,n,autojunk=False).get_opcodes():
        if t in('insert','replace'): ins|=set(range(j1,j2))
    ao=[i for i,x in enumerate(o) if isA(x)]; an=[i for i,x in enumerate(n) if isA(x)]
    if [o[i].strip() for i in ao]!=[n[i].strip() for i in an]: print(K,h,'ASSERT LINES DIFFER',len(ao),len(an)); continue
    out=[]; po=pn=0; joined=0; bad=0
    for x,y in zip(ao,an):
        R=[[n[k],k in ins] for k in range(pn,y)]; delta=(y-pn)-(x-po)
        while delta>0:
            c=[(len(R[k][0])+len(R[k+1][0])-(500 if R[k][1] and R[k+1][1] else 0),k) for k in range(len(R)-1) if com(R[k][0]) and com(R[k+1][0]) and R[k][1]==R[k+1][1]]
            if not c:
                c=[(0,k) for k in range(len(R)) if not R[k][0].strip()]
                if not c: bad+=delta; break
                del R[c[0][1]]; delta-=1; joined+=1; continue
            k=min(c)[1]; R[k][0]=R[k][0].rstrip()+' '+re.sub(r'^\s*//+\s*','',R[k+1][0]); del R[k+1]; delta-=1; joined+=1
        while delta<0: R.append(['',True]); delta+=1
        out+=[r[0] for r in R]+[n[y]]; po=x+1; pn=y+1
    out+=n[pn:]
    a2=[i for i,x in enumerate(out) if isA(x)]; ok=a2==ao
    t='\n'.join(out); t=t.replace('\n','\r\n') if '\r\n' in raw else t; open(d+'/'+h,'w',**E).write(t)
    print(K,h,'joined',joined,'OK' if ok else f'NOT KEPT, {bad} lines short')
open(f'{L}/in/{K}/hdr.base','w').write('\n'.join(base)+'\n')
