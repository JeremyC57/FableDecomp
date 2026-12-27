"""joinrows.py KIT.. : landed rows outside the draft whose file includes a file that the draft edits (they join the kit unedited), and rows of the draft that another waiting kit edits too (main, 2026-12-27).
HEAD = wt_cb2_h. Waiting kits = the list below; a kit that has landed is taken out by hand."""
import subprocess,re,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_h'; g=lambda *a: subprocess.run(['git','-C',W,*a],capture_output=True).stdout.decode('latin-1')
WAIT=[k for k in 'C_AISTATE_2 C_AISTATE_3 C_AISTATE_5 C_SIMPLEPOOL_1 C_INVSCREEN_1 C_OPINIONVEC_1 C_PSCTAB_1'.split()]
F={f[-12:-4]:f for f in g('ls-files','rebuild/src/compiled').split('\n') if f.endswith('.cpp')}; inc={}
for l in g('grep','-n','#include "../src/compiled/','HEAD','--','rebuild/src/compiled').split('\n'):
    m=re.match(r'HEAD:\S*_([0-9a-f]{8})\.cpp:\d+:.*?([0-9a-f]{8})\.cpp"',l)
    if m: inc.setdefault(m[2],[]).append(m[1])
rows=lambda k: open(S+'lanes/CB2/r/%s/in.txt'%k).read().split()
C={}
def edited(k,a):
    if (k,a) not in C:
        C[k,a]= a not in F or g('show','HEAD:'+F[a])!=open(S+'lanes/CB2/r/%s/e/%s.cpp'%(k,a),encoding='latin-1',newline='').read()
    return C[k,a]
TI={}
for l in g('grep','-n','#include "../tests/','HEAD','--','rebuild/tests').split('\n'):   # tests that include another row's test (C_SIMPLEPOOL_1, include_gate stop, 2026-12-27)
    m=re.match(r'HEAD:\S*_([0-9a-f]{8})_test\.cpp:\d+:.*?([0-9a-f]{8})_test\.cpp"',l)
    if m: TI.setdefault(m[2],[]).append(m[1])
PAR={}
for q,A in inc.items():
    for a in A: PAR.setdefault(a,[]).append(q)
def touched(k,a,seen=()):   # edited, or includes (through other landed rows) a file the draft edits (0x008FD56A < 0x008FF271 < 0x0090215C, 2026-12-27)
    r=a in rows(k) and edited(k,a)
    return r or any(q not in seen and touched(k,q,seen+(a,)) for q in PAR.get(a,[]))
for k in sys.argv[1:]:
    fp=S+'lanes/CB2/r/%s/patch.final'%k; ET=set(re.findall(r'(?m)^\+\+\+ b/rebuild/tests/\S*_([0-9a-f]{8})_test\.cpp',open(fp,errors='replace').read())) if os.path.exists(fp) else set()
    for p in sorted(ET):
        for a in TI.get(p,[]):
            if a not in rows(k): print('JOIN BY TEST',k,a,'its test includes the changed test of',p)
    R=set(rows(k)); n=0
    for p in sorted(R):
        for a in inc.get(p,[]):
            if a not in R and touched(k,p): n+=1; print('JOIN',k,a,'includes',p,''.join(' | also in '+o+(' (edited there)' if edited(o,a) else '') for o in WAIT if o!=k and a in rows(o)))
    for a in sorted(R):
        for o in WAIT:
            if o!=k and a in rows(o): print('ALSO',k,a,'edited' if edited(k,a) else 'unedited','| in',o,'edited' if edited(o,a) else 'unedited')
    print('JOINROWS',k,'rows',len(R),'to join',n)
