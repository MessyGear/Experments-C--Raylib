#pragma once
#include <raylib.h>
#include <rlgl.h>
#include "../utility/utils.hpp"
#include "../utility/utils2.hpp"
#include "../utility/assets.hpp"
#include "graphic_elements.hpp"


// This is a thirdparty lib extension using DLLs (RenderDoc)

#if ENABLE_RENDERDOC

    #define NOGDI
    #define NOUSER
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif

#include <windows.h>
#include <assert.h>
#include "../../libs/renderdoc/renderdoc_app.h"

struct RendererDebugger {

    static pRENDERDOC_GetAPI RENDERDOC_GetAPI;
    static RENDERDOC_API_1_1_2* renderDocAPI; 
    static void *renderDocDLL;

    static void* loadRenderDoc();
    static void unloadRenderDoc();

    static void beginRenderDocCapture();
    static void endRenderDocCapture();

    static bool isRenderDocFrameCapturing();
};

#endif

// If your wonder, yes I do touch grass.

class Renderer {

    public:

        Renderer();
        ~Renderer();

        // Make sure you add the appriotate Unifrom data with the shader, if it needs one
        void setCurrentShader(const ShaderIndex newCurrentShader); 

        void beginTargetRender() const { BeginTextureMode(renderBuffers[TARGET_BUFFER]); };
        void endTargetRender() const { EndTextureMode(); };

        void applyShader(Vector2 playerVelArg = {0, 0});

        void drawResult();

        // Without shader applied
        void drawDebugExternal();

        GraphicElements &giveGraphicElements_r();

        static ShaderIndex currentShader;

        // RenderDoc - Debug Rendering Tool.

    private:

        GraphicElements graphicElements;

        void applyShaderToBuffer(int inputBuffer = 0, int outputBuffer = 1);
        void applyShaderToBufferWithDifferentSizes(int inputBuffer = 0, int outputBuffer = 1);
        void applyShaderToSelfBuffer(int inputBuffer);

        // Skips using mulitple buffers and just draws -> Gain Performance, when using low-end shaders
        void applyShaderToTarget();

        RenderTexture2D LoadHDRRender(int width, int height);

        void blendBuffers(int inputBuffer, int outputBuffer);
        void blendBuffersWithDifferentSizes(int inputBuffer, int outputBuffer);

        void initBuffers();

        void copyBuffer(int inputBuffer, int outputBuffer);
        void copyBufferWithDifferentSizes(int inputBuffer, int outputBuffer);

        void downSampleBuffer(int inputBuffer, int outputBuffer);
        void upSampleBuffer(int inputBuffer, int outputBuffer);

        void drawBuffer(int inputBuffer);
        void drawBufferWithDifferentSizes(int inputBuffer, int outputBuffer);

        
        bool applyShaderDirectly = false;

        void applyShaderUniform(UniformIndex uniform, void *data, ShaderIndex shader = currentShader, ShaderUniformDataType uniformType = SHADER_UNIFORM_FLOAT);
        void applyShaderUniformV(UniformIndex uniform, void *data, ShaderIndex shader = currentShader, ShaderUniformDataType uniformType = SHADER_UNIFORM_VEC2);



        RenderTexture2D renderBuffers[NUM_OF_RENDER_BUFFERS];


       
};