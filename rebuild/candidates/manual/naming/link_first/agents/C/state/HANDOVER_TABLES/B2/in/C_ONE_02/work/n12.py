"""n12.py : 007ea580 joins: one landed switch, so that its copy of _M_insert_overflow calls the __fastcall __uninitialized_fill_n 0x007EA8C0 as Fable.exe does"""
from n10h import *
t=rd(W+'rebuild/src/compiled/'+ent['007ea580']['Source']); o='#define FABLE_RETAIL_BASE_OBJECT\n'; assert t.count(o)==1
wr(p('007ea580'),t.replace(o,'#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N       // __uninitialized_fill_n 0x007EA8C0 is __fastcall, called by the copy of _M_insert_overflow (0x007EAA40)\n'+o))
