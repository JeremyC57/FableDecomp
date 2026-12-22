#include <cstdio>

extern int __cdecl RegionHelper_4292c0(int a);

class T
{ public:
    int f0;
    T* TreeIteratorIncrement_0059ab5f();
};

T* T::TreeIteratorIncrement_0059ab5f()
{
    this->f0 = RegionHelper_4292c0(this->f0);
    return this;
}

// local stub for the extern helper: doubles the value
int __cdecl RegionHelper_4292c0(int a) { return a * 2 + 1; }

int main()
{
    T r;
    r.f0 = 21;
    T* ret = r.TreeIteratorIncrement_0059ab5f();
    if (ret == &r && r.f0 == 43)
        printf("OFFSETX_OK\n");
    else
        printf("FAIL %d\n", r.f0);
    return (ret == &r && r.f0 == 43) ? 0 : 1;
}