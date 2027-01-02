import os,re,glob,collections
W=os.environ['W']
def stub(t):
    "a main that only prints one text and returns 0 (no call, no condition): checks nothing"
    c=re.sub(r'/\*.*?\*/|//[^\n]*','',t,flags=re.S); c=re.sub(r'(?m)^\s*#[^\n]*','',c)
    return re.fullmatch(r'\s*(using namespace std;\s*)?(extern "C"\s*)?int\s+(__cdecl\s+)?main\s*\([^)]*\)\s*\{\s*(std::)?(printf|puts)\s*\("[^"]*"\)\s*;\s*(return 0;)?\s*\}\s*',c) is not None
T={}
for d,_,fs in os.walk(W+'/rebuild/tests'):
    for f in fs:
        m=re.search(r'_([0-9a-f]{8})_test\.cpp$',f)
        if m: T[m[1]]=os.path.join(d,f)
if __name__=='__main__':
    st={a for a,p in T.items() if stub(open(p,encoding='latin1').read())}
    print('tests with a row address',len(T),'check nothing',len(st))
    L=[l.rstrip('\n').split('\t') for l in open('w/UN/VERDICT.tsv')]; print(L[0]); print(L[1])
    open('w/UN/stubs.txt','w').write('\n'.join(sorted(st))+'\n')
