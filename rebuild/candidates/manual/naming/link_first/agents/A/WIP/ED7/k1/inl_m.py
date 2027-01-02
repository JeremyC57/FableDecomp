import os,sys,subprocess; sys.argv=['x']*3; sys.path[:0]=[os.environ['KEEP'],os.environ['S']+'/oc/pyemu']; from lib7 import funcs
K=os.environ['L']+'/kit_C_NAMES2_1/inl/'; W=os.environ['W'].rstrip('/')+'/'
M='''#include <string.h>
template <class T> class B { public: B(const T* s) : P(0), N(0) { SetB(s, (unsigned long)strlen(s)); } B(const T* s, unsigned long n) : P(0), N(0) { SetB(s, n); } ~B() { delete[] P; }
 void Append(const T* s) { unsigned long n = (unsigned long)strlen(s); T* q = new T[N + n + 1]; memcpy(q, P, N); memcpy(q + N, s, n + 1); delete[] P; P = q; N += n; }
 protected: void SetB(const T* s, unsigned long n) { delete[] P; P = new T[n + 1]; memcpy(P, s, n); P[n] = 0; N = n; } public: T* P; unsigned long N; };
class D { public: D(const char* s) : Data(s), Refs(1) {} D(const char* s, long n) : Data(s, n), Refs(1) {} ~D() {} B<char> Data; long Refs; };
double Parse(const char*); void Print(char*, double, int);
class C { public: C(); ~C(); C(const char*, long); C(const C&); C Sub(unsigned long, unsigned long) const; void SetAs(const char*, long); const C& operator=(const char*); const C& operator=(const C&); const C& operator+=(const char*);
 protected: void SetString(const C&); void SetString(const char*, long); void MakeOwn(); void Unassign(); D* Alloc(const char*, long); D* P; };
C::C() : P(0) { }
C::~C() { Unassign(); }
C::C(const char* s, long n) : P(0) { SetString(s, n); }
C::C(const C& o) : P(0) { SetString(o); }
C C::Sub(unsigned long a, unsigned long b) const { C r; r.SetString((P ? P->Data.P : "") + a, b - a); return r; }
void C::SetAs(const char* s, long n) { SetString(s, n); }
const C& C::operator=(const char* s) { SetString(s, -1); return *this; }
const C& C::operator=(const C& o) { SetString(o); return *this; }
const C& C::operator+=(const char* s) { if (!P) SetString(s, -1); else { MakeOwn(); P->Data.Append(s); } return *this; }
%s void C::SetString(const C& o) { if (this != &o && o.P != P) { if (P) Unassign(); P = o.P; if (P) ++P->Refs; } }
%s void C::SetString(const char* s, long n) { if (P) Unassign(); if (s && *s) P = Alloc(s, n); }
void C::MakeOwn() { if (P && P->Refs > 1) { D* d = Alloc(P->Data.P, -1); Unassign(); P = d; } }
void C::Unassign() { D* d = P; if (d) { --d->Refs; if (d->Refs <= 0) delete P; P = 0; } }
D* C::Alloc(const char* s, long n) { if (n == -1) return new D(s); return new D(s, n); }
%s C Float(double f, int n) { char b[64]; Print(b, f, n); return C(b, -1); }
C Bytes(unsigned long n) { return Float(n / 1024.0, 2); }
'''
for name,(a,b,c) in {'all ordinary':('','',''),'SetString(text) inline':('','inline',''),'both SetString inline':('inline','inline',''),'both SetString and Float inline':('inline','inline','inline')}.items():
    f=K+'m.cpp'; o=K+'m.obj'; open(f,'w').write(M%(a,b,c)); os.path.exists(o) and os.remove(o)
    r=subprocess.run(['python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True,text=True)
    if not os.path.exists(o): print(name,(r.stdout+r.stderr)[-400:]); continue
    F=funcs(o); print('==',name); print('  '+'  '.join(n[:34]+('' if F[n][0]==2 else ' [strong]') for n in F))
