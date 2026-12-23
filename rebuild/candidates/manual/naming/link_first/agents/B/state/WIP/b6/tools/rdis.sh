#!/bin/bash
# rdis.sh ADDR LEN : disassemble retail bytes
source /opt/fable_lane/p9_b6.env
python3 -c "
import sys; sys.path.insert(0,'$W/tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); import pk_all
open('$S/p9_b6/.rd.bin','wb').write(bytes(pk_all.rd(int('$1',16),int('$2'))))"
objdump -D -b binary -mi386 -M intel --adjust-vma=0x$1 $S/p9_b6/.rd.bin | tail -n +8
