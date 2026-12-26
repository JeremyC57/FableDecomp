# rows whose own text, included row files or preprocessed headers differ between base and new
import os,re,sys,glob,subprocess
S=os.environ['S'];L=os.environ['L'];X=L+'/v12/kb2'
chg={}
for r,_,fs in os.walk(X+'/new/rebuild'):
    for f in fs:
        p=os.path.join(r,f); q=p.replace('/new/','/base/',1)
        if not os.path.exists(q) or (os.stat(p).st_ino!=os.stat(q).st_ino and open(p,'rb').read()!=open(q,'rb').read()): chg[p[len(X+'/new/'):]]=1
print('changed files',len(chg),[c for c in chg if 'include' in c],file=sys.stderr)
rows=set(open(X+'/reach.rows').read().split())|{x[-17:-9] for x in open(X+'/tests.lst').read().split()}; srcs={c for c in chg if '/src/' in c}; D={re.search(r'_([0-9a-f]{8})\.cpp$',c)[1] for c in srcs}
# includers of changed row files
inc=subprocess.run(['grep','-rhoHE',r'#\s*include "[^"]*compiled/[^"]+"','rebuild/src'],cwd=X+'/base',capture_output=True,text=True).stdout; G={}
for l in inc.splitlines():
    p,x=l.split(':',1); G.setdefault('rebuild/src/compiled/'+x.split('"')[1].split('compiled/')[1],set()).add(p)
st=list(srcs)
while st:
    for p in G.get(st.pop(),()):
        a=re.search(r'_([0-9a-f]{8})\.cpp$',p)[1]
        if a not in D: D.add(a); st.append(p)
D|={c[-17:-9] for c in chg if '/tests/' in c}
print('by file',len(D),file=sys.stderr)
rest=sorted(rows-D); open(X+'/rest.rows','w').write('\n'.join(rest)+'\n')
subprocess.run(['nice','-n','19','python3','-I',S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py',X+'/base/rebuild/include',X+'/new/rebuild/include',X+'/hdr.tsv',X+'/rest.rows'],cwd=X+'/base',stdout=sys.stderr)
for l in open(X+'/hdr.tsv'):
    q=l.split('\t')
    if len(q)>2 and re.match(r'[0-9a-f]{8}$',q[0]) and q[1] in('src','test'): D.add(q[0])
print('\n'.join(sorted(D)))
