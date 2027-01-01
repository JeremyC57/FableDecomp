"""ablate.py : each new or moved inline control left out: what the functions become (ablation.txt). Edits: (name, file row, [(old,new)], rows to compile, [(row, address)] to show)"""
import os,sys,glob,re,subprocess,shutil
S=os.environ['S']; K=S+'/keep/ED6/'; D='w/USED3A/'; F=lambda a,d=D: glob.glob(d+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
P=lambda x:'#ifdef _MSC_VER\n%s\n#endif\n'%x
U='005c3e91'; WR='005c3e91 005c47d5 005c4f42 005c574e 005c5f11 005c66b2 005c8176 005c8459 005c9a95'.split()
ut=open(F(U),encoding='latin1').read(); i1=i2=0
def cut(t,which):
    for s in (P('#pragma auto_inline(off)'),P('#pragma auto_inline(on)')):
        p=[m.start() for m in re.finditer(re.escape(s),t)]; t=t[:p[which]]+t[p[which]+len(s):]
    return t
g=P('#pragma optimize("s", on)'); assert ut.count(g)==2; j=ut.rindex(g); V=[('unit without the first optimize("s", on)',U,ut.replace(g,'',1),WR),('unit without the second optimize("s", on)',U,ut[:j]+ut[j+len(g):],WR)]
def sub(a,*r):
    t=open(F(a),encoding='latin1').read()
    for o,n in r: assert o in t,(a,o); t=t.replace(o,n)
    return t
s7=open(F('00701750'),encoding='latin1').read()
V+=[('00701750 without the two inline_depth(0) pairs','00701750',s7.replace(P('#pragma inline_depth(0)'),'').replace(P('#pragma inline_depth()'),''),['00701750'])]
for a in ('00752e00','00a91640'): V.append((a+' without its noinline',a,sub(a,(P('__declspec(noinline)'),'')),[a]))
for a in ('00537776','005379f5','00701750'):
    t=open(F(a),encoding='latin1').read(); u=re.sub(r'#ifdef _MSC_VER\n#pragma optimize\("s", on\)[^\n]*\n#endif\n','',t); assert u!=t,a; V.append((a+' without optimize("s", on)',a,u,[a]))
out=[]; base=None
def run(d,rows):
    open(d+'rows','w').write('\n'.join(rows)+'\n'); subprocess.run(['bash',K+'L1/tc.sh',d[:-1]],capture_output=True,env=dict(os.environ,NAMES1_FLAGS=os.getcwd()+'/w/U3A/flags.tsv'))
    o=subprocess.run(['python3',K+'UI/ownfull.py',d[:-1],'-v'],capture_output=True,text=True).stdout; t=subprocess.run(['python3',K+'UI/tab.py',d[:-1]],capture_output=True,text=True).stdout
    return {l for l in (o+t).split('\n') if l.strip()}
V=[v for v in V if len(sys.argv)<2 or any(x in v[0] for x in sys.argv[1:])]
for n,a,t,rows in V:
    d='w/U3abl/'; shutil.rmtree(d,ignore_errors=True); os.makedirs(d); shutil.copytree(D+'rebuild/src',d+'rebuild/src'); A=run(d,rows); open(F(a,d),'w',encoding='latin1',newline='').write(t); B=run(d,rows)
    out.append('== %s (%d lines)\n'%(n,len(A))+''.join('  now     %s\n'%l[:210] for l in sorted(A-B))+''.join('  without %s\n'%l[:210] for l in sorted(B-A))); print(out[-1]); sys.stdout.flush()
open(K+'U3/ablation%s.txt'%('2' if len(sys.argv)>1 else ''),'w').write('\n'.join(out))
