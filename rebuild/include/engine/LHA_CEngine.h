#ifndef FABLE_ENGINE_LHA_CENGINE_H
#define FABLE_ENGINE_LHA_CENGINE_H
namespace LHA {
// Public sound-engine interface. This declaration provides its output enum.
// Ego_r LF_ENUM 0x62C8B and FableWin LF_ENUM 0x70BB7.
class CEngine {
public:
    enum EOutputConfigs {
        E_OUTPUT_CONFIG_HEADPHONES = 0,
        E_OUTPUT_CONFIG_SPEAKERS = 1
    };
};
}
#endif
