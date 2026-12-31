"""finx_ok.py KIT : may fin.sh go on although build6.sh ended with PRE6 STOP? Only when exekit was its one stop and exekit has been repeated without a stop on the SAME objects and the SAME stage
(main, 2026-12-30, C_WCURE_13: the number of an unnamed namespace, names_here.tsv, is known only from the built objects; "no new build for that"). Writes no PRE6 line. Exit 0 and one line, else exit 1 and the reason."""
import sys,os,re,glob,hashlib,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; X=S+'codex_review/kits/%s/'%K; O=L+'run_%s/'%K
def no(t): print('FINX',K,'no:',t); sys.exit(1)
rd=lambda p: open(p,errors='replace').read() if os.path.exists(p) else ''
t=rd(L+K+'.pre6.txt').rstrip('\n').split('\n')
if not t[-1].startswith('PRE6 STOP '+K): no('the last run did not end with PRE6 STOP')
bad=[l for l in t[:-1] if 'not clean' in l or 'refused' in l or re.search(r'\bSTOP\b',l)]
if bad!=['exekit: not clean (run_%s/EXEKIT.txt)'%K]: no('another stop than exekit: '+' | '.join(b[:120] for b in bad))
fp=hashlib.sha1(''.join('\t'.join(l.split('\t')[:2])+'\n' for l in rd(X+'FILES.tsv').rstrip('\n').split('\n')[1:]).encode()).hexdigest()
if rd(X+'logs/land_check.log').strip().split('\n')[-1]!='KIT_%s_BUILDER_PASS %s'%(K,fp): no("land_check.log does not end with this stage's BUILDER_PASS")
if not rd(X+'logs/precheck.log').strip().endswith('KIT_%s_PRECHECK_PASS'%K): no('no PRECHECK_PASS')
sha=subprocess.run(['bash',S+'lanes/CB1/t/stagesha.sh',K],capture_output=True,text=True,env=dict(os.environ,KITS=S+'codex_review/kits')).stdout.split()[-1]
if ('stage at the start: '+sha) not in t: no('the stage is not the one of the run')
e=S+'research/rd_%s/exe.out'%K; x=rd(e).strip().split('\n'); n=len(rd(X+'rows.txt').split())
if x[-1]!='rc 0 stage '+sha: no('exekit: '+x[-1])
if 'EXE %s rows %d equal to Fable.exe %d other bytes 0 other target 0'%(K,n,n) not in x: no('exekit does not say that all %d rows are equal'%n)
ob=glob.glob(O+'lv/*/*/*/*.obj')
if not ob or max(map(os.path.getmtime,ob))>os.path.getmtime(L+K+'.pre6.txt') or os.path.getmtime(e)<os.path.getmtime(L+K+'.pre6.txt'): no('the objects are not those of the run, or exekit was not repeated behind it')
print('FINX',K,'exekit was the only stop of the run; repeated on its objects:',x[-1])
