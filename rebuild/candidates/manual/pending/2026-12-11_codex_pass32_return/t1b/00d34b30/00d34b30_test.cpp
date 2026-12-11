#include <stdio.h>
#include <stdlib.h>
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"

class CScriptThing {
public:
    int id;
    static int alive, copies, assignments;
    explicit CScriptThing(int value = 0) : id(value) { ++alive; }
    CScriptThing(const CScriptThing& v) : id(v.id) { ++alive; ++copies; }
    CScriptThing& operator=(const CScriptThing& v) { id = v.id; ++assignments; return *this; }
    ~CScriptThing() { --alive; }
};
int CScriptThing::alive = 0;
int CScriptThing::copies = 0;
int CScriptThing::assignments = 0;

static void run(int capacity, int offset, int count, int alias) {
    std::vector<CScriptThing> v;
    v.reserve(capacity);
    for (int i = 0; i < 5; ++i) v.push_back(CScriptThing(10 + i));
    const int expected = 10 + alias;
    CScriptThing* before = v.begin();
    CScriptThing::copies = CScriptThing::assignments = 0;
    v._M_fill_insert(v.begin() + offset, count, v[alias]);
    if (!count && (CScriptThing::copies || CScriptThing::assignments)) exit(1);
    if (v.size() != 5u + count || CScriptThing::alive != 5 + count) exit(2);
    if ((v.begin() == before) != (5 + count <= capacity)) exit(3);
    for (int j = 0; j < 5 + count; ++j) {
        int ref = j < offset ? 10 + j : j < offset + count ? expected : 10 + j - count;
        if (v[j].id != ref) exit(4);
    }
}
int main() {
    for (int i = 0; i <= 5; ++i) {
        run(10, i, 0, 2);
        run(10, i, 1, 3);
        run(10, i, 3, 1);
        run(5, i, 4, 4);
    }
    if (CScriptThing::alive) return 5;
    puts("00d34b30_TEST PASS");
    return 0;
}
