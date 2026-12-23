"""testpatch.py: host tests that define a member whose shared-header declaration goes (blocks/CPixelShader, CVertexShader): the definition line goes. -> patches/tests/*.patch. NOT built."""
import os,re,difflib,sys
W=os.environ['FABLE_ROOT']; T=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.makedirs(T+'/patches/tests',exist_ok=True)
for r,_,fs in os.walk(W+'/rebuild/tests'):
    for f in fs:
        if not f.endswith('.cpp'): continue
        p=os.path.join(r,f); t=open(p,encoding='latin1',newline='').read()
        if 'GetDebugName' not in t or re.search(r'^\s*(class|struct) C(Pixel|Vertex)Shader\b[^;]*\{',t,re.M): continue
        n=re.sub(r'^CCharString C(?:Pixel|Vertex)Shader::GetDebugName\(\) const ?\{[^\n]*\}\r?\n','',t,flags=re.M)
        if n==t: print('no plain line',f); continue
        q=os.path.relpath(p,W); d=[l if l.endswith('\n') else l+'\n\\ No newline at end of file\n' for l in difflib.unified_diff(t.splitlines(True),n.splitlines(True),'a/'+q,'b/'+q)]
        open(T+'/patches/tests/'+re.search(r'_([0-9a-f]{8})_test',f)[1]+'_test.patch','w',encoding='latin1',newline='').write(''.join(d)); print('test',f)
