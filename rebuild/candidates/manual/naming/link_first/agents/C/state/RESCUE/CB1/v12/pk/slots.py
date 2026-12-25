"""slots.py TABLE N...: slots of a table in Fable.exe with the home's names (HEAD self line, R1 new name)"""
import os,sys,subprocess
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
v={l.split('\t')[0]:l.split('\t')[1] for l in subprocess.run(['git','-C',W,'show','HEAD:rebuild/oracles/self_symbols.tsv'],capture_output=True,text=True).stdout.split('\n') if '\t' in l}
r={}
for f in('PLAN.tsv','PLAN_2.tsv','PLAN_3.tsv'):
    for l in open(os.environ['S']+'/r2/R1/'+f):
        q=l.split('\t')
        if len(q)>12 and q[3].startswith('?'): r[q[12].strip()]=q[3]
import glob
rows={}
for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split():
    rows[l[-12:-4]]=l.split('/')[-1]
t=int(sys.argv[1],16)
for i in range(int(sys.argv[2])):
    a='%08x'%dw(t+4*i); print(i,a,v.get(a) or ('row '+rows[a] if a in rows else 'NO ROW'),'' if r.get(a) in(None,v.get(a)) else '-> '+r[a])
