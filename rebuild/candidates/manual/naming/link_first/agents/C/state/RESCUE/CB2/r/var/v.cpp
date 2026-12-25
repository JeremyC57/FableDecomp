struct B { char p[0x10]; long T; long a,b; long F;
 bool v1() const; bool v2() const; bool v3() const; bool v4() const; bool v5() const; bool v6() const; bool v7() const; bool v8() const; 
 long gF() const { return F; } long gT() const { return T; } bool fin() const { return F+1 >= T; } bool lt() const { return F+1<T; } };
bool B::v1() const { return F+1 < T; }
bool B::v2() const { return T > F+1; }
bool B::v3() const { return !(F+1 >= T); }
bool B::v4() const { bool r = F+1 < T; return r; }
bool B::v5() const { return !fin(); }
bool B::v6() const { return lt(); }
bool B::v7() const { if (F+1 < T) return true; return false; }
bool B::v8() const { long n = F+1; return n < T; }
