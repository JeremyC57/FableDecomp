# CAIStateGroupBase::GetThingManager

FableWin 0288D830 calls CAIBrain::GetThingManager (0288D6C0). Retail 0091B68F calls this owner to obtain the search tools. The returned reference is *(this->PBrain->ThingManager), at +4 then +1C. Former CPixelShader_CountReferences self used the same two loads.
