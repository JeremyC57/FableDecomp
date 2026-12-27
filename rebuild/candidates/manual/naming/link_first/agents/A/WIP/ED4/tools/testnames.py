"""testnames.py KEEPFOLDER : rows whose test spells the old name of a callee (HAND.tsv) and not the new one: such a test may not link after the edit"""
import os,re,subprocess,sys
K=os.environ['KEEP']+'/'+sys.argv[1]+'/'; T={re.search(r'_([0-9a-f]{8})_test\.cpp$',f)[1]:f for f in subprocess.run(['git','ls-files','rebuild/tests'],capture_output=True,text=True).stdout.split('\n') if re.search(r'_([0-9a-f]{8})_test\.cpp$',f)}
b=lambda s:(re.match(r'[?@_]+(?:\$)?([A-Za-z]\w*)',s) or [0,s])[1]
for l in open(K+'HAND.tsv').read().splitlines()[1:]:
    r,o,n,t=l.split('\t')[:4]
    if r not in T: continue
    x=open(T[r],errors='replace').read(); ob=re.sub(r'@\d+$','',b(o)); 
    if re.search(r'\b%s\b'%re.escape(ob),re.sub(r'//[^\n]*','',x)) and (b(n)!=ob or '#include "%s' %r in x): print(r,ob,'->',b(n),'| includes the row' if '%s.cpp'%r in x or 'TEST_LINK_SUBJECT' in x else '')
