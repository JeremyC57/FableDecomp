import sys,re,glob,os
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')}
import subprocess
for a in sys.argv[1:]:
    f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); D=subprocess.run(['grep','^add.*'+a+'\\|^'+a,'rebuild/oracles/descriptive_names.tsv'],capture_output=True,text=True).stdout.strip()
    print(a,SS.get(a,'')[:200] or (re.search(r'// Leaf: (.*)',open(f[0]).read()) or [0,'?'])[1][:200] if f else 'no row','\n      ',D[-330:])
