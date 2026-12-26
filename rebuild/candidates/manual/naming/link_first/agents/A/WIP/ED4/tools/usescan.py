"""usescan.py ADDR:TARGETBASE ... : the source lines of a row (HEAD) that name the function; base name = old spelling's method name"""
import sys,subprocess,re,csv
F=subprocess.run(['git','ls-tree','-r','--name-only','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'); P={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1]:f for f in F if re.search(r'_([0-9a-f]{8})\.cpp$',f)}
R=[r for r in csv.DictReader(open('rebuild/candidates/manual/naming/link_first/name_risk/research/editors/ED4_ROWS.tsv'),delimiter='\t',quoting=3)]
for a in sys.argv[1:]:
    t=subprocess.run(['git','show','HEAD:'+P[a]],capture_output=True).stdout.decode('utf-8','replace').split('\n')
    for r in R:
        if r['row']!=a: continue
        o=r['spelling_there']; m=re.match(r'\?\?\$?(\w+)@(\w*)',o) or re.match(r'\?(\w+)@(\w*)',o); b=[m[1],m[2]] if m else [o]
        if o.startswith(('??0','??1','??4','??A')): b=[re.match(r'\?\?[014A](?:\?\$)?(\w+)',o)[1]]
        print('=== %s -> %s\n  old %s\n  new %s'%(a,r['target'],o[:230],r['right_spelling'][:300]))
        n=0
        for i,l in enumerate(t):
            c=l.split('//')[0]
            if re.search(r'\b%s\b'%re.escape(b[0]),c) and n<7: print('   %d: %s'%(i+1,l.strip()[:230])); n+=1
        if not n: print('   (gone from the source)')
