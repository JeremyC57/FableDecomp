"""finu_ok.py KIT [line] : yes (rc 0) only if the pre-check of KIT ends with PRE6 STOP, its one stop is "6b: outside copies that differ are listed", and the listed pairs are exactly those of DIFFCOPY_OK.txt. With `line` it puts the true result of the pre-check into chk/checks.txt."""
import re,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]
def no(x): print('FINU STOP',K,x); sys.exit(1)
o=open(L+'bk_%s.out'%K,errors='replace').read(); t=open(L+K+'.pre6.txt',errors='replace').read(); T=t.strip().split('\n')
if not T[-1].startswith('PRE6 STOP '+K) or not o.strip().split('\n')[-1].startswith('PRE6 STOP '+K): no('last line is not PRE6 STOP')
if 'steps 1 to 4: KIT_%s_PRECHECK_PASS'%K not in o: no('steps 1 to 4')
if len(re.findall(r'(?m)^6b: ',t))!=1 or '6b: outside copies that differ are listed' not in T: no('step 6b')
for p,w in ((r'(?m)^step 5 ahead: rows \d+, stops 0$','5'),(r'(?m)^4c: .* 0 BAD, 0 BAD VALUE','4c'),(r'(?m)^4d: .* 0 rows differ, 0 not read, 0 without an object','4d'),(r'(?m)^strong-definition pre-check:.*, 0 clashes,','6b clashes'),(r'(?m)^6: \d+ rows pass, 0 stop','6'),(r'(?m)^7b:  OK','7b')):
    if not re.search(p,t): no('step '+w)
a={(x.lower(),y.lower()) for x,y in re.findall(r'(?m)^OUTSIDE\s+0x([0-9A-F]{8}) .*? v 0x([0-9A-F]{8}) ',open(L+'run_%s/OUTSIDE_COPIES.txt'%K).read())}
b={(x.lower(),y.lower()) for x,y in re.findall(r'(?m)^- home 0x([0-9A-F]{8}) \S+(?: \(.*?copy in |: )0x([0-9A-F]{8})[ ,]',open(L+'extra/%s/DIFFCOPY_OK.txt'%K).read())}
if a!=b or not a: no('lists differ: %s'%sorted(a^b))
if len(sys.argv)>2:
    p=L+'r/%s/chk/checks.txt'%K; c=open(p).read()
    c,n=re.subn(r'(?m)^- Pre-check with all steps .*$','- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 6b**, which lists the %d unused outside copies (`logs/precheck.log`, last line; DIFFCOPY_OK.txt). Every other step passed on this build.'%len(a),c)
    if n!=1 and 'LAND_BUILDER=1' not in c: no('no pre-check line in checks.txt')   # 2026-12-30: mkchecks.py writes the line of the LAND_BUILDER run itself
    open(p,'w').write(c)
print('FINU',K,'only stop is 6b,',len(a),'copies as recorded')
