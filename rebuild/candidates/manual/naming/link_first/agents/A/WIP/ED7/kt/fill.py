"""fill.py KIT : README.md of the kit from README.body.md; every number from the logs of the run"""
import os,re,sys
k=sys.argv[1]; L=os.environ['L']; K=L+'/kit_%s/'%k; KD=os.environ['KITS']+'/%s/'%k; t=open(K+'README.body.md').read()
def g(f,p):
    m=[l.rstrip() for l in open(f,errors='replace') if re.search(p,l)]; assert m,(f,p); return m[-1]
V=[l.split('\t') for l in open(K+'variants.tsv') if l.strip()]; N=len(V); P=sum(v[1]=='PASS' for v in V); A=L+'/afterT_%s.log'%k
H=os.popen("tail -n +2 %sFILES.tsv | cut -f1,2 | sha1sum"%KD).read()[:40]; nf=sum(1 for _ in open(KD+'FILES.tsv'))-1
hd=[l.rstrip() for l in open(L+'/build_%s.log'%k,errors='replace') if l.startswith('--headers:')][-1:]   # no such line when the kit changes no header
C=[g(L+'/build_%s.log'%k,'^build:'),*hd,'3d: '+g(A,'orphan_check rc'),g(KD+'logs/orphan3d.log','symbols lose their last')]+[g(KD+'logs/ownlink_unit.log' if p=='^OWNLINK' and sum(1 for _ in open(KD+'OPTION_S.tsv'))>1 else A,p) for p in('^strong-definition','^new-self check','^OWNLINK','^CALLTARGETS','^SLOT_CHECK','^class tables with','^strict leaf','^KIT_TESTS','^PKGATE')]+([g(A,'^link: ')] if open(KD+'ROWS.txt').read().strip() else [])+[g(K+'prebuild.txt','^alignment:'),g(KD+'logs/precheck.log','PRECHECK_PASS')]
M=K+'moves_diff.txt'; S={'MOVES':'the two lists are equal.' if os.path.exists(M) and not open(M).read().strip() else 'THEY DIFFER','N':N,'F':N-P,'P':P,'CHECKS':'\n'.join(C),'HASH':'%s (%d files)'%(H,nf),'HOME':g(KD+'logs/home_change.txt','summary').split('summary: ')[1],'HDR':open(K+'equiv.txt').read().strip(),'ROWS':sum(1 for l in open(K+'rows.lst') if l.strip())}
for a,b in S.items(): t=t.replace('@%s@'%a,str(b))
q=re.sub(r'`[^`]*`|```.*?```','',t,flags=re.S); assert not re.search(r'@[A-Z]+@',q),re.findall(r'@[A-Z]+@',q)
open(K+'README.md','w').write(t); open(KD+'README.md','w').write(t); print('ok',N,P,nf)
