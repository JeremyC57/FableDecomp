"""uvar.py KIT UNIT SPEC.py ROW.. : variants of r/KIT/units/UNIT.cpp (V={'name':[(old,new)]}) tried against ROWs; prints equal or the first differing instructions"""
import sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K,U,SP=sys.argv[1:4]; rows=sys.argv[4:]; g={}; exec(open(SP).read(),g)
for v,ed in g['V'].items():
    t=open(f'{L}/r/{K}/units/{U}.cpp').read()
    for o,n in ed: assert t.count(o)>=1,(v,o[:60]); t=t.replace(o,n)
    d=f'{L}/r/C_VAR_u{v}'; os.makedirs(d+'/e',exist_ok=True); os.makedirs(d+'/cmp',exist_ok=True)
    if os.path.lexists(d+'/inc'): os.unlink(d+'/inc')
    os.symlink(f'{L}/r/{K}/inc',d+'/inc')
    for a in rows: open(f'{d}/e/{a}.cpp','w').write(t)
    r=subprocess.run(['bash',L+'/r/trn19.sh','C_VAR_u'+v,'o']+rows,capture_output=True,text=True)
    for l in open(d+'/o'):
        if l[:8] in rows: print(v,l[:170].rstrip())
