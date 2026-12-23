"""samemodel_thin.py KDIR.. : the test of sr/samemodel.py on KDIR/thin before the build (class bodies in 2+ sources that HEAD's text of the row lacks)"""
import re,sys,glob,collections,subprocess
W='/opt/fable_lane/p9_b6/wt2'
g=lambda t:set(re.findall(r'^\s*(?:template\s*<[^{;]*>\s*)?(?:struct|class)\s+(\w+(?:<[^{;]*?>)?)\s*(?::[^{;]*)?\{',t,re.M))
for k in sys.argv[1:]:
    D=collections.defaultdict(list)
    for f in sorted(glob.glob(k+'/thin/*.cpp')):
        a=f[-12:-4]; p=subprocess.run(['git','-C',W,'ls-files',f'rebuild/src/compiled/*_{a}.cpp'],capture_output=True,text=True).stdout.strip()
        h=subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout.decode('latin-1')
        for c in g(open(f,encoding='latin-1').read())-g(h): D[c].append(a)
    r={c:v for c,v in D.items() if len(v)>1}; print(k,len(r),'single',{c:v for c,v in D.items() if len(v)==1}); [print('  ',c,*v) for c,v in r.items()]
