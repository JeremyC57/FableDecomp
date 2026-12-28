struct P { float X,Y; float Peek(long) const; float fl(long a) const { return X; } };
int a(const P& p, float t) { const float h = p.X * 0.5f; if (p.Peek(1) < t) return 1; return h > 0; }
int b(const P& p, float t) { const float h = p.X * 0.5; if (t > p.Peek(1)) return 1; return h > 0; }
int c(const P& p, float t) { const float h = p.X / 2.0f; if (p.fl(1) < t) return 1; return h > 0; }
int d(const P& p, const float t) { const float h = p.X / 2; const float u=t+h; if (p.Peek(1) < u) return 1; return h > 0; }
