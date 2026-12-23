// opt-in blocks for rebuild/include/engine/CEngineWeatherRenderer.h (rows 00b54100 00b54210 00b54310); place: patches/HEADER_CEngineWeatherRenderer.patch
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_GETSETTINGS
struct CEngineWeatherSettingsView;
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_GETSETTINGS
public: CEngineWeatherSettingsView& GetSettings();
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_GETSETTINGS
struct CEngineWeatherSettingsView;
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERRAINBOX
class C3DVector;
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERSNOWBOX
class C3DVector;
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERMIST
class CEngineComponentRenderParams;
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_GETSETTINGS
public: CEngineWeatherSettingsView& GetSettings();
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERRAINBOX
private: void RenderRainBox(const C3DVector& boxPos); public:
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERSNOWBOX
private: void RenderSnowBox(const C3DVector& boxPos); public:
#endif
#ifdef FABLE_RETAIL_CENGINEWEATHERRENDERER_RENDERMIST
private: void RenderMist(const CEngineComponentRenderParams& params); public:
#endif
