import os
V=os.environ['L']+'/v12/mv/x/'
t=open(V+'00e96660.cpp').read(); R='if (IsActiveThreadTerminating()) return _Fail_Val.Return();'; D0='#pragma inline_depth(0)\n'; D1='\n#pragma inline_depth()'
def dep(l): return D0+l+D1
L=t.split('\n'); n=0; o=[]; body=False
for i,l in enumerate(L):
    if R in l:
        n+=1; l2=l.replace(R,'if (IsActiveThreadTerminating()) return;'); o.append(dep(l2) if n>1 else l2)
    elif 'CreatePhysicalBarrier' in l: o.append(dep(l))
    elif 'TRetVoid _Fail_Val' in l: o.append('    {')
    elif l=='}': o+=[dep('    }'),l]
    else: o.append(l)
a='\n'.join(o); open(V+'00e96660_t1.cpp','w').write(a)
b='\n'.join(dep(l) if '_OFF"' in l else l for l in a.split('\n')); open(V+'00e96660_t2.cpp','w').write(b)
