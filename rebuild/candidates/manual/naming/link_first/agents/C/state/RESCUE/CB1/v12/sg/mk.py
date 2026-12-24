import os,re,subprocess
W=os.environ['W'];L=os.environ['L']; D=L+'/v12/sg/'; sg='CUnprovenPointee_00b97cb0'; N='CEngineSceneGrid'
P=L+'/k/C_FILLN_1.patch'; t=open(P,newline='').read()
t=t.replace("+class CUnprovenPointee_00b97cb0;                     // descriptive: the pointee type is not known","+class CEngineSceneGrid;                               // Ego_r.pdb CEngineSceneMap::GridLevels, the vector of 0x00B982B0").replace(sg,N)
fs=[subprocess.run('git ls-tree -r --name-only HEAD rebuild/%s/compiled/00/b9 rebuild/%s/00/b9 | grep _%s'%(d,d,a),shell=True,capture_output=True,text=True).stdout.strip() for d,a in (('src',r'00b96760\\.cpp'),('src',r'00b97cb0\\.cpp'),('src',r'00b97e90\\.cpp'),('tests',r'00b97cb0_test\\.cpp'))]
EV="the landed resize 0x00B98170 of vector<CCountedPointer<CEngineSceneGrid> > (Ego_r.pdb CEngineSceneMap::GridLevels) calls the fill insert 0x00B97E90"
R={'00b96760':[(re.compile(r"^// Identity \(descriptive\).*$",re.M),"// Identity: called by the fill insert 0x00B97E90 of vector<CCountedPointer<CEngineSceneGrid> > (Ego_r.pdb CEngineSceneMap::GridLevels; the landed resize 0x00B98170 binds it so).")],
'00b97cb0':[(re.compile(r"^// Identity: element `CCountedPointer<CUnprovenPointee_00b97cb0>`.*$",re.M),"// Identity: element `CCountedPointer<CEngineSceneGrid>`: "+EV+", and that calls this body; the destroy helper 0x00B96920 has the same element type."),(re.compile(r"class CUnprovenPointee_00b97cb0;[^\n]*"),"class CEngineSceneGrid;")],
'00b97e90':[(re.compile(r"^// Identity \(descriptive\).*$",re.M),"// Identity: the landed resize 0x00B98170 of vector<CCountedPointer<CEngineSceneGrid> > (Ego_r.pdb CEngineSceneMap::GridLevels) calls it, with a tail jump at 0x00B98090; protected, as that caller's shared vector declares it."),
 ("QAEXPAV?$CCountedPointer","IAEXPAV?$CCountedPointer"),("public:\n    typedef unsigned int size_type;\n    typedef _Tp* pointer;\n    void _M_fill_insert(pointer __position, size_type __n, const _Tp& __x);\nprotected:\n","public:\n    typedef unsigned int size_type;\n    typedef _Tp* pointer;\nprotected:\n    void _M_fill_insert(pointer __position, size_type __n, const _Tp& __x);\n")]}
print(fs)
for f in fs:
    s=subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode(); a=re.search(r'(00b9\w{4})(_test)?\.cpp$',f)
    q=s; crlf='\r\n' in s
    if not a[2]:
        for x,y in R[a[1]]:
            if isinstance(x,str): assert q.count(x)==1,(f,x,q.count(x)); q=q.replace(x,y)
            else: q,n=x.subn(lambda m:y,q); assert n==1,(f,x.pattern,n)
    q=q.replace(sg,N); assert 'nproven' not in q.lower() ,(f,re.findall('.*nproven.*',q))
    for d,c in (('a/',s),('b/',q)): p=D+d+f; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',newline='').write(c)
d=subprocess.run(['git','diff','--no-index','--no-prefix','a','b'],cwd=D,capture_output=True).stdout.decode(); 
open(P,'w',newline='').write(t.rstrip('\n')+'\n'+d)
