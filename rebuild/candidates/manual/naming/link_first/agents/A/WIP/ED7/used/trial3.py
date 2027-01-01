"""trial3.py OUT SPEC.. ; SPEC = row:+SWITCH,+SWITCH,-SWITCH (FABLE_RETAIL_ left out): switches put in before the first FABLE_RETAIL_CTHINGSEARCHTOOLS define"""
import sys,os,glob,re; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
ST=L7+'w/used/%s/'%A[0]; rows=[]
for s in A[1:]:
    a,z=s.split(':'); p=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(p,newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
    for x in z.split(','):
        if x[0]=='-': t,n=re.subn(r'#define FABLE_RETAIL_%s[^\n]*\n'%x[1:],'',t); assert n==1,x
    add=''.join('#define FABLE_RETAIL_%s%s'%(x[1:],nl) for x in z.split(',') if x[0]=='+'); i=re.search(r'^#define FABLE_RETAIL_CTHINGSEARCHTOOLS\b[^\n]*\n',t,re.M).end(); t=t[:i]+add+t[i:]
    q=ST+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',newline='').write(t); rows.append(a)
for a,m in comp(ST,rows,L7+'w/used/%sobj'%A[0]): print(a,m[:600])
