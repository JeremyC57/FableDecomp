"""edit.py [ROOT] : the source edits of kit E1_OWNDTOR_1 on a clean tree. 34 constructor rows get the declaration of the destructor that slot 0 of their table calls in retail (dtors.tsv: row, destructor, its address, deleting destructor)."""
import glob,re,sys,os
if len(sys.argv)>1: os.chdir(sys.argv[1])
K=os.path.dirname(os.path.abspath(__file__)) if '__file__' in globals() else '.'
K=os.environ['KEEP']+'/DTOR_1'
def p(a,t=False): return glob.glob('rebuild/%s/*/*/*_%s%s.cpp'%('tests' if t else 'src/compiled',a,'_test' if t else ''))[0]
rd=lambda f:open(f,encoding='utf-8',errors='surrogateescape',newline='').read()
def wr(f,s): open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(s)
def sub(s,o,n,k=1):
    assert s.count(o)==k,(o,s.count(o)); return s.replace(o,n)
for l in open(K+'/dtors.tsv'):
    a,d,h,g=l.rstrip('\n').split('\t')
    if a not in open(K+'/rows34.txt').read().split(): continue
    c=re.match(r'\?\?1(\w+)@',d)[1]; f=p(a); s=rd(f); nl='\r\n' if '\r\n' in s else '\n'
    m=[x for x in re.finditer(r'(?m)^[ \t]*(?:class|struct)[ \t]+%s\b[^;{]*\{|;[ \t]*(?:class|struct)[ \t]+%s\b[^;{]*\{'%(c,c),s)]; assert len(m)==1,(a,c,len(m))
    i=m[0].end(); n=1; j=i
    while n: n+={'{':1,'}':-1}.get(s[j],0); j+=1
    j-=1; body=s[i:j]; assert '~%s('%c not in body,(a,c)
    if '\n' in body: s=s[:j]+'public:'+nl+'    virtual ~%s();   // 0x%s, called by the deleting destructor 0x%s in slot 0'%(c,h.upper(),g.upper())+nl+s[j:]
    else: s=s[:j].rstrip()+' public: virtual ~%s(); '%c+s[j:]
    if a=='00778ae0': s=sub(s,'CTCBase(CThing&); CThing* ParentThing;','CTCBase(CThing&); virtual ~CTCBase(); CThing* ParentThing;')
    if a=='00a5b710':
        i_=s.index('#include <stddef.h>'); s=s[:i_]+open(os.environ['KEEP']+'/DTOR_1/a5b710_tail.txt').read().replace('\n',nl)
        s=sub(s,'+0xC DataBuffer ({first,last} zeroed by its inline constructor) and +0x14 its','+0xC DataBuffer (CArray<unsigned char>, its three words'); s=sub(s,'// capacity word (initialised separately -- see the note on the include line), +0x18 Pathname','// zeroed by the inline vector constructor), +0x18 Pathname')
        s=sub(s,'// CCachedFile::Copy @ 0x00A5B650. Vtable','// CCachedFile::Copy @ 0x00A5B650, all from engine/CCachedFile.h. Vtable')
        h='rebuild/include/engine/CCachedFile.h'; t=rd(h); o='    CCachedFile(long bufferSize);  '; hn='\r\n' if '\r\n' in t else '\n'
        t=sub(t,o,open(os.environ['KEEP']+'/DTOR_1/a5b710_header.txt').read().replace('\n',hn)+o); d='    virtual ~CCachedFile() { Close(); }'; k=t.index(d); e_=t.index('\n',k)+1; assert t.count(d)==1
        wr(h,t[:k]+hn.join(('#ifdef FABLE_RETAIL_CCACHEDFILE_DTOR_DECL_ONLY','    // Opt-in (E1_OWNDTOR_1, row 0x00A5B710): declaration only, the deleting destructor in slot 0 calls the landed 0x00826380.','    virtual ~CCachedFile();','#else',''))+t[k:e_]+'#endif'+hn+t[e_:])
    wr(f,s)
