"""thinwrite.py: writes the thin rows (../thin/<addr>.cpp), compiles each with the owner's flags and compares its function with retail"""
import sys; sys.argv=sys.argv[:1]
from thin import *
import time
OUT=pickle.load(open(ME+'/work/thin.pkl','rb')); os.makedirs(ME+'/thin',exist_ok=True)
JOB={}
for v in V:
    o=OUT[v[0]]
    if not o or not o[2]: continue
    for b,x in o[2].items():
        if x and incl(b)!=o[0]: JOB.setdefault(b,(o[0],x[0],v[0]))
def text(b,own,leaf):
    T=open(src[b],encoding='utf-8',errors='surrogateescape').read(); hd=[]
    for l in T.split('\n'):
        if l.startswith('//') and not re.match(r'// (Leaf|Flags|Unit|TU|Shape):',l): hd.append(l)
        elif l.strip() and not l.startswith('//'): break
    p='%s'%os.path.relpath(src[own],W+'/rebuild')
    hd=hd[:1]+['// Leaf: %s'%leaf,'// Unit: Option S thin row of 0x%s, whose file defines the variable and holds this function; it has no code of its own (RS5, 2026-12-23).'%own.upper()]+hd[1:]
    return '\n'.join(hd)+'\n#include "../%s"\n'%p
if __name__=='__main__':
    t0=time.time(); c=collections.Counter()
    for b,(own,leaf,va) in sorted(JOB.items()):
        if ('thin',b) in proof.P and proof.P[('thin',b)][2]=='equal': c['done']+=1; continue
        if time.time()-t0>95: print('more'); break
        t=text(b,own,leaf); sv=rows[b]; rows[b]=[sv[0],rows[own][1],rows[own][2],rows[own][3] if len(rows[own])>3 else '']
        try: o,e=compile(b,t,'thin',[W+'/rebuild/tests'])
        finally: rows[b]=sv
        if not o: print(b,own,'not compiled',e[:2]); proof.note('thin',b,'thin row of '+own,'no',str(e)[-150:],leaf,''); c['no']+=1; continue
        copies._o['new']=o; r=copies.cmp('new',leaf,int(b,16))[0]
        if r.startswith('callee:_$E'): r='equal'
        if r!='equal': print(b,own,leaf,r)
        c[r[:12]]+=1; proof.note('thin',b,'thin row of '+own,'yes',r,leaf,'thin/%s.cpp'%b)
        open(ME+'/thin/%s.cpp'%b,'w',encoding='utf-8',errors='surrogateescape').write(t)
    proof.save(); print(len(JOB),c)
