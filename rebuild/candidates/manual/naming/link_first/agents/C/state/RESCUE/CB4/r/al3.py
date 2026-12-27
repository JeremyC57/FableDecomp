import re
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/al1.py').read().split('# homes')[0])
for a in ('004ebca9','004ebf32','004e9ad3','005f9f5a'):
    t=kit(a); t,n=re.subn(r'    (T\*|pointer) _M_allocate_and_copy\(unsigned int n, (?:const T\*|const_pointer) first, (?:const T\*|const_pointer) last\);',r'    template <class I> \1 _M_allocate_and_copy(unsigned int n, I first, I last);',t); assert n==1,a; w(a,t)
for a in ('004ebedb','004e9c63'):
    t=kit(a); t,n=re.subn(r'    T\* _M_allocate_and_copy\(unsigned int n, const T\* first, const T\* last\)\n',r'    template <class I> T* _M_allocate_and_copy(unsigned int n, I first, I last)\n',t); assert n==1,a; w(a,t)
w('004ec10f',sub(kit('004ec10f'),('    T* _M_allocate_and_copy(size_t n, const T* first, const T* last)\n','protected:\n    template <class I> T* _M_allocate_and_copy(size_t n, I first, I last)\n'),
 ('template <class T> struct _STLP_alloc_proxy : allocator<T> {\n    T* _M_data;\n};','template <class V, class T, class A> class _STLP_alloc_proxy : public A { public:\n    V _M_data;\n};'),
 ('_STLP_alloc_proxy<T> _M_end_of_storage;     // +8','_STLP_alloc_proxy<T*, T, A> _M_end_of_storage;   // +8'),('class A = allocator<T> > struct vector {   ','class A = allocator<T> > class vector { public:')))
w('005f83d7',sub(land('005f83d7'),('    T* _M_allocate_and_copy(unsigned int n, const T* first, const T* last)\n','    template <class I> T* _M_allocate_and_copy(unsigned int n, I first, I last)\n')))
w('00515020',sub(kit('00515020'),('    template <class _ForwardIterator>\n    pointer _M_all','protected:\n    template <class _ForwardIterator>\n    pointer _M_all')))
