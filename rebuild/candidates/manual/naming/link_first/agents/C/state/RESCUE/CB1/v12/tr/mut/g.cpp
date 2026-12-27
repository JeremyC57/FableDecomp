extern "C" void __cdecl free(void*); void operator delete(void*); struct Node { unsigned long c; Node* parent; Node* left; Node* right; };
struct B { __declspec(noinline) ~B(); }; extern "C" void __fastcall BD(void*);
static void Er(Node* n) { while (n) { Er(n->right); Node* l = n->left; free(n); n = l; } }
extern "C" void* __fastcall FN(char* t, void*, unsigned int f)
{
    Node* h = *(Node**)(t + 0x3c);
#if M == 6
    BD(t);
#endif
#if M != 1
    if (*(unsigned long*)(t + 0x40)) Er(h->parent);
#endif
#if M != 2
    free(h);
#endif
#if M != 3 && M != 6
    BD(t);
#endif
#if M == 7
    BD(t);
#endif
#if M == 4
    operator delete(t);
#elif M == 5
    if (f) operator delete(t);
#elif M == 8
#else
    if (f & 1) operator delete(t);
#endif
    return M == 9 ? 0 : t;
}
