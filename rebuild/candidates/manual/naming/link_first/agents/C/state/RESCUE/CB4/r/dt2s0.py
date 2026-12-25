"""dt2s0.py: slot-0 homes with made-up names of the tables whose constructor row is SAME with a whole table in deftab2 -> thin rows on the same unit, in/C_DEFTAB_2s/src; prints row class"""
import re,sys,os,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; sys.path.insert(0,L+'r')
import vt,pickle
src=open(L+'r/dt2sum.py').read().split("c=collections")[0]; sys.argv=['x',L+'r/deftab2.q.out']; exec(src)
O=L+'in/C_DEFTAB_2s/src/'; os.makedirs(O,exist_ok=True)
t=open(L+'r/defthin.py').read(); i=t.index('PD={}'); j=t.index('files={'); exec(t[i:j]); exec(t[t.index('def dtor'):t.index('for r,(c')])
fs=[os.path.basename(p)[-12:-4] for p in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()]
n=0; seen=set()
for r,d in rows.items():
    if d['st']!='SAME': continue
    u=re.search(r'#include "(.*)"',open(L+f'in/C_DEFTAB_2/src/{r}.cpp').read()).group(1); ua=u[-12:-4]
    for x in d['t']:
        nm,tab,sl,st=x.split()[:4]; a,b=sl.split('/')
        if a!=b or 'SHORT' in st or b!='25': continue
        c=nm[4:nm.index('@@6B')]; h='%08x'%vt.rd(int(tab,16)); want=f'??_G{c}@@UAEPAXI@Z'
        if vt.selfof.get(int(h,16))==want or h in seen: continue
        if h not in fs: print(h,c,'not landed'); continue
        seen.add(h); g=PD.get(want,{}); e=PD.get(want.replace('??_G','??_E',1),{}); ev=[]
        f=lambda q:', '.join(k+(' 0x'+v.upper().zfill(8) if v else '') for k,v in q.items())
        if g: ev.append(f(g)+(' has it' if len(g)==1 else ' have it'))
        if e: ev.append(f(e)+(' has' if len(e)==1 else ' have')+' the ??_E form')
        if not ev: ev=['no PDB has it; the class is the one of the table (RTTI)']; print(h,c,'NO PDB')
        dd=dtor(int(h,16))
        open(O+h+'.cpp','w').write(f"// {c}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{tab.upper()}: run the destructor 0x{dd:08X}, then free the object when flag bit 0 is set\n// Leaf: {want}\n// Name: written by the compiler; {', '.join(ev)}.\n// TU: VC7.1 writes it beside the class table, in the unit of 0x{ua.upper()}, included below with no code of its own (Option S).\n#include \"{u}\"\n"); n+=1
        # trial: the same object as the constructor's
        try: ob=dict((k,s) for k,s in []) 
        except Exception: pass
print(n)
