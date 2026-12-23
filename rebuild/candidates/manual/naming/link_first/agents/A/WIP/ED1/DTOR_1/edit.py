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
        s=sub(s,'''struct CByteArray {                             // retail CArray<unsigned char>: {first, last} + capacity
    unsigned char* m_pFirst;
    unsigned char* m_pLast;
    CByteArray() : m_pFirst(0), m_pLast(0) { }
};
'''.replace('\n',nl),'''struct CByteArrayRange {                        // retail CArray<unsigned char>: {first, last} ...
    unsigned char* m_pFirst;
    unsigned char* m_pLast;
    CByteArrayRange() : m_pFirst(0), m_pLast(0) { }
};

struct CByteArrayEnd {                          // ... + the end-of-storage word, its own inline-constructed part
    unsigned char* m_pEnd;
    CByteArrayEnd() : m_pEnd(0) { }
};

struct CByteArray : CByteArrayRange {           // as in the landed copy constructor 0x00A5B760
    CByteArrayEnd m_end;
};
'''.replace('\n',nl))
        s=sub(s,'    long            DataBufferCapacity;         // +0x14'+nl,''); s=sub(s,'DataBuffer(), DataBufferCapacity(0), Pathname()','DataBuffer(), Pathname()')
    wr(f,s)
