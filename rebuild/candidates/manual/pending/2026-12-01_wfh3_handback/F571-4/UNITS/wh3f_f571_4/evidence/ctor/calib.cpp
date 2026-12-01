// Ego_d length calibration (VC7.1 /Od): shapes whose Ego_d lengths are known in main_game_component.obj.
struct V3 { float x,y,z; V3() {} };                                      // Ego_d C3DVector::C3DVector 14
template<class T> struct SP { T* px; explicit SP(T* p = 0) : px(p) {} ~SP() { del(px); } T* get() const { return px; } T& operator*() const { return *px; } static void del(T*); }; // ctor 22, dtor 19, get 14, op* 16 (other obj)
template<class T> struct CP { T* Data; void* Info; CP() : Data(0), Info(0) {} };   // Ego_d CCountedPointer<CFontBank>() 25
struct W5 { void* a; void* b; void* c; void* d; void* e; W5() : a(0), b(0), c(0), d(0), e(0) {} };   // CWorldInit 63?
struct W3 { void* a; void* b; void* c; void* d; void* e; W3() : b(0), d(0), e(0) {} };
struct W4 { void* a; void* b; void* c; void* d; void* e; W4() : b(0), c(0), d(0), e(0) {} };
struct X { int i; };
void use(V3*, SP<X>*, CP<X>*, W5*, W3*, W4*);
void f() { V3 v; SP<X> s; s.get(); *s; CP<X> c; W5 w5; W3 w3; W4 w4; use(&v,&s,&c,&w5,&w3,&w4); }
