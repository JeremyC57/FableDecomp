# hdrpre.py K.. : header warnings of each prepared source under the manifest's module and the kit's new module; a row that warns now but not at HEAD (catalog module) fails the strict regrade
import os,sys,re,glob,json,subprocess
W=os.environ['W']; B='LANEROOT/p9_b7/'; sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',W+'/tools/decomp_pipeline']; os.chdir(B+'hw'); import hdr_gate as HG
show=lambda p: subprocess.run(['git','-C',W,'show','origin/FullDecomp:'+p],capture_output=True).stdout.decode('utf-8','replace')
CAT=dict(re.findall(r"Address = '(\w{8})'\s+Module = '([^']*)'",show('rebuild/build_candidates.ps1'))); MAN={l.split('\t')[0]:l.split('\t')[2] for l in show('rebuild/manifest/functions.tsv').split('\n') if l.count('\t')>2}
for k in sys.argv[1:]:
    T={}
    if os.path.exists(B+k+'/rows.json'): T={r[0]:r[2] for r in json.load(open(B+k+'/rows.json'))}
    elif os.path.exists(B+k+'/table.py'): g={}; exec(open(B+k+'/table.py').read(),g); T={t[0]:t[1] for t in g['T']}
    for a in open(B+k+'/A.txt').read().split():
        f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(B+k+'/p/%s.cpp'%a).read(); h=show(f)
        m=T.get(a,MAN.get(a,'')); w=HG.warnings(t,f,m); c=HG.warnings(h,f,CAT.get(a,''))
        if w and not c: print(k,a,'module',m[:60],'HEAD catalog',CAT.get(a),str(w)[:200])
    print(k,'done')
