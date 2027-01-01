struct Vec; extern "C" void* __fastcall OwnerSet(Vec* v, void*, const Vec* x);
extern "C" void* __fastcall PlainSet(int* s, void*, const int* x) { *s = *x; return s; }
extern "C" void __fastcall PlainEnd(int*) { }
//A 0099efb0 PlainSet 12
//A 0099ec30 PlainSet 12
//A 0099eae0 PlainEnd 4
//A 00517370 OwnerSet 12
