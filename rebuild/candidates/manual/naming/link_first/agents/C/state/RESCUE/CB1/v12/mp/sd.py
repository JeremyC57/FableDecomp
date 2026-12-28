import sys,subprocess,os,re,difflib
L=os.environ['L']
o,a,n=sys.argv[1:4]; s=subprocess.run(['python3','names.py',o]+sys.argv[4:],capture_output=True,text=True).stdout.split('\n')[0]
def f(c,k):
    r=[]
    for x in subprocess.run(c,capture_output=True,text=True).stdout.split('\n'):
        if not x.strip(): continue
        x=re.sub(r'^\s*[0-9a-f]+:?\s+','',x).strip(); m=re.match(r'(\S+)\s*(.*)',x); 
        if m[1] in('int3',): continue
        w=m[2] if not (m[1][0]=='j' ) else '@'
        if m[1]=='call': w=w[:60] if k else w
        r.append((m[1]+' '+w.strip())[:90])
    return r
A=f(['python3',L+'/t/xdis.py',a,n],0); B=f(['python3',L+'/t/odis.py',o,s],1)
print('=====',a,s[:90])
c=lambda x:'call' if x.startswith('call') else x
for t,i,j,k,l in difflib.SequenceMatcher(None,[c(x) for x in A],[c(x) for x in B],False).get_opcodes():
    if t=='equal': print('  .. %d same'%(j-i))
    else:
        for x in A[i:j][:30]: print('  R',x)
        for x in B[k:l][:30]: print('  N',x)
