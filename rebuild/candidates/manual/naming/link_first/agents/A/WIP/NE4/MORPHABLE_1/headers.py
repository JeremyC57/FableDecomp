# headers.py ROOT : the header part of NE3_MORPHABLE_1 (called by edit.py; also used alone in the trial tree)
import sys
def sub(p,a,b,n=1):
    t=open(p,newline='').read(); assert t.count(a)==n,(p,t.count(a),a[:70]); open(p,'w',newline='').write(t.replace(a,b))
def run(R):
    I=R+'/rebuild/include/libpk/'; p=I+'PKCTRList.h'
    t=open(p,newline='').read(); i=t.index('class PKCContainer_00c17b70 {'); j=t.index('class CTypedListBase {'); body=t[i:j]; assert '\r' not in t
    # the class as it stands stays word for word (the other includers' text must not change); the opt-in has a form of its own
    k=body.index('#ifdef FABLE_RETAIL_LIBPK_CONTAINER_DTOR_INLINE'); s=body[:k]; assert s.count(');')==14
    pure=s.replace(');',') = 0;')+'    virtual ~PKCContainer_00c17b70() { }                        // slot 14\n};\n'
    head='''#ifdef FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
// Opt-in for the units that emit the interface's own table 0x012B2DB0 (its implementations' constructors and destructors): the 14 slots are pure and the empty destructor is inline.
// The table shows both: _purecall in slots 0 to 13, the deleting destructor 0x00C17AF0 in 14. The other form below only declares the slots; a unit that emits the table from it
// refers to 14 functions that do not exist.
'''
    s=pure+'#else\n'; q=body.rstrip('\n')+'\n#endif // FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT\n\n'
    e=t.rindex('#endif'); assert t[e:].strip()=='#endif'
    t=t[:i]+head+s+q+'''#ifndef FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY   // opt-out for the units that still have a list base of their own (0x00C09B70, 0x00C0A610, 0x00C10400, 0x00C104F0)
'''+t[j:e].rstrip('\n')+'\n#endif // FABLE_RETAIL_LIBPK_CONTAINER_INTERFACE_ONLY\n\n'+t[e:]
    open(p,'w',newline='').write(t)
    sub(I+'PKCTRArray.h','class PKCTRArray : public PKCContainer_00c17b70 {\npublic:\n','''class PKCTRArray : public PKCContainer_00c17b70 {
public:
#ifdef FABLE_RETAIL_PKCTRARRAY_CTOR
    PKCTRArray(unsigned int capacity);                          // 0x00C32BA0
#endif
''')
if __name__=='__main__': run(sys.argv[1])
