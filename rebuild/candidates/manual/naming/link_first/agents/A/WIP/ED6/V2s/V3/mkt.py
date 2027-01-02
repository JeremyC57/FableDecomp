import os,re,glob
W=os.environ['W']+'/'; und=open('w/V3/uses.txt').read().split()
play=open('w/V3/play.h').read(); defd=set(re.findall(r'(\w+)\([^;{]*\)\s*\{',play))
def size(n): return int(n.rsplit('@',1)[1])
for a,h in (('00c8c3e0','c3e0'),('00c8c580','c580'),('00c8c730','c730')):
    p=glob.glob(W+'rebuild/tests/00/c8/*_%s_test.cpp'%a)[0]; q='w/V3/'+p[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); b=open(p,encoding='latin1',newline='').read(); crlf='\r\n' in b; b=b.replace('\r\n','\n')
    alt=''.join('#pragma comment(linker,"/alternatename:%s=_not_called")\n'%n for n in und if re.sub(r'^[@_?]','',n).split('@')[0] not in defd)
    inc=''.join('#include <%s>\n'%x for x in ('cstdio','cstdlib','cstring') if '#include <%s>'%x not in b); D=''.join('#define %s %s\n'%(k,v) for k,v in (('OV_EOF','-2'),('OV_EINVAL','-131'),('OV_EBADLINK','-137')) if not re.search(r'#define\s+%s\b'%k,b))
    # the model of the test stands in a namespace of its own: the object has the real names
    k=max(b.rindex(x)+len(x) for x in re.findall(r'#include <\w+(?:\.h)?>\n',b)) ; assert b.count('int main()')==1
    new=b[:k]+inc+alt+play+open('w/V3/%s.h'%h).read()+'}   // namespace row\n\n// ---- the model\nnamespace model {\n'+b[k:].replace('int main()','static int Model()').strip()+'\n}   // namespace model\nint main()\n{\n    if (!row::RowObject()) { std::printf("%s_TEST FAIL (object)\\n"); return 1; }\n    return model::Model();\n}\n'%a
    open(q,'w',encoding='latin1',newline='').write(new.replace('\n','\r\n') if crlf else new)
