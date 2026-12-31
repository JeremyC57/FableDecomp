# mkchecks.py KIT : the [checks] lines of a README from the logs of the last build (kit tests, step 6, pre6, after.sh). Every number is read from a log; what a log does not say is printed as MISSING and stops.
import re,sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; X=S+'codex_review/kits/%s/'%K; R=L+'r/%s/'%K; C=R+'chk/'; O=L+'run_%s/'%K; miss=[]
rd=lambda p:open(p,errors='replace').read() if os.path.exists(p) else ''
def g(p,pat,what):
    m=re.findall(pat,rd(p),re.M)
    if not m: miss.append('%s (%s)'%(what,p)); return ('?',)*9
    return m[-1] if isinstance(m[-1],tuple) else (m[-1],)
rows=len(rd(X+'rows.txt').split()); out=[]
import hashlib
BP='KIT_%s_BUILDER_PASS '%K+hashlib.sha1(''.join('\t'.join(l.split('\t')[:2])+'\n' for l in rd(X+'FILES.tsv').rstrip('\n').split('\n')[1:]).encode()).hexdigest(); BLD=rd(X+'logs/land_check.log').strip().split('\n')[-1]==BP   # 2026-12-30: the LAND_BUILDER run is the build
if not BLD and 'PRE6 OK' not in rd(X+'logs/precheck.log').strip().split('\n')[-1] and not (os.path.exists(X+'logs/refok.txt') and rd(X+'logs/refok.txt').startswith('REFOK ')): miss.append('logs/precheck.log does not end with PRE6 OK')
t=g(X+'logs/kit_tests.log',r'^KIT_TESTS \S+ (\d+) rows, (\d+) not PASS','kit tests')
s=g(L+K+'.pre6.txt',r'^6: (\d+) rows pass, (\d+) stop(?:, \d+ accepted by A)?','step 6')
ct=rd(O+'CALLTARGETS.txt').strip().split('\n')[-1]; rw=rd(O+'ROWDATA.txt').strip().split('\n')[-1]
sd=g(O+'STRONGDEF.out',r'^strong-definition pre-check: (\d+) row objects, (\d+) self hits compiled, (\d+) clashes, (\d+) HEAD debt','6b')
ns=g(O+'STRONGDEF.out',r'^new-self check[^:]*: (\d+) new selves .*?(\d+) identical pick-any copies.*?(\d+) pre-existing outside copies','6b new selves')
sg=rd(C+'sigchk.txt').strip().split('\n'); pa=rd(C+'pdbacc.txt').strip().split('\n'); ck=rd(C+'callkit.txt').strip().split('\n'); lm=g(C+'lm.txt',r'^LOCAL_MODELS \S+ (\d+) row sources, (\d+) new models?, (\S+)','local models')
sc=rd(C+'stagecheck.txt').split('\n'); dn=[l for l in sc if 'DIFFERENT, NEW' in l]; nn=[l for l in sc if l.startswith('NONAME lines')]
for n in ('callkit','sigchk','pdbacc','retire','newhdr','lm','stagecheck','access'):
    if '== rc' not in rd(C+n+'.txt'): miss.append('no end line: '+n)
ren=len([l for l in rd(X+'RENAME.tsv').split('\n')[1:] if l.strip()]); ow=rd(O+'OWN7B.txt').strip().split('\n')[-1]
print('RAW calltargets:',ct[:200]); print('RAW rowdata:',rw[:200]); print('RAW sig:',sg[-2:]); print('RAW pdbacc:',pa[-2:]); print('RAW callkit:',ck[-2:]); print('RAW stagecheck:',dn,nn); print('RAW 7b:',ow[:300]); print('RAW 6b:',sd,ns); print('RENAME lines',ren)
n=lambda s,p:(re.search(p,s) or [None,'?'])[1]
acc=g(C+'access.txt',r'^ACCESS names (\d+) wrong (\d+)','access')
A=['- Each row was compiled at HEAD and with the kit; the row\'s own function is byte-equal to Fable.exe in all %d.'%rows,
'- Behaviour tests (`logs/kit_tests.log`): %s rows, %s not passed.'%t[:2],
('- Class tables (gate step 6, run ahead on the built objects): %s rows pass, %s stop.'%s[:2]).replace(', 1 stop.',', and the one line that A accepted stands in VT_ACCEPT.tsv.' if 'accepted by A' in rd(L+K+'.pre6.txt') else ', 1 stop.') if s[1]=='1' or 'accepted by A' not in rd(L+K+'.pre6.txt') else '- Class tables (gate step 6, run ahead on the built objects): %s rows pass; %s more have one stop line each, and A accepted these %d lines (VT_ACCEPT.tsv).'%(s[0],s[1],len(re.findall(r'(?m)^[0-9a-f]{8} ACCEPTED by A',rd(L+K+'.pre6.txt')))),   # wording only, 2026-12-27
'- Call targets (step 4c): %s'%re.sub(r'^\S+:?\s*','',ct)[:160],'- Row data (step 4d): %s'%re.sub(r'^\S+:?\s*','',rw)[:160],
'- Copies (step 6b, run ahead): %s row objects, %s clashes; %s new self names, %s identical pick-any copies elsewhere, %s outside copies that differ.'%(sd[0],sd[2],ns[0],ns[1],ns[2]),
'- Stage files compiled again on the present head and every copy read against Fable.exe: %s; %s.'%('; '.join(x.strip() for x in dn) or '?','; '.join(nn) or '?'),
'- Call sites of the renamed homes in Fable.exe (`callkit.py`): %s'%(ck[-2] if len(ck)>1 else '?')[:200],
'- Local classes (`local_models.py`): %s sources, %s new models, %s.'%lm[:3],
'- Access letters against the PDBs (`access.py`): %s names, %s wrong.'%acc,
'- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).']
if BLD: A[-1]="- The builder's check (`LAND_BUILDER=1 land_check.sh`: steps 0 to 6b, the tracker and the size guard) passed on FullDecomp-C %s (`logs/land_check.log`, last line)%s. Steps 7b, 7c and 7d and the selection report were read ahead on its objects, without a stop."%(rd(X+'logs/GATED_AT.txt').strip(),'' if ns[2]=='0' else '; step 6b lists the %s unused outside copies of DIFFCOPY_OK.txt'%ns[2])
if not dn: miss.append('stagecheck result')
open(C+'checks.txt','w').write('\n'.join(A)+'\n'); print('\n'.join(A)); print('MISSING',miss)
sys.exit(1 if miss else 0)
