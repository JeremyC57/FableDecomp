import re,sys,glob,collections
# class/struct bodies defined in 2+ staged sources of a kit and absent from the HEAD version of that source
S='/opt/fable_lane'; W=S+'/wt_coord/'
for k in sys.argv[1:]:
    D=collections.defaultdict(list); b=S+'/codex_review/kits/'+k+'/stage/'; assert __import__('os').path.isdir(b),b
    for f in glob.glob(b+'rebuild/src/**/*.cpp',recursive=True):
        g=lambda p:set(re.findall(r'^\s*(?:template\s*<[^{;]*>\s*)?(?:struct|class)\s+(\w+(?:<[^{;]*?>)?)\s*(?::[^{;]*)?\{',open(p,encoding='latin-1').read(),re.M))
        try: old=g(W+f[len(b):])
        except OSError: old=set()
        for c in g(f)-old: D[c].append(f[-12:-4])
    r={c:v for c,v in D.items() if len(v)>1}; print(k,len(r)); [print('  ',c,len(v),*v[:8]) for c,v in sorted(r.items(),key=lambda x:-len(x[1]))[:15]]
