import itertools
def src(ctor,dtor,small,lhd):
    c={'implicit':'','inbody':' CAEmit() {}','strong':' CAEmit();'}[ctor]
    d={'implicit':'','inbody':' virtual ~CAEmit() {}','strong':' virtual ~CAEmit();'}[dtor]
    s='''class CBaseClass { public: CBaseClass(); virtual ~CBaseClass(); };
extern void* get(int); extern void put(void*);
class CActive { int x; public: CActive(int); virtual ~CActive(); };
class CAEmit : public CBaseClass { public:
%s
%s
 virtual void Activate()=0; virtual void Move(int)=0; virtual bool Is3D() const=0; virtual void Stop()=0; virtual void Update()=0; };
'''%(c,d)
    m=[('void','Activate()','{ b=true; }'),('void','Move(int q)','{ a=q; }'),('bool','Is3D() const','{ return b; }'),('void','Stop()','{ put(p); }'),('void','Update()','{ put(p); a++; }')]
    s+='class CEmitLH : public CAEmit { int a; void* p; bool b;\npublic: CEmitLH(int); CEmitLH(int,int); virtual ~CEmitLH();\n'
    for r,n,b in m: s+=' virtual %s %s%s\n'%(r,n,b if small=='inbody' else ';')
    s+='};\nCActive::CActive(int q):x(q){ put(this); }\n'
    if ctor=='strong': s+='CAEmit::CAEmit(){}\n'
    if dtor=='strong': s+='CAEmit::~CAEmit(){}\n'
    if small!='inbody':
        for r,n,b in m: s+='%s CEmitLH::%s%s\n'%(r,n,b)
    s+='void Other(int q){ put(get(q)); }\nCEmitLH::~CEmitLH(){ put(p); }\nCEmitLH::CEmitLH(int q):a(q),p(get(q)),b(false){}\nCEmitLH::CEmitLH(int q,int r):a(q),p(get(r)),b(true){}\n'
    return s
for v in itertools.product(('implicit','inbody','strong'),('implicit','inbody'),('inbody','cpp')): open('v_%s_%s_%s.cpp'%v,'w').write(src(*v,0))
