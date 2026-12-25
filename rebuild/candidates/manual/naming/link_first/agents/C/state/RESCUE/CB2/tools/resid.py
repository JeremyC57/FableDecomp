"""resid.py 'Class::member' SYMBOL TARGET : which landed rows make respell_batch.residual_ok keep the table line (cwd = tree)"""
import sys,os,subprocess
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
pat,x,tg=sys.argv[1:4]
import re
E=CP.entries('.') if hasattr(CP,'entries') else None
P_,miss=CP.pairs('.',os.environ['CENSUS_CACHE'])
print('missing census',len(miss),miss[:10])
src={}
b=open('rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'.*?Source = '([^']*)'",b,re.S): src[m.group(2).replace('\\','/')]=m.group(1)
h=subprocess.run(['grep','-rlE',r'\b%s\b'%pat,'rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
for f in h:
    a=src.get(f.replace('rebuild/src/compiled/',''))
    if a is None or a+'#self' not in P_ or [x,tg] in [list(q) for q in P_.get(a,[])]: print(f,a,a and a+'#self' in P_)
