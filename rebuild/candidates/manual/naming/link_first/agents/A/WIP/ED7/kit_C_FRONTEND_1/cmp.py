import sys; a=sys.argv; import copies7 as Z7; from lib7 import *
F=funcs(a[1])
for n,q in (('?Input@CFrontendGameComponent@@AAEXXZ','004963a0'),('?SetMode@CFrontendGameComponent@@AAEXW4EGameMode@@@Z','00495fe0'),('?ClearString@CFrontendGameComponent@@AAEXXZ','004944c0')):
    print(n,len(F[n][1]) if n in F else None,(Z7.eq(F[n][1],F[n][2],int(q,16)) or 'EQ') if n in F else 'none')
