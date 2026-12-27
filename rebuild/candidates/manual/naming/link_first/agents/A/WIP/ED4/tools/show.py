"""show.py ADDR... : a row's source at HEAD without full-line comments (cut)"""
import sys,subprocess,re
F=subprocess.run(['git','ls-tree','-r','--name-only','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'); P={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1]:f for f in F if re.search(r'_([0-9a-f]{8})\.cpp$',f)}
for a in sys.argv[1:]:
    print('=====',P[a]); t=subprocess.run(['git','show','HEAD:'+P[a]],capture_output=True).stdout.decode('utf-8','replace').replace('\r','').split('\n')
    print('\n'.join(l[:190] for l in t if l.strip() and (not l.startswith('//') or l.startswith('// Leaf'))))
