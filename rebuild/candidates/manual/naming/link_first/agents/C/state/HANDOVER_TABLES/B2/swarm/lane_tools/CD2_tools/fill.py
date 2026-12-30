# fill.py KIT DRAFT BASESHA: write the draft into the kit's README with the facts of the logs (PREBASE STEPS STEP6 TESTLINE); GATEDSHA stays for gates.sh. Prints the placeholders left.
import os,re,sys
K,D,B=sys.argv[1:4]; L=os.environ['L']+'/'; t=open(D).read(); pb=open(L+K+'.pb.log').read(); g=lambda p,s=pb:re.search(p,s,re.M)
c=lambda n:format(int(n),',')
wit='step 4w (full gate) renews the line' in pb and re.search(r'^tracker after 4w \w+ agree_std$',pb,re.M); assert ('PRECHECK_PASS' in pb or wit) and 'PREBDONE' in pb,pb
s4=g(r'step4 regrade (\d+) / (\d+)'); assert s4[1]==s4[2]
ct=g(r'CALLTARGETS .*?: (\d+) references, (\d+) BAD, (\d+) BAD VALUE, (\d+) stand-in, (\d+) names without'); rd=g(r'ROWDATA .*?: (\d+) rows read, (\d+) things compared, (\d+) rows differ, (\d+) not read')
rc=g(r'^6b rc (\d+)')[1]; assert g(r'^7b OK') and not g(r'STOP7b'),'step 7b'; ol=g(r'LNK2005 symbols or definers gained (\d+)'); assert ol[1]=='0'
sd=g(r'(\d+) clashes, (\d+) HEAD debt'); sel=open(L+K+'.sd.txt').read(); sn=re.search(r'selection-change check.*?: (\d+) symbols',sel); print('selection:',sn[0] if sn else '?')
print('calltargets',ct[0],'|',rd[0],'| 6b',rc,sd[0]); assert ct[2]==ct[3]==rd[3]==rd[4]==rc==sd[1]=='0'
PC='pre-check PASS' if not wit else 'pre-check: every step passes but the tracker, which reads 0x0122A790 as open there, because the pre-check leaves out step 4w; with step 4w run on the finished objects (1 line renewed) the tracker reads it as before (`agree_std`)'
steps=PC+f'; step 4: {s4[1]} of {s4[2]} rows; step 4c: {c(ct[1])} references, 0 BAD'+(f', {ct[4]} calls whose name is not that of the home (listed at the top)' if ct[4]!='0' else '')+f'; step 4d: {rd[1]} rows, 0 differ; step 6b: exit code 0, 0 clashes'+(f', {sd[2]} strong copies as at HEAD' if sd[2]!='0' else '')+'; step 7b (link of the owners\' new objects): 0 symbols defined twice that HEAD does not have.'
from collections import Counter
n=Counter(x.split()[1] for x in open(L+K+'.step6.txt') if re.match(r'^[0-9a-f]{8} \w',x)); assert 'STOP' not in n,n
six=', '.join(f'{n[k]} {k}' for k in ('OK','BETTER','RECORD') if n[k])
kt=open(os.environ['KITS']+'/'+K+'/logs/kit_tests.log').read().strip().split('\n')[-1]; m=re.search(r'(\d+) rows, (\d+) not PASS',kt); assert m[2]=='0',kt
for a,b in (('BASESHA',B),('PREBASE',g(r'^base (\w+)')[1]),('STEPS',steps),('STEP6',six),('TESTLINE',f'{m[1]} rows, 0 not PASS')): t=re.sub(r'\b'+a+r'\b(\.(?=\s|$))?',lambda x:b if a!='STEPS' else b,t) if a=='STEPS' else re.sub(r'\b'+a+r'\b',b,t)
open(os.environ['KITS']+'/'+K+'/README.md','w').write(t); print('left:',sorted(set(re.findall(r'\b(?!FABLE|HEAD|BAD|PASS|OK|BETTER|RECORD|COMDAT)[A-Z]{5,}[0-9]*\b',t))))
