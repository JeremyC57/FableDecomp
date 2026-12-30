"""testhash.py DIR... : tests (all .cpp under a folder named test/tests/et, or given) that hold the number of an unnamed namespace (?A0x + 8 digits) outside a comment.
That number comes from the path of the compiled file: right in one build folder, LINK_FAIL in the next (C_NIPT2_2 00961e80, 30 Dec). Cure: the test takes in the row's source and defines the function itself."""
import sys,re,os
n=0
for d in sys.argv[1:]:
    for r,_,fs in os.walk(d):
        for f in fs:
            if not f.endswith('.cpp') or not re.search(r'/(tests?|et)(/|$)',r): continue
            for i,l in enumerate(open(r+'/'+f,errors='replace'),1):
                if re.search(r'\?A0x[0-9a-f]{8}',l.split('//')[0] if '#pragma' not in l else l): n+=1; print(r+'/'+f+':'+str(i),l.strip()[:170])
print('TESTHASH lines',n); sys.exit(n>0)
