"""finu5_ok.py KIT [line] : as finu_ok.py, for a kit whose pre-check stops at step 5 alone, at unused copies that main accepted by name (DIFFCOPY_REF.tsv). rc 0 only if every NEQ line of step 5 is a line
of DIFFCOPY_REF.tsv and the other way round, refchk.sh (the gate's harmless_copy.py) said yes to every one, and all other steps are clean. `line` puts the true result (stopped at step 5) into checks.txt. No PRE6 or REFOK line is written."""
import re,sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]
def no(x): print('FINU5 STOP',K,x); sys.exit(1)
o=open(L+'bk_%s.out'%K,errors='replace').read(); T=o.strip().split('\n'); i=max(n for n,l in enumerate(T) if l.startswith('== %s at'%K)); t='\n'.join(T[i:])
if not T[-1].startswith('PRE6 STOP '+K): no('last line is not PRE6 STOP')
if 'steps 1 to 4: KIT_%s_PRECHECK_PASS'%K not in t: no('steps 1 to 4')
for p,w in ((r'(?m)^4c: .* 0 BAD, 0 BAD VALUE','4c'),(r'(?m)^4d: .* 0 rows differ, 0 not read, 0 without an object','4d'),(r'(?m)^strong-definition pre-check:.*, 0 clashes,','6b clashes'),(r'(?m)^new-self check.*, 0 pre-existing outside copies','6b outside'),(r'(?m)^6: \d+ rows pass, 0 stop$','6'),(r'definers gained 0','owner link'),(r'(?m)^7b:  OK','7b'),(r'(?m)^3d: .*, 0 not cleared','3d')):
    if not re.search(p,t): no('step '+w)
n=int(re.search(r'(?m)^step 5 ahead: rows \d+, stops (\d+)$',t)[1]); a=re.findall(r'(?m)^NEQ \w+ (\w{8}) (\w{8}) (\S+)$',t)
if len(re.findall(r'(?m)^NEQ',t))!=len(a) or n!=len(a) or len(set(a))!=len(a): no('step 5: %d stops, %d lines read'%(n,len(a)))
R=[l.rstrip('\n').split('\t') for l in open(L+'extra/%s/DIFFCOPY_REF.tsv'%K) if l.strip()]; b=set()
for q in R:
    ad=[x.lower() for x in q if re.fullmatch(r'(0x)?[0-9A-Fa-f]{8}',x)]; sy=[x for x in q if x.startswith('?')]
    if len(ad)==2 and sy: b.add((frozenset(x.replace('0x','') for x in ad),sy[0]))
if {(frozenset(x[:2]),x[2]) for x in a}!=b or not a: no('step 5 and DIFFCOPY_REF.tsv differ')
r=L+'r/%s/refchk.out'%K; c=open(r).read().split('\n')
if os.path.getmtime(r)<os.path.getmtime(L+'bk_%s.out'%K): no('refchk.out is older than the pre-check')
for x in a:
    if not any(l.startswith(x[0]+' yes ') and x[2] in l and x[1] in l for l in c): no('refchk without a yes: '+x[0])
if len(sys.argv)>2:
    p=L+'r/%s/chk/checks.txt'%K; c=open(p).read()
    c,m=re.subn(r'(?m)^- Pre-check with all steps .*$',lambda _:'- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 5**, which lists the %d unused copies of DIFFCOPY_REF.tsv; harmless_copy.py of the gate allows each of them. Every other step is clean.'%n,c)
    if m!=1: no('no pre-check line in checks.txt')
    open(p,'w').write(c)
print('FINU5',K,'only stop is step 5,',n,'copies as recorded')
