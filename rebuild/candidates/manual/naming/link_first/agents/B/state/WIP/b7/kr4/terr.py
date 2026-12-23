import sys,os
H='/opt/fable_lane/p9_b7/hw'; os.chdir(H); sys.path[:0]=[H+'/tools/decomp_pipeline']; a=sys.argv; sys.argv=['x']; import verify_and_land as V
r=V.cl(['/nologo','/c','/Od','/W3','/Fo/tmp/claude-0/s/122511132393/scratchpad/te.obj',a[1]],V.env()); print((r.stdout or '')[-3000:],(r.stderr or '')[-1500:])
