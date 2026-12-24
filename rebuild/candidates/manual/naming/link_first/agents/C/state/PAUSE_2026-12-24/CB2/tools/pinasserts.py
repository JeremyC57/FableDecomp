"""pinasserts.py HEADER.. (engine/X.h) : FABLE_STATIC_ASSERT lines that moved against HEAD get FABLE_STATIC_ASSERT_AT(old line, ...) (cwd = trial tree)"""
import subprocess,re,sys
for h in sys.argv[1:]:
    p='rebuild/include/'+h; o=subprocess.run(['git','show','HEAD:'+p],capture_output=True,text=True)
    if o.returncode: print(h,'new header'); continue
    old=o.stdout.split('\n'); L=open(p,newline='').read().split('\n'); n=0
    for i,l in enumerate(old,1):
        m=re.match(r'(\s*)FABLE_STATIC_ASSERT\((.*)$',l)
        if not m: continue
        k=[j for j,x in enumerate(L) if x.rstrip('\r')==l.rstrip('\r')]
        if len(k)!=1: print('AMBIG',h,i,len(k)); continue
        if k[0]+1!=i: L[k[0]]='%sFABLE_STATIC_ASSERT_AT(%d, %s'%(m[1],i,m[2]); n+=1
    open(p,'w',newline='').write('\n'.join(L)); print(h,n)
