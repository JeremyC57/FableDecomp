# varsplit.py: for v8/varuse.txt: compile every landed user row (text of HEAD) and the initializer; symbol and storage at the place that holds the variable
import sys,os,re,struct; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
from concurrent.futures import ThreadPoolExecutor
O=os.environ['L']+'/obj/vs'; os.makedirs(O,exist_ok=True); H=os.environ['H']
def syms(p):
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; sp,n=struct.unpack_from('<II',d,8); st=sp+18*n; i=0; S={}
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; nm=(d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')).decode('latin1'); v,sec,t,c,x=struct.unpack_from('<IhHBB',r,8); S[i]=(nm,v,sec,c); i+=1+x
    refs=set()
    for k in range(ns):
        q=struct.unpack_from('<8sIIIIIIHHI',d,20+40*k)
        for j in range(q[7]):
            a,si,t=struct.unpack_from('<IIH',d,q[5]+10*j); refs.add(S[si])
    return S,refs
def comp(a):
    o=O+'/%s.obj'%a
    if not os.path.exists(o): cc(src(a),o,flags(a))
    return a
L_=[l.split() for l in open(os.environ['L']+'/v8/varuse.txt')]
landed=set(cat()); use={}
for l in L_: use[l[0]]=(l[1],l[2],sorted({x.split('+')[0] for x in l[3:] if x!='-'}))
todo={u for v in use.values() for u in v[2]}|{v[0] for v in use.values()}
with ThreadPoolExecutor(2) as ex: list(ex.map(comp,[a for a in todo if a in landed and src(a)]))
for e,(i,v,U) in sorted(use.items()):
    S,_=syms(O+'/%s.obj'%i); var=[x[0] for x in S.values() if x[2]>0 and x[3] in(2,3) and x[0].startswith('?') and ('CCharString@@' in x[0] or 'CWideString@@' in x[0]) and '3V' in x[0]] or [x[0] for x in S.values() if x[2]==0 and x[1]>0]
    b=var[0].split('@')[0] if var else '?'; print(e,i,v,var[:2])
    for u in U:
        o=O+'/%s.obj'%u
        if not os.path.exists(o): print('    ',u,'NO OBJECT' if u in landed else 'not landed'); continue
        Su,R=syms(o); h=[(x[0],'DEFINES' if x[2]>0 or (x[2]==0 and x[1]>0) else 'extern') for x in Su.values() if x[0].split('@')[0]==b and '3' in x[0]]
        print('    ',u,h or '- other name')
