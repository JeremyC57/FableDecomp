# mapctor2.py: C_SCRIPTTAB_06, 00d83350: the map's constructor as retail has it (expanded at 0x00D80C30), in place of a declared one; compiles and compares both functions with Fable.exe
import os,sys,re,subprocess,glob
L=os.environ['L']; f=glob.glob(os.environ['KITS']+'/C_SCRIPTTAB_06/stage/rebuild/src/compiled/00/d8/*00d83350.cpp')[0]; t=open(f).read()
def r(a,b):
    global t; assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
r('extern "C" void __cdecl free(void* __p);                 // 0x00BFEA14\n','extern "C" void __cdecl free(void* __p);                 // 0x00BFEA14\nextern "C" void* __cdecl malloc(unsigned int __n);       // 0x00BFEA0E\n')
r('    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }\n','    _Tp* allocate(unsigned int __n) { return (_Tp*)malloc(__n * sizeof(_Tp)); }\n    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }\n')
r('    _Value _M_data;\n','    _Value _M_data;\n    _STLP_alloc_proxy(_Value __p) : _M_data(__p) { }\n')
r('    ~_Rb_tree_base() {','    _Rb_tree_base() : _M_header((_Node*)0) { _M_header._M_data = _M_header.allocate(1); }\n    ~_Rb_tree_base() {')
r('    void _M_erase(_Link_type __x);\npublic:\n','''    void _M_erase(_Link_type __x);
    void _M_empty_initialize()
    {
        this->_M_header._M_data->_M_color = 0;
        _M_root() = 0;
        _M_leftmost() = this->_M_header._M_data;
        _M_rightmost() = this->_M_header._M_data;
    }
public:
    _Rb_tree() : _M_node_count(0) { _M_empty_initialize(); }
''')
r('    map();                                                               // called out of line, no copy\n','    map() : _M_t() { }\n')
r('#include "engine/CTimer.h"\n','#include "engine/CTimer.h"\ninline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }\n')
o=L+'/nv/mc/00d83350.cpp'; open(o,'w').write(t.replace('"../src/compiled/','"'+os.environ['W']+'/rebuild/src/compiled/')); print(subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',o,o[:-3]+'obj'],capture_output=True,text=True).stdout[-900:])
