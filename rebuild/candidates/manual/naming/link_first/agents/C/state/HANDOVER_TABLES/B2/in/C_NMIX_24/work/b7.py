from b3 import *
R('0090c2d0',(' && GetCreature().GetTC(&member)',' && PBrain->GetCreature().GetTC(&member)'),('                if (GetWorld().GetFrame() < village->NextFrameToFollowPlayer)\n','                const CWorld& world = GetWorld();\n                long next_frame = village->NextFrameToFollowPlayer;\n                if (world.GetFrame() < next_frame)\n'))
