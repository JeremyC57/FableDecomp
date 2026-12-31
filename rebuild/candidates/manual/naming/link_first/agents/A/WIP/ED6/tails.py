"""tails.py PART ROW=OTHER,OTHER .. : the row with each end-of-file pragma; the copies it shares with the OTHER rows (their new object in the part, else HEAD's text compiled) equal or not; own function and chk grade."""
import sys,os,glob,shutil,subprocess
exec(open(os.environ['S']+'/keep/ED6/tailsf.py').read())
part=sys.argv[1]; J=dict(x.split('=') for x in sys.argv[2:]); J={a:b.split(',') for a,b in J.items()}; W=os.environ['W'].rstrip('/')
need=sorted({b for L in J.values() for b in L if not os.path.exists('w/%s/on/obj/%s.obj'%(part,b))}); X={}
if need: open('/tmp/tl.rows','w').write('\n'.join(need)+'\n'); subprocess.run(['python3','-B','sample.py','/tmp/tl.rows',W,'w/tlh'],capture_output=True)
ob=lambda b: allf('w/%s/on/obj/%s.obj'%(part,b)) if b not in need else allf('w/tlh/obj/%s.obj'%b)
base={a:allf('w/%s/on/obj/%s.obj'%(part,a)) for a in J}
T={'as is':[],'y':['y'],'s':['s'],'ys':['y','s']}
for t,L in T.items():
    d='w/tl'; shutil.rmtree(d,ignore_errors=True); subprocess.check_call(['cp','-r','w/%s/rebuild'%part,d+'_r']) if 0 else shutil.copytree('w/%s/rebuild'%part,d+'/rebuild')
    for a in J:
        p,=glob.glob(d+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); s=open(p,encoding='latin1').read().rstrip()+'\n'+''.join('#pragma optimize("%s", on)\n'%x for x in L); open(p,'w',encoding='latin1').write(s)
    open(d+'/rows','w').write('\n'.join(J)+'\n'); subprocess.run(['python3','-B','sample.py',d+'/rows',d,d+'/on'],capture_output=True)
    g=dict(l.split()[:2] for l in subprocess.run(['python3','-B','chk.py',d]+list(J),capture_output=True,text=True).stdout.split('\n') if l[:2]=='00')
    for a in J:
        o=allf(d+'/on/obj/%s.obj'%a); own=max(base[a],key=lambda k:base[a][k][0]); bad=[(n[:44],o[n][0],b,ob(b)[n][0]) for b in J[a] for n in o if n in ob(b) and ob(b)[n]!=o[n]]
        print('%-6s'%t,a,'grade',g.get(a),'own',o.get(own)==base[a][own],'differ',len(bad),bad[:3])
