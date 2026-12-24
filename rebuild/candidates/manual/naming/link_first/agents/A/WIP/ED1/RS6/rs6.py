"""rs6.py pick KEEPFOLDER GROUP...  [--max N] : rows of RS6 groups that are mine, open, in no other list (RS2 RS3 RS4 RS5), whose patch still applies and whose header lines are mine -> KEEPFOLDER/rows.txt, WHY.tsv (rows left out)
rs6.py edit KEEPFOLDER ROOT : applies the rows' patches and the header hunks they need to ROOT (a worktree at HEAD)
rs6.py kit KEEPFOLDER KIT : KIT.tsv, HAND.tsv of the groups for these rows"""
import csv,os,re,subprocess,sys,glob,collections
S=os.environ['S']; K=os.environ['KEEP']; R=S+'/research/RS6/'; csv.field_size_limit(10**9); E='rebuild/candidates/manual/naming/link_first/name_risk/research/editors/'
rd=lambda p:open(p,encoding='utf-8',errors='surrogateescape',newline='').read()
def parts(p): return {re.match(r'--- a/(\S+)',x)[1]:x for x in re.split(r'(?m)^(?=--- a/)',rd(p)) if x.startswith('--- a/')}
adr=lambda f:(re.search(r'_([0-9a-f]{8})\.cpp$',f) or [0,None])[1]
def groups(): return {g:parts(R+'groups/%s/rows.patch'%g) for g in sorted(os.listdir(R+'groups')) if os.path.exists(R+'groups/%s/rows.patch'%g)}
def hunks():
    """{(header, macro set): hunk text}; every hunk of H000 with the macros it introduces"""
    H=[]
    for f,x in parts(R+'groups/H000/headers.patch').items():
        for h in re.split(r'(?m)^(?=@@ )',x)[1:]: H.append((f,set(re.findall(r'(?m)^\+#ifdef (FABLE_RETAIL_\w+)',h)),h))
    return H
def apply(root,x,check=False,rev=False):
    r=subprocess.run(['git','apply','--whitespace=nowarn','--recount']+(['--check'] if check else [])+['-'],cwd=root,input=x.encode('utf-8','surrogateescape'),capture_output=True); return '' if r.returncode==0 else r.stderr.decode(errors='replace').split('\n')[0]
def need(x,HM): return {m for l in x.split('\n') if l.startswith('+') and not l.startswith('+++') for m in re.findall(r'#define (FABLE_RETAIL_\w+)',l) if m in HM}
def main():
    c,d=sys.argv[1],K+'/'+sys.argv[2]+'/'; a=sys.argv[3:]; N=80
    if '--max' in a: i=a.index('--max'); N=int(a[i+1]); a=a[:i]+a[i+2:]
    G=groups(); H=hunks(); HM=collections.defaultdict(list); [HM[m].append((f,h)) for f,ms,h in H for m in ms]
    if c=='pick':
        os.makedirs(d,exist_ok=True); mine={l.split()[0].lower()[:8] for l in open(S+'/p7_inflight/ED1.txt') if l.strip()}; done=set(open(K+'/NEVER.txt').read().split())
        for f in glob.glob(K+'/*/rows.txt'):
            if os.path.dirname(f)+'/'!=d: done|=set(open(f).read().split())
        other=collections.defaultdict(set)
        for l in('RS2','RS3','RS4','RS5','RS6'):
            for r in csv.DictReader(open(S+'/research/%s/EDITS.tsv'%l,errors='replace'),delimiter='\t',quoting=3):
                m=re.search(r'([0-9a-f]{8})(?:\.cpp)?$',(r.get('file_or_row') or r.get('file') or '').strip())
                if m and (l!='RS6' or r['group'] not in a): other[m[1]].add(l+':'+str(r.get('group')))
        HE={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(E+'HEADERS.tsv')}; hm=lambda f:HE.get(f,['']*5)
        rows=[]; W=['row\tgroup\twhy']; gr={}
        for g in a:
            for f,x in G[g].items():
                r=adr(f); why=None
                if not r: why='no row file'; r=f
                elif r not in mine: continue
                elif r in done: continue
                elif other[r]: why='other lists '+' '.join(sorted(other[r]))
                elif len(rows)>=N: why='next kit'
                else:
                    n=need(x,HM); bad=[]
                    for m in n:
                        for h,_ in HM[m]:
                            q=hm(h)
                            if m in rd(h): continue
                            if q[1]!='calls' or q[3].strip(): bad.append('%s (%s %s)'%(os.path.basename(h),q[1],q[3]))
                    if bad: why='header '+' '.join(sorted(set(bad)))
                    else:
                        e=apply('.',x,True); why='patch: '+e[:90] if e else None
                if why: W.append('\t'.join((r,g,why)))
                else: rows.append(r); gr[r]=g
        open(d+'rows.txt','w').write('\n'.join(rows)+'\n'); open(d+'groups.txt','w').write(''.join('%s %s\n'%(r,gr[r]) for r in rows)); open(d+'WHY.tsv','w').write('\n'.join(W)+'\n')
        print(len(rows),'rows;',collections.Counter(re.sub(r' .*','',l.split('\t')[2]) for l in W[1:]))
    gr=dict(l.split() for l in open(d+'groups.txt')) if c!='pick' else {}
    if c=='edit':
        root=a[0]; rows=open(d+'rows.txt').read().split(); done=set(); n=0
        for r in rows:
            if gr.get(r)=='OWN': continue
            f,x=next((f,x) for f,x in G[gr[r]].items() if adr(f)==r)
            for m in sorted(need(x,HM)):
                for h,t in HM[m]:
                    if (h,t) in done: continue
                    done.add((h,t))
                    if '#ifdef '+m in rd(root+'/'+h) and not any(k[0]==h for k in done-{(h,t)}): print('header line already there',h,m); continue
                    e=apply(root,'--- a/%s\n+++ b/%s\n'%(h,h)+t); print('HEADER NOT APPLIED',h,m,e) if e else None; n+=1
            e=apply(root,x); print('ROW NOT APPLIED',r,e) if e else None
            x2=K+'/'+sys.argv[2]+'/fix/%s.cpp'%r
            if os.path.exists(x2): open(root+'/'+f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(rd(x2))
        print(len(rows),'rows,',n,'header hunks')
    if c=='kit':
        rows=set(open(d+'rows.txt').read().split()); A={}; H1=[]
        for g in sorted(set(gr.values())):
            for l in rd(R+'groups/%s/KIT.tsv'%g).split('\n')[1:]:
                q=l.split('\t')
                if len(q)<7: continue
                o=[x for x in q[6].split() if x in rows]
                if not o: continue
                k=(q[0],q[2],q[5]); A.setdefault(k,(q,[]))[1].extend(o)
            H1+=[l for l in rd(R+'groups/%s/HAND.tsv'%g).split('\n')[1:] if l.split('\t')[0] in rows]
        out=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']
        for k,(q,o) in sorted(A.items()): q=q[:]; q[1]='ED1'; q[6]=','.join(sorted(set(o))); out.append('\t'.join(q))
        open(d+a[0]+'.tsv','w').write('\n'.join(out)+'\n'); open(d+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+'\n'.join(dict.fromkeys(H1))+'\n'); print(len(out)-1,'kit lines',len(H1),'hand lines')
if __name__=="__main__": main()
