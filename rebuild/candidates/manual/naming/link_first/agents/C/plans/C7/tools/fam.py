"""fam.py: addresses of the sort/heap families of my range -> (family, algorithm); P = canonical STLport name (canon.py)."""
import sys; sys.path[:0]=['.','pylib']
from base import *
import canon
R=canon.run()
A={'SYM':{'009e6410':'__copy_backward','009e66f0':'__unguarded_linear_insert','009e67c0':'__push_heap','009e6c80':'__unguarded_partition','009e6d10':'__unguarded_insertion_sort_aux','009e6db0':'__adjust_heap','009e6fa0':'__linear_insert','009e7060':'__pop_heap','009e7100':'__make_heap','009e7590':'__insertion_sort','009e7950':'sort_heap','009e7b40':'__partial_sort','009e7d30':'__introsort_loop','009e7e40':'sort'},
'KH':{'00a31280':'__unguarded_linear_insert','00a31380':'__push_heap','00a31480':'__copy_backward','00a32340':'__unguarded_insertion_sort_aux','00a32440':'__adjust_heap','00a329b0':'__unguarded_partition','00a32b50':'__pop_heap','00a32c20':'__make_heap','00a33780':'__linear_insert','00a338c0':'sort_heap','00a340f0':'__insertion_sort','00a342f0':'__partial_sort','00a34720':'__final_insertion_sort','00a34b00':'__introsort_loop','00a35150':'sort'},
'KD':{'00a31410':'__push_heap','00a314e0':'__copy_backward','00a323d0':'__unguarded_insertion_sort_aux','00a32500':'__adjust_heap','00a32a70':'__unguarded_partition','00a32bc0':'__pop_heap','00a32cc0':'__make_heap','00a33800':'__linear_insert','00a339a0':'sort_heap','00a34150':'__insertion_sort','00a34360':'__partial_sort','00a34780':'__final_insertion_sort','00a34c00':'__introsort_loop','00a351b0':'sort'},
'KK':{'00a6b1e0':'__push_heap','00a6b420':'__unguarded_partition','00a6b480':'__unguarded_insertion_sort_aux','00a6b4f0':'__adjust_heap','00a6b780':'__make_heap','00a6b820':'__linear_insert','00a6b950':'__insertion_sort','00a6b990':'sort_heap','00a6bbb0':'__partial_sort','00a6bec0':'__introsort_loop'},
'CH':{'00a6e7c0':'__copy_backward','00a6efd0':'__unguarded_linear_insert','00a6f0f0':'__push_heap','00a6f610':'__unguarded_partition','00a6f8b0':'__unguarded_insertion_sort_aux','00a6fa20':'__adjust_heap','00a701d0':'__pop_heap','00a70630':'__make_heap','00a70f40':'__linear_insert','00a717a0':'__insertion_sort','00a719a0':'sort_heap','00a72240':'__final_insertion_sort','00a72300':'__partial_sort','00a72fa0':'__introsort_loop','00a735a0':'sort'},
'CD':{'00a6e840':'__copy_backward','00a6f070':'__unguarded_linear_insert','00a6f1d0':'__push_heap','00a6f6f0':'__unguarded_partition','00a6f910':'__unguarded_insertion_sort_aux','00a6fb40':'__adjust_heap','00a70280':'__pop_heap','00a706b0':'__make_heap','00a70ff0':'__linear_insert','00a71810':'__insertion_sort','00a71a40':'sort_heap','00a722a0':'__final_insertion_sort','00a72380':'__partial_sort','00a730e0':'__introsort_loop','00a73600':'sort'},
'FL':{'00a586d0':'__push_heap','00a5a540':'__unguarded_insertion_sort_aux','00a5a580':'__adjust_heap','00a5a660':'__make_heap','00a5a770':'__linear_insert','00a5a7d0':'sort_heap','00a5a860':'__insertion_sort','00a5a8a0':'__partial_sort','00a5aaa0':'__introsort_loop','00a5aba0':'sort'}}
F={a:(f,n,R[(f,n)]) for f,m in A.items() for a,n in m.items()}
if __name__=='__main__':
    sys.path.insert(0,'.'); import pickle
    CL=pickle.load(open(ME+'/data/callers.pkl','rb')) if os.path.exists(ME+'/data/callers.pkl') else {}
    mine=collections.Counter(x['landed_row'] for x in IN); tot=0
    for a,(f,n,P) in sorted(F.items()):
        s=selfs.get(a,{}).get('symbol') or '(empty) '+ent[a]['Source'][-50:] if a in ent else 'NOT LANDED'
        tot+=mine[a]; print(f,a,claim(a) or '-',n,'OK' if s==P else 'self '+s[:110],mine[a])
    print('entries',tot)
