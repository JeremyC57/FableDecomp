"""letters.py : after the build, table of the rows with the letters of ??0 ??1 ??_G of CShaderBase in their objects at HEAD and with the kit -> letters.md"""
import subprocess,re,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_SHADERBASE_1/'; O=S+'lanes/CB2/w_C_SHADERBASE_1/C_SHADERBASE_1/_work/obj/'
hit=[l.split()[0] for l in open(R+'hit.txt') if l.strip()]; own=set(open(R+'in.txt').read().split())
def let(p):
    if not os.path.exists(p): return None
    d={}
    for l in subprocess.run(['llvm-objdump','-t',p],capture_output=True,text=True).stdout.split('\n'):
        m=re.search(r'\(sec +(\d+)\).* (\?\?(?:0|1|_G))CShaderBase@@([A-Z]AE)',l)
        if m and int(m[1])>0: d.setdefault(m[2],set()).add(m[3])
    return d
def par(a):
    g=['git','-C',S+'wt_cb2_h']; f=subprocess.run(g+['ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip()
    m=re.search(r'#include "\.\./src/compiled/\S*_(\w{8})\.cpp"',open(S+'wt_cb2_h/'+f,errors='replace').read()); return '0x'+m[1].upper()
out='| Row | `??0` | `??1` | `??_G` | Note |\n|---|---|---|---|---|\n'; miss=[]; pub=[]
for a in hit:
    h,n=let(O+a+'.head.obj'),let(O+a+'.new.obj')
    if h is None or n is None: miss.append(a); continue
    c=[]
    for k in ('??0','??1','??_G'):
        x,y=''.join(sorted(h.get(k,[]))),''.join(sorted(n.get(k,[])))
        if y[:1] in('Q','U'): pub.append((a,k))
        c.append('-' if not x and not y else '%s -> %s'%(x or '-',y or '-') if x!=y else x)
    out+='| 0x%s | %s | %s |\n'%(a.upper(),' | '.join(c),'thin row on %s, file unchanged'%par(a) if a not in own else 'protected until C_PRIMTAB_2, public since' if a=='00b8b630' else '')
open(R+'letters.md','w').write(out); print('rows',len(hit),'no object',miss,'public left',pub)
