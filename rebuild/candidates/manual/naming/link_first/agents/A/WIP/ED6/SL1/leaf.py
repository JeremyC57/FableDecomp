import glob; W=__import__('os').environ['W']+'/rebuild/'
def cut(a,pref,extra=0):
    f=glob.glob(W+'src/compiled/*/*/*_%s.cpp'%a)[0]; L=open(f,newline='').read().split('\n'); K=[i for i,l in enumerate(L) if l.startswith(pref)]; assert len(K)==1,(a,K)
    del L[K[0]-extra:K[0]+1]; open(f,'w',newline='').write('\n'.join(L))
B='// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCContainedBank@'
for a in ('004cf810','00527910','00882bc0'): cut(a,B)
cut('008d58d0','// Leaf: ?PerformAction@CCreatureAction_FireMissileWeapon@@UAEXXZ',2)
cut('00a9d730','// Leaf: ?M@C3DAnimationManager@@QAEXK@Z')
cut('008bcfb0','// Leaf: ??0CCreatureAction_TeleportOut@@QAE@PAVCThingCreatureBase@@PAV')
