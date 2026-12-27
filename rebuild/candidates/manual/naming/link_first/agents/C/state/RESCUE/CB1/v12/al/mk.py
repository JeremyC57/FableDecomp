import os,re,subprocess
L=os.environ['L']; A=L+'/v12/al/'; R=os.environ['S']+'/wt_coord'
g=lambda a:[x for x in subprocess.run(['git','-C',R,'ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()][0]
rd=lambda a:subprocess.run(['git','-C',R,'show','HEAD:'+g(a)],capture_output=True).stdout.decode('latin-1').replace('\r','')
S='// Shape: definition_manager.obj is compiled for size, which aligns a function to one byte (its section has alignment 1 in FableWin.pdb and Ego_r.pdb): the size setting stands behind the includes, as in the Alloc rows.\n'
for a in ('004799a0','004e0860','004e0900','004ea1f0'):
    t=rd(a); o=S if a=='004799a0' else S.replace('definition_manager.obj','tc_register.obj')
    t,n=re.subn(r'// Shape: [^\n]*\n','',t); assert n==1
    i=t.index('#define'); t=t[:i]+o+t[i:]
    t,n=re.subn(r'(?ms)^namespace \{   // Fidelity: scaffolding.*?^\}\n','',t); print(a,'helpers',n)
    t=t.replace('#pragma optimize("", on)\n','').replace('#pragma optimize("s", on)   // the setting at the end of the unit counts for the template members and the destructor\n','').rstrip('\n')+'\n'
    if '#pragma optimize("s", on)' not in t: raise SystemExit(a)
    t=re.sub(r'\n*#pragma optimize\("s", on\)\n+','\n#pragma optimize("s", on)\n\n',t)
    if a in('004e0860','004e0900'): t=t.replace('#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE\n','').replace('#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE\n','')
    open(A+'src/%s.cpp'%a,'w').write(t)
t=rd('004e27e0'); open(A+'src/004e27e0.cpp','w').write(t)
for a,al in (('004d33b0','004d7c2d'),('004d50a0','004d8a6a')):
    t=rd(a); i=t.index('// TU:')
    t=t[:i]+'// TU: the unit of Alloc 0x%s, included below with no code of its own (Option S). VC7.1 writes the implicit constructor there, compiled for size, so its section has alignment 1, as in FableWin.pdb.\n#include "../%s"\n'%(al.upper(),g(al).replace('rebuild/',''))
    open(A+'src/%s.cpp'%a,'w').write(t)
