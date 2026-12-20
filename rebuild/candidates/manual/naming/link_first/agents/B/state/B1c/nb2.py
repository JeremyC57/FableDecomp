import sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import starts as S
names={}
for l in open(os.environ['S']+'/p9_b1c/ns/NAMES.tsv'):
    p=l.rstrip('\n').split('\t')
    try: names[int(p[0],16)]=(p[3],p[1])
    except: pass
n=int(sys.argv[1])
for x in sys.argv[2:]:
    a=int(x,16)
    st=sorted(set(S.starts(a-0x400,a+0x400))|{k for k in names if a-0x400<=k<a+0x400})
    if a not in st: st.append(a); st.sort()
    i=st.index(a)
    print('==',x)
    for v in st[max(0,i-n):i+n+1]:
        s,sym=names.get(v,('(no row)',''))
        print(('>> ' if v==a else '   ')+'%08x %-17s %s'%(v,s,sym[:200]))
