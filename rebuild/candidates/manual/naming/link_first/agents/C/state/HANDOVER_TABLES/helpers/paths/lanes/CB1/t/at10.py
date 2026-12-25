import os,re,subprocess
L=os.environ['L'];H=L+'/headtree';V=L+'/v10/'
fs=subprocess.check_output(['git','-C',H,'ls-files','rebuild/src/compiled'],text=True).split(); F={f[-12:-4]:f for f in fs}
head=lambda f:subprocess.check_output(['git','-C',H,'show','HEAD:'+f],text=True)
T=[('0121a8c1','01228eec','00590f0b',1,2),('0121a9a9','01228f4d','005ac10e',1,2),('0121a9c6','01228f57','005ac10e',4,5),('0121a9e3','01228f61','005ac10e',7,8),('0121ae9c','0122917a','005f59c7',1,2),('0121dfe0','01229250','00682810',1,2),('0121ee30','01229a80','00761c00',1,2),('0121ee50','01229a90','00761c00',4,5),('01221980','0122a2d0','00926060',1,2),('01221b20','0122a3b0','009392a0',2,3)]
idx=dict(os.environ,GIT_INDEX_FILE=L+'/pm/at.idx'); subprocess.check_call(['git','-C',H,'read-tree','HEAD'],env=idx); subprocess.check_call(['git','-C',H,'apply','--cached',L+'/k/C_ATEXIT_1.patch'],env=idx)
st=lambda f:subprocess.check_output(['git','-C',H,'show',':'+f],text=True,env=idx)
args=[]
for i,e,u,a,b in T:
    inc='#include "../'+F[u][len('rebuild/'):]+'"\n'
    t=head(F[i]); c='\n'.join(l for l in t.split('\n') if l.startswith('//')); d=[l for l in t.split('\n') if l and not l.startswith('//') and not l.startswith('#include "fable_string.h"') and l not in('namespace {','}')]
    assert len(d)==1 and re.match(r'CCharString \w+\("[^"]*", -1\);',d[0]),d
    c,n=re.subn(r'^// Leaf:.*$','// Leaf: _$E%d\n// Unit: Option S thin row of 0x%s, whose file defines the variable and holds this function; it has no code of its own.\n//   The definition: %s'%(a,u.upper(),re.sub(r'\s*//.*','',d[0])),c,flags=re.M); assert n==1,(i,n)
    c=c.replace('Reconstructing the global definition below makes VC7.1 emit this','The definition in that file makes VC7.1 emit this')
    open(V+i+'.cpp','w').write(c+'\n'+inc); args.append(F[i]+'='+V+i+'.cpp')
    s=st(F[e]); 
    s,n=re.subn(r'^// Leaf: _\$E2$','// Leaf: _$E%d'%b,s,flags=re.M); assert n==1
    s=s.replace('(the `_$E2` the initializer row 0x%s registers with _atexit)'%i.upper(),'(the function the initializer 0x%s registers with _atexit)'%i.upper())
    s,n=re.subn(r'(defined by )the initializer row\'s TU',r'\g<1>the file of 0x%s, the game function that uses it'%u.upper(),s); assert n==1,(e,s)
    k=s.index('// Initializer / atexit pair unit'); 
    s=s[:k]+'''// Unit (Option S): VC7.1 emits a static's atexit destructor only in the object that defines the static. That is the file of 0x%s,
//   which holds the initializer and this function too. The row includes it and has no code of its own; the initializer row 0x%s does the
//   same (thin row precedent: 0x0121A2DC / 0x01228AF1).
'''%(u.upper(),i.upper())+inc
    open(V+e+'.cpp','w').write(s); args.append(F[e]+'='+V+e+'.cpp')
e='01229ba8'; s=st(F[e]); s,n=re.subn(r'#include "\S+"','#include "../'+F['00788198'][8:]+'"',s); assert n==1; print(s)
open(V+e+'.cpp','w').write(s)
open(L+'/v10/args','w').write(' '.join(args))
