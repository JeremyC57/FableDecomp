# q1.sh: the three rows of vector<CParticleConstraintDebugLine>: HEAD's objects (newhead/), tests, deliberate errors; end word Q1DONE
. ./env.sh; for r in 00ae4ea0 00ae4ee0; do bash cc.sh $PWD/head/$r.cpp $PWD/obj/h/$r.obj /O2 /Oy; done
. ./env.sh; python3 gent.py 00ae4ea0 00ae4ee0 00ae6c70; bash run7.sh 00ae4ea0 00ae4ee0 00ae6c70; python3 ctl3.py 00ae4ea0 00ae4ee0 00ae6c70; echo Q1DONE
