struct M { virtual void f(); ~M(); int x; };
struct N { virtual void f(); virtual ~N(); int x; };
void kill(M* p) { delete p; }
void kill2(N* p) { delete p; }
struct H { M* m; ~H(); };
H::~H() { if (m) delete m; m = 0; }
