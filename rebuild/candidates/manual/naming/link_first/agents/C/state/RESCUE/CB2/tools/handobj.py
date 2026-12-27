"""handobj.py KITDIR WORKDIR/KIT : the objects of the rows staged by handown.py (r/KIT/hand/HANDOWN.in), which respell_batch.py does not build: HEAD text and staged text, each compiled at the
row's own path in the build tree (cwd = W, clean) with cc.py and the row's catalog flags, as respell_batch.cc does -> _work/obj/ROW.head.obj, ROW.new.obj. Without them the pre-check steps 3d to 7b
skip the row (C_AISTATE_2 0x0095EDE0, 2026-12-27). The staged headers and sources lie in the tree for the second compile; the tree is clean again afterwards."""
import sys,os,re,shutil,subprocess
KD,WK=sys.argv[1:]; K=os.path.basename(KD); L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2'; LT=os.environ['LT']; O=WK+'/_work/obj'
assert not subprocess.run(['git','status','--porcelain','rebuild'],capture_output=True,text=True).stdout.strip(),'the tree is not clean'
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); bad=0
def cc(src,o,fl):
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py',src,o]+fl,capture_output=True,text=True)
    if os.path.exists(o): return True
    print('HANDOBJ',src,(r.stdout+r.stderr)[-300:]); return False
rows=[l.split('\t')[0] for l in open(f'{L}/r/{K}/hand/HANDOWN.in') if re.match('[0-9a-f]{8}\t',l)]; I=[]
for a in rows:
    b=ps[ps.index("Address = '%s'"%a):]; b=b[:b.index('    }')]; g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]
    assert not g('Compiler'),a; I.append((a,'rebuild/src/compiled/'+g('Source'),[f for f in g('CompilerFlags').split() if f not in ('/O2','/Oy','/W3')]))
try:
    for a,s,f in I: bad+=not cc(s,f'{O}/{a}.head.obj',f)
    shutil.copytree(KD+'/stage/rebuild','rebuild',dirs_exist_ok=True)
    for a,s,f in I: bad+=not cc(s,f'{O}/{a}.new.obj',f)
finally:
    subprocess.run(['git','checkout','-q','--','rebuild']); subprocess.run(['git','clean','-fdq','rebuild'])
print('HANDOBJ',K,len(rows),'rows',bad,'without object'); sys.exit(1 if bad else 0)
