// wrong objects for the tests of C_TREEBASE_1; FN(self, edx, ...) gets the decorated name of the row afterwards
extern "C" void* __cdecl malloc(unsigned int); extern "C" void __cdecl free(void*);
void operator delete(void*); struct Node { unsigned char color; Node* parent; Node* left; Node* right; }; struct Tree { Node* header; unsigned long count; unsigned long compare; };
#if K == 0
#define ARGS Tree* t, void*, const void*
#elif K == 1
#define ARGS Tree* t, void*, const void*, const void*
#else
#define ARGS Tree* t, void*
#endif
extern "C" Tree* __fastcall FN(ARGS)
{
    t->header = 0;
#if M == 1
    t->header = (Node*)malloc(N + 4);
#elif M == 2
    malloc(N); t->header = (Node*)malloc(N);
#elif M == 3
    malloc(N);
#else
    t->header = (Node*)malloc(N);
#endif
#if K == 0
#if M == 4
    t->count = 0;
#elif M == 5
    t->header->color = 0;
#elif M == 6
    t->compare = 0;
#endif
#else
#if M != 4
    t->count = 0;
#endif
    if (!t->header) return t;
    t->header->color = M == 5; t->header->parent = M == 6 ? t->header : 0; t->header->left = M == 7 ? 0 : t->header; t->header->right = M == 8 ? 0 : t->header;
#if M == 9
    t->compare = 0;
#elif M == 10
    ((unsigned long*)t->header)[4] = 0;
#endif
#endif
#if M == 12
    ::operator delete(t);
#endif
    return M == 11 ? 0 : t;
}
