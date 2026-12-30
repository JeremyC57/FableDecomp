I='SCRATCH/lanes/CB3/in/C_NCURE_6/src/'
t=open(I+'005f64dd.cpp').read();a='#define FABLE_STLP_OUTOFLINE_UNINIT_COPY   // operator= 0x005F9F5A calls __uninitialized_copy 0x005F7B30\n';assert a in t
t=t.replace(a,a+'#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N   // _M_insert_overflow 0x005FA10A calls __uninitialized_copy 0x005F79F7 and __uninitialized_fill_n 0x005F7A1D\n')
open(I+'005f64dd.cpp','w').write(t)
t=open(I+'005f4b30.cpp').read();a='#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL   // __destroy_aux 0x005F939F\n';assert a in t
t=t.replace(a,a+'// Inline-budget: noinline by the next two switches -- _M_insert_overflow 0x005FA10A calls __uninitialized_copy 0x005F79F7 and __uninitialized_fill_n 0x005F7A1D;\n// without them this object\'s copy has 235 bytes, Fable.exe 176. The leaf is unchanged.\n#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N\n')
open(I+'005f4b30.cpp','w').write(t)
