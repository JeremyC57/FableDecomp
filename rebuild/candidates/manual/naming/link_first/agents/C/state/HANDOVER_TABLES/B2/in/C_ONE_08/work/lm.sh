# lm.sh: local_models.py (coordinator/kit, unchanged) on the kit's stage -> w/lm.out
cd /home/user/FableDecomp && nice python3 -B tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py SCRATCH/swarm/names1c/lm/C_ONE_08 > SCRATCH/swarm/names1c/w/lm.out 2>&1; tail -1 SCRATCH/swarm/names1c/w/lm.out
