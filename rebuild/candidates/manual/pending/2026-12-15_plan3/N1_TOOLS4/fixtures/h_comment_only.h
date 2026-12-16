// A shared header whose only asm mention is prose: retail used no __asm here (the S2_CPL case, reworded there by hand).
#ifndef FIXTURE_H_COMMENT_ONLY
#define FIXTURE_H_COMMENT_ONLY
inline int FixtureAdd(int a, int b) { return a + b; }   /* not naked, no _emit */
#endif
