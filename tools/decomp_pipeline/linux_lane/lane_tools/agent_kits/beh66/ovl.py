# ovl.py <Class> <vftable> <basevftable>: mkib override args ("acc|decl|cmt") for the slots bound to <Class> spellings differing from the base.
import os,sys,re,subprocess
exec(open(os.environ['A']+'/tools/vtdiff.py').read().split('sv={')[0])
C,v,b=sys.argv[1],int(sys.argv[2],16),int(sys.argv[3],16); s=vt(v); t=vt(b)
for k in range(1,len(s)):
    if k<len(t) and s[k]==t[k]: continue
    sp=nm('%08x'%s[k])
    if not re.match(r'\?\w+@'+C+'@@',sp): print('NOTOWN',k,sp,file=sys.stderr); continue
    d=subprocess.run(['llvm-undname',sp],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    acc,rest=d.split(': ',1); rest=rest.replace(f'__thiscall {C}::','').replace('(void)','()')
    print(f'{acc}|{rest};|slot {k} 0x{s[k]:08X} {sp}, the landed row')
