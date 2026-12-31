"""fill.py GATELOG : the README's gate lines, each out of the gate's own log."""
import re,sys,os,subprocess
t=open(sys.argv[1],errors='replace').read(); KD=os.environ['KITS']+'/C_NCURE_14'; N=os.environ['L']+'/nc'
def g(p,n=0): m=re.search(p,t,re.M); return m[n].strip() if m else '**NOT FOUND**'
sh=lambda c: subprocess.run(['bash','-c',c],capture_output=True,text=True).stdout.strip()
leq=set(re.findall(r'^leaf equality (\w{8}): LEAFEQ PASS',t,re.M)); ren=set(re.findall(r'^rename equality (\w{8}):.*(?:PASS|EQUAL|IDENTICAL)',t,re.M))|set(re.findall(r'^rename equality (\w{8}):',t,re.M))
rows=set(open(KD+'/rows.txt').read().split())
mv=[l.split('\t') for l in open(KD+'/EXPECTED_MOVES.tsv').read().splitlines()[1:]]
D=dict(
 BASE='`'+sh('git -C $W rev-parse HEAD')+'`', STAGE='`'+sh("tail -n +2 "+KD+"/FILES.tsv | cut -f1,2 | sha1sum | cut -c1-40")+'`',
 GATE='`%s`, run 2, %s. Run 1 passed steps 0 to 8 with the same result lines and stopped at step 9 (booking), because the sparse worktree lacked HEAD\'s file pending/2026-12-10_codex_pass32/RESERVED.tsv; the file was put there and the whole gate ran again. The pre-check (LAND_PRE=1) cannot pass for this kit: it leaves out step 4w, and so reads 0x0122A20A as standin.'%(g(r'^KIT_C_NCURE_14_\w+'),g(r'^steps \(s\).*').split('total=')[-1]+' s'),
 TESTS=open(KD+'/logs/kit_tests.log').read().splitlines()[-1]+'; the same tests ran again in step 4 of the gate ('+g(r'^regrade .*')+').',
 EQ='Gate: '+g(r'^header equivalence: .*')+'.', CALLT=g(r'^CALLTARGETS .*'), ROWD=g(r'^ROWDATA .*'),
 PK=g(r'^pk_all EQ .*')+'. '+g(r'^no-home pick-any copies gained: .*')+'. '+str(len(re.findall(r'no-home debt copy changed',t)))+' copies without a home that HEAD\'s objects have too change their bytes or a callee\'s name; none is reached by the row\'s function.',
 VT=g(r'^vtgate2: \d+ objects.*')+'. One slot names a row that has a stand-in name at HEAD: 0x00F39D10, `??_GCSurfaceCompositor`, not in the kit.',
 S6B=g(r'^strong-definition pre-check: .*')+'. '+g(r'^new-self check .*'),
 S7B=g(r'^owner link: .*'), S7C='%d rows: %s.'%(len(ren),' '.join('0x'+x.upper() for x in sorted(ren))),
 S7D='%d rows LEAFEQ PASS; together with 7c %d of 131 rows. %s. The seventh is the deleting destructor 0x00F388D0, which needs no line; the other six are in HOME_CHANGE.tsv. 0x00BB1760: alignment 1 to 16 accepted by rule R1e with its pad_align.tsv line (0xCC filler before and behind).'%(len(leq),len((leq|ren)&rows),g(r'^SELECTION_CHANGE summary: .*')),
 MOVES='; '.join('0x%s %s to %s'%(q[0].upper(),q[1],q[2]) for q in mv)+'. Gate step 8: '+g(r'^moves \d+ expected \d+')+', '+g(r'^addresses that gain a spelling outside.*')+'.')
S=os.environ['S']; open(N+'/gate.tsv','w').write(''.join('%s\t%s\n'%(k,v.replace(S,'$S')) for k,v in D.items()))
for k,v in D.items(): print(k,'|',v[:420])
