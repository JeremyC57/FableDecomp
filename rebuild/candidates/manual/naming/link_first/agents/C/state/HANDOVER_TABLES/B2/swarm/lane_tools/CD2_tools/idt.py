# idt.py ROWFILE TEXTDIR LINE [FLAG]: each row's text with LINE (a #define) before its first include of engine/CScriptThing.h (and FLAG added): own function, ??_GCIsThingAlive, ??1CIsThingAlive, ??_GCScriptThing against Fable.exe (exe() of prhome.py)
import os,sys,re,subprocess; a4=sys.argv; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
AD.update({'??_7CBaseClass@@6B@':None}); H=[('??_GCIsThingAlive'+N+'UAEPAXI@Z',0xcdf160),('??1CIsThingAlive'+N+'UAE@XZ',0xe241b0),('??_GCScriptThing@@UAEPAXI@Z',0x4ab170),('??1CScriptThing@@UAE@XZ',0x4aa840)]
for a in open(a4[1]).read().split():
    s=ent[a]['Source']; t=open(a4[2]+'/rebuild/src/compiled/'+s,encoding='latin-1',newline='').read(); i=t.find('#include "engine/CScriptThing.h"')
    if i<0:   # a local class: its declared destructor gets the empty body
        k=re.search(r'(?m)^(.*~CScriptThing\(\));',t); 
        if not k: print(a,'no destructor line'); continue
        t2=t[:k.end(1)]+' { }'+t[k.end():]
    q=f'{L}/nv/{a}.i.cpp'; open(q,'w',encoding='latin-1',newline='').write(t2 if i<0 else t.rstrip()+'\n'+a4[3][4:]+'\n' if a4[3][:4]=='END:' else t[:i]+a4[3]+'\n'+t[i:]); R=[]
    for w,p in(('b',a4[2]+'/rebuild/src/compiled/'+s),('i',q)):
        o=f'{L}/nv/{a}.{w}.obj'
        if w=='b' and os.path.exists(o): R.append(g(o)); continue
        r=subprocess.run(['nice','-n','15','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',p,o]+(ent[a].get('CompilerFlags') or '').split()+(a4[4:] if w=='i' else []),capture_output=True,text=True)
        if not os.path.exists(o): print(a,'COMPILE',(r.stdout+r.stderr)[-200:]); break
        R.append(g(o)); 
        if w=='i': os.remove(o)
    if len(R)<2: continue
    b,n=R; m=max((k for k in b if not k.startswith('??_7')),key=lambda k:len(b[k][0])); nz=lambda v:(v[0],[(o,x if not x.startswith('$') else '$',t) for o,x,t in v[1]])
    print(a,'own','EQUAL' if m in n and nz(b[m])==nz(n[m]) else 'DIFF %d v %s'%(len(b[m][0]),len(n[m][0]) if m in n else '-'),*[f'| {f[:18]} '+('-' if f not in n else exe(n[f],h)[:60]) for f,h in H],'| new',len(set(n)-set(b)),flush=True)
