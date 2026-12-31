"""testsall.py KIT : main, 2026-12-31 (C_ONE_11: an unwind row's own copy of its parent's test was not respelled, LINK_FAIL in the build). Every row of r/KIT/in.txt that has a test (r/KIT/et/ROW.cpp or a test file at the head,
unwind and thin rows too) must stand as PASS in r/KIT/ktest.out, which ktest.sh writes (compile, link, run on the kit's sources), and that file must be newer than every text, test and header of the kit.
Last line TESTS n of m PASS; a FAULT line for each row that is not PASS or not run. Exit 1 then."""
import sys,os,re,glob,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; K=sys.argv[1]; R=S+'lanes/CB2/r/%s/'%K; bad=0
rows=open(R+'in.txt').read().split(); T={}
for f in subprocess.run(['git','-C',S+'wt_cb2_h','ls-tree','-r','--name-only','HEAD','rebuild/tests'],capture_output=True,text=True,check=True).stdout.split('\n'):
    m=re.search(r'_([0-9a-f]{8})_test\.cpp$',f)
    if m: T.setdefault(m[1],[]).append(f)
own={os.path.basename(f)[:8] for f in glob.glob(R+'et/*.cpp')}; has=[a for a in rows if a in T or a in own]
o=R+'ktest.out'; P={}
if not os.path.exists(o): print('FAULT tests: no ktest.out, run ktest.sh'); sys.exit(1)
for l in open(o,errors='replace'):
    m=re.match(r'([0-9a-f]{8})\s+(\S+)',l)
    if m: P.setdefault(m[1],[]).append(m[2])
late=[f for d in ('e/*.cpp','et/*.cpp','inc/**/*.h') for f in glob.glob(R+d,recursive=True) if os.path.getmtime(f)>os.path.getmtime(o)]
if late: bad+=1; print('FAULT tests: ktest.out is older than',len(late),'files, e.g.',late[0][len(R):])
if not open(o).read().rstrip().endswith('KTEST_DONE'): bad+=1; print('FAULT tests: ktest.out has no end line')
ok=0
for a in has:
    if P.get(a) and set(P[a])=={'PASS'}: ok+=1
    else: bad+=1; print('FAULT tests:',a,' '.join(P.get(a,['not run'])))
for a in rows:
    if a not in has: print('NOTE no test at all:',a)
print('TESTS %d of %d PASS'%(ok,len(has))); sys.exit(bool(bad))
