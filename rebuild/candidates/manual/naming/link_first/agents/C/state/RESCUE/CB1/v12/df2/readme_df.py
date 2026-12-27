"""readme_df.py: README of C_DISKFILE_2 from readme.tpl; tables from the trial's table report, slot list from C_UITABLES_4's README; other placeholders come after the checks"""
import re,os,collections
L=os.environ['L'];F=L+'/v12/df2/'; d=collections.defaultdict(dict); st=None; X=lambda a:'0x'+a.upper()
for l in open(L+'/v12/kt/C_DISKFILE_2.tabs.txt'):
    m=re.match(r'## (\w{8}) (\S+)',l)
    if m: st=m[2]
    m=re.match(r'(\w{8})\.obj \?\?_7(\S+)@@6B@ retail (\w{8}) slots (\d+) (\w+)',l)
    if m: d[(m[3],m[2])].setdefault(m[1],{})['o' if st=='obj_old' else 'n']=(int(m[4]),m[5])
T=[]
for (t,c),v in sorted(d.items(),key=lambda q:-len(q[1])):
    g=collections.defaultdict(list)
    for r,x in sorted(v.items()): g[(x.get('o',(0,''))[0],x['n'])].append(X(r))
    n={k[1] for k in g}; assert n=={(max(n)[0],'OK')},(t,n)
    T.append('| %s | %s | %d | %d | %s | %d, all right |'%(X(t),c,len(v),max(n)[0],'; '.join('%s: %s'%(k[0] or 'not written',', '.join(r) if len(d[(t,c)])>1 else r[0]) for k,r in sorted(g.items())),max(n)[0]))
u=open(L+'/k/C_UITABLES_4.README.md').read(); s=u.split('CDiskFileWin32, 0x0122D06C:\n\n')[1].split('\n\n')[0]
t=open(F+'readme.tpl').read().replace('\nTABLES\n','\n'+'\n'.join(T)+'\n').replace('\nSLOTS\n','\n'+s+'\n')
open(L+'/k/C_DISKFILE_2.README.md','w').write(t); print(len(t),sorted(set(re.findall(r'\b(?:COPIES|OUTSIDE|SELX|TESTS|INCL|LOCALS|MOVES|NONAMEX|SIGS|LEFTX)\b',t))))
