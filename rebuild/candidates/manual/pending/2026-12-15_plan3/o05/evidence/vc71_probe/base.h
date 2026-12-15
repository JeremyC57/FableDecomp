struct M { M(const M&); ~M(); int x; };
struct B { virtual ~B() {} virtual int f() const = 0; };
struct D : B { D(const M& m) : m_(m) {} virtual int f() const; virtual ~D() {} M m_; };
void Use(const B&);
M& Get();
