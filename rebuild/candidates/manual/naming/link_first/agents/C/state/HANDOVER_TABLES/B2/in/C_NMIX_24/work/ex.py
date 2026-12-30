import gens,sys,re
for r in sys.argv[1:]:
    n=gens.und(r); d=gens.undname(n); print('==',r)
    for x in n:
        t=d.get(x,x)
        if 'virtual' in t: continue
        t=re.sub(r'\b(class|struct|enum) |public: |__thiscall |private: |protected: ','',t); t=re.sub(r', std::allocator<[^<>]*(<[^<>]*(<[^<>]*>)?[^<>]*>)?[^<>]*>','',t); print('  ',t[:170])
