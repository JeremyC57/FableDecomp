"""var.py [NAME..] : wrong variants of the cured rows: one mutation of a header (overlay) or of the row's source, compiled, run by the row's new test; every one has to fail. Result: var/RESULT.tsv"""
import sys,os,re,subprocess,shutil; L=os.environ['L']; KE=os.environ['KEEP']; W=os.environ['W']+'/'; K=L+'/kit_C_USED_2/'
H='stlport/fable_containers.h'; PLAIN='007714b0 0077a350 00f37030 00f372b0 00666b50 008f4990 00947110'.split(); HDR=PLAIN+'0044a3b0 005fdad0 008ed3b0 004cd400 008adf90 008f71a0 00a43ff0 0051d630'.split()
V=[ # name, rows, file (header, or 'src'), [(regex, replacement)]
 ('keep_block',HDR,H,[(r'_M_clear\(\);(\s*)_M_set\((__)?new',r'\1_M_set(\2new')],'the old block is not freed'),
 ('no_double',HDR,H,[(r'(\b_*old_?[sS]ize)\+\(max\)\(\1,(\w+)\)',r'\1+\2')],'the room grows by n only'),
 ('end_turned',HDR,H,[(r'if\(!(atEnd|__atend)\)',r'if(\1)')],'the rest behind the place is copied only at the end'),
 ('fill_short',['0051d630','00a43ff0'],H,[(r'uninitialized_fill_n\(this->_M_finish,n-elems_after,x_copy\)',r'uninitialized_fill_n(this->_M_finish,n,x_copy)')],'n instead of n - elems_after new ones behind the end'),
 ('dispatch_end',['00545b10'],H,[(r'for\(;first!=last;\+\+first\) insert\(position,\*first\);',r'for(;first!=last;++first) push_back(*first);')],'the copied nodes go to the end, not before the place'),
 ('no_delete',['007a4210','00506d40','009e2e30'],'engine/CCountedPointer.h',[(r'new CCPPointerInfo\(1, DeleteData, ',r'new CCPPointerInfo(2, DeleteData, ')],'the count starts at two'),
 ('fillsize',['007b7140'],'src',[(r'__old_size \+ \(max\)\(__old_size, __fill_len\)','__old_size + __fill_len')],'the room grows by n only'),
 ('clear_off',['007b7140'],'src',[(r'    _M_clear\(\);\n','')],'the old pointers are not destroyed, their block not freed'),
 ('list_end',['00a85050'],'src',[(r'insert\(__position, \*__first\);','insert(iterator(this->_M_node._M_data), *__first);')],'the copied nodes go to the end, not before the place'),
 ('range_len',['009b5db0','009b6e00'],H,[(r'len=oldSize\+\(max\)\(oldSize,n\)','len=oldSize+n'),],'the room grows by n only'),
 ('range_after',['009b5db0','009b6e00'],H,[(r'__uninitialized_copy\(position,oldFinish,this->_M_finish,_IsPODType\(\)\);','__uninitialized_copy(position,oldFinish,oldFinish,_IsPODType());')],'the items behind the place are copied to the old end')]
A=sys.argv[1:]; out=open(K+'var/RESULT.tsv','a') if os.path.isdir(K+'var') else (os.makedirs(K+'var'),open(K+'var/RESULT.tsv','w'))[1]
for name,rows,f,subs,say in V:
    if A and name not in A: continue
    if os.environ.get('ONLY'): rows=[a for a in rows if a in os.environ['ONLY'].split()]
    st=K+'var/'+name; shutil.rmtree(st,ignore_errors=True); os.makedirs(st+'/on'); shutil.copytree(K+'st/rebuild/tests',st+'/rebuild/tests'); got=[]
    for a in rows:
        s=subprocess.run(['find',K+'st/rebuild/src','-name','*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]; t=open(s,encoding='utf-8',errors='surrogateescape').read()
        if f=='src':
            for p,q in subs: t,n=re.subn(p,q,t); assert n,(a,p)
        d=s.replace(K+'st/',st+'/'); os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',encoding='utf-8',errors='surrogateescape').write(t)
    if f!='src':
        t=open(W+'rebuild/include/'+f,encoding='utf-8',errors='surrogateescape').read()
        for p,q in subs: t,n=re.subn(p,q,t); print(name,n,'places'); assert n,p
        d=st+'/rebuild/include/'+f; os.makedirs(os.path.dirname(d)); open(d,'w',encoding='utf-8',errors='surrogateescape').write(t)
        
        for q in os.listdir(W+'rebuild/include/stlport'):        # the neighbours include the mutated header by a path of their own
            x=st+'/rebuild/include/stlport/'+q; os.makedirs(os.path.dirname(x),exist_ok=True); os.path.exists(x) or shutil.copy(W+'rebuild/include/stlport/'+q,x)
        for q in os.listdir(W+'rebuild/include'): q.endswith('.h') and shutil.copy(W+'rebuild/include/'+q,st+'/rebuild/include/')
    fl=[a+('+/Gr' if a in('0051d630','00a43ff0','008adf90') else '') for a in rows]; print(subprocess.run([sys.executable,KE+'/used/tc.py',st]+fl,capture_output=True,text=True).stdout[-700:])
    ok=[a for a in rows if os.path.exists(st+'/on/%s.obj'%a)]; same=[a for a in ok if subprocess.run([sys.executable,K+'samecode.py',st+'/on/%s.obj'%a,K+'st/on/%s.obj'%a]).returncode==0]
    r=subprocess.run([sys.executable,KE+'/tt7.py',st]+ok,capture_output=True,text=True).stdout; open(st+'/log','w').write(r); d=dict(x.split('\t') for x in open(st+'/tests.tsv').read().split('\n') if x)
    for a in rows: w=('not compiled' if a not in ok else 'same code as the row' if a in same else d.get(a,'?')); out.write('\t'.join((name,a,w,say))+'\n'); print('  ',name,a,w)
    out.flush()
