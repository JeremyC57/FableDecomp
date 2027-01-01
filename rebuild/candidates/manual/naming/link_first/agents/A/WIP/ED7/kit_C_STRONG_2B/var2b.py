"""var2b.py : wrong variants of the sixteen functions (shared headers in an overlay); the unit's own test has to reject each. Writes variants.tsv"""
import os,sys,shutil,subprocess,importlib.util,io,contextlib
B=os.environ['L']+'/kit_C_STRONG_2B'; W=os.environ['W']; spec=importlib.util.spec_from_file_location('rt',os.environ['L']+'/kit_C_STRONG_1B/rt.py'); ar=sys.argv[1:]; sys.argv=['rt',B]; rt=importlib.util.module_from_spec(spec); spec.loader.exec_module(rt)
C='stlport/fable_containers.h'; H='engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h'
V=[('operator','second weight stored as a float too',H,'if (GetWeightFromParams(dotB, distanceB) < weightA)','volatile float weightB = GetWeightFromParams(dotB, distanceB);\n        if (weightB < weightA)'),
('operator','first weight not stored (both weights wide)',H,'        float weightA = GetWeightFromParams(dotA, distanceA);','        double weightA = pow((double)dotA, (double)(float)((long)distanceA / 4 * 2 + 1));'),
('operator','<= for <',H,'distanceB) < weightA','distanceB) <= weightA'),('operator','farther first',H,'distanceB) < weightA','distanceB) > weightA'),
('operator','exponent without the + 1',H,'/ 4 * 2 + 1','/ 4 * 2 + 3'),('operator','distance in steps of 8',H,'distance / 4','distance / 8'),
('median','a and c compared first',C,'@median@if(__comp(__a,__b))','if(__comp(__a,__c))'),('median','last two results swapped',C,'@median@            return __c;\n    else\n        return __b;' ,''),
('unguarded_partition','comparison turned round in the second walk',C,'while(comp(pivot,*last)) --last;','while(!comp(*last,pivot) && last!=first) --last;'),('unguarded_partition','<= for <',C,'if(!(first<last)) return first;','if(!(first<=last)) return first;'),
('unguarded_linear_insert','arguments turned round',C,'while(comp(val,*next)) {','while(!comp(*next,val)) {'),
('linear_insert','never to the front at once',C,'        copy_backward(first,last,last+1);\n        *first=val;\n    } else','        *last=*first; *first=val;\n    } else'),
('insertion_sort','starts one later',C,'for(_RandomAccessIter __i=__first+1;__i!=__last;++__i)\n        __linear_insert','for(_RandomAccessIter __i=__first+2;__i<__last;++__i)\n        __linear_insert'),
('unguarded_insertion_sort_aux','skips the first',C,'for(_RandomAccessIter __i=__first;__i!=__last;++__i)\n        __unguarded_linear_insert(__i,_Tp(*__i),__comp);','for(_RandomAccessIter __i=__first+1;__i<__last;++__i)\n        __unguarded_linear_insert(__i,_Tp(*__i),__comp);'),
('final_insertion_sort / introsort_loop','threshold 15',C,'#define __stl_threshold 16','#define __stl_threshold 15'),
('introsort_loop','depth limit not counted down',C,'        --__depth_limit;\n','        \n'),('introsort_loop','heap branch one level later',C,'if(__depth_limit==0) {','if(__depth_limit==-1) {'),
('sort','depth lg(n) instead of 2 lg(n)',C,'__lg(__last-__first)*2,__comp','__lg(__last-__first),__comp'),
('partial_sort','heap not taken apart',C,'    sort_heap(__first,__middle,__comp);\n',''),
('sort_heap','stops one early',C,'while(last-first>1)','while(last-first>2)'),
]
# the comparison as the 21 head rows have it, word for word (GetScore and operator() of 0x00978A00)
hr=subprocess.run(['git','show','HEAD:rebuild/src/compiled/00/97/std_pushheap_00978a00.cpp'],cwd=W,capture_output=True).stdout.decode('latin1').replace('\r\n','\n')
gs=hr[hr.index('    float GetScore('):hr.index('    __declspec(noinline) bool operator()')]; kh=open(B+'/st/rebuild/include/'+H,encoding='latin1').read(); old=kh[kh.index('    bool operator()('):kh.index('#ifdef FABLE_RETAIL_CTHINGCOMPARE')]
V.append(('operator','the comparison of the 21 head rows, word for word',H,old,gs+'    bool operator()(const CThing* a, const CThing* b) const\n    {\n        float scoreA = GetScore(a);\n        if (GetScore(b) < scoreA)\n            return true;\n        return false;\n    }\n'))
# the heap bodies: shown by their text in the header
t=open(W+'/rebuild/include/'+C,encoding='latin1').read()
V+=eval(open(os.path.dirname(os.path.abspath(__file__))+'/heapvar.txt').read())
out=[]
for host in ('00979260','0097aae0'):
    for n,(f,what,file,a,b) in enumerate(V):
        if host=='0097aae0' and f!='operator': continue
        ov=B+'/var/inc'; shutil.rmtree(B+'/var',ignore_errors=True); shutil.copytree(B+'/st/rebuild/include',ov)
        src=ov+'/'+file; os.makedirs(os.path.dirname(src),exist_ok=True); x=open(src if os.path.exists(src) else W+'/rebuild/include/'+file,encoding='latin1').read(); y=None
        if a.startswith('@median@'):
            i=x.index('FABLE_STLP_NOINLINE const _Tp& FABLE_STLP_FASTCALL __median('); a=a[8:]; j=x.index(a,i) if b else None
            y=x[:j]+b+x[j+len(a):] if b else x[:i]+x[i:].replace('    else if(__comp(__b,__c))\n        return __c;\n    else\n        return __b;','    else if(__comp(__b,__c))\n        return __b;\n    else\n        return __c;',1)
        else: assert a in x,(f,what); y=x.replace(a,b)
        assert y!=x; open(src,'w',encoding='latin1',newline='').write(y)
        import glob; o=B+'/var/%s.obj'%host; r=rt.obj(glob.glob(B+'/st/rebuild/src/compiled/00/97/*_%s.cpp'%host)[0],o,ov)
        if r: res='NO COMPILE '+r[-200:].replace('\n',' ')
        else:
            g,m=rt.run(host,o); res='FAIL (rejected)' if g!='PASS' else 'PASSED: NOT REJECTED'; msg=[l for l in m.split('\n') if 'list' in l or 'sort' in l or 'LNK' in l]; res+='\t'+(msg[0][:150] if msg else m[-150:].replace('\n',' '))
        out.append('%s\t%s\t%s\t%s'%(host,f,what,res)); print(out[-1],flush=True)
open(os.path.dirname(os.path.abspath(__file__))+'/variants.tsv','w').write('unit\tfunction\twhat is wrong\tresult\tfirst message\n'+'\n'.join(out)+'\n')
