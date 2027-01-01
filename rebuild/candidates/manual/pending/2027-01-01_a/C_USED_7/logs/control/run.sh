#!/bin/bash
# run.sh FABLE_EXE REPO OBJDIR : the two command lines behind emu.txt (OBJDIR: 00a36e70.obj built from this kit, 0076e2f0.obj built from the head)
D=$(dirname "$0")
python3 -B $D/emu_valid.py --exe "$1" --repo $2 $3/00a36e70.obj 004c3250 --name "??_GC3DMeshObject@@UAEPAXI@Z" --mut
python3 -B $D/emu_valid.py --exe "$1" --repo $2 $3/0076e2f0.obj 004c31e0 --name "??0C3DMeshObject@@QAE@XZ" --mut
