#include "renderer.hpp"

// Thirdparty lib for debugging purposes

#if ENABLE_RENDERDOC

pRENDERDOC_GetAPI RendererDebugger::RENDERDOC_GetAPI;
RENDERDOC_API_1_1_2* RendererDebugger::renderDocAPI = nullptr; 
void *RendererDebugger::renderDocDLL = nullptr;

void *RendererDebugger::loadRenderDoc() {

    void *renderDocDLL = (void *) LoadLibraryA("renderdoc.dll");

    if(renderDocDLL == nullptr)
        Utils::exitApp("RenderDoc DLL was not found!");

    // This some sloppy code, even I coudld't understand it.

    pRENDERDOC_GetAPI RENDERDOC_GetAPI = 
    (pRENDERDOC_GetAPI)GetProcAddress((HMODULE)renderDocDLL, "RENDERDOC_GetAPI");
    RENDERDOC_GetAPI(eRENDERDOC_API_Version_1_7_0, (void **)&renderDocAPI);

    if(renderDocAPI == nullptr)
        Utils::exitApp("RenderDoc API was injected and didn't init right");

    return renderDocDLL;
}

void RendererDebugger::unloadRenderDoc() {

    // renderDocAPI->Shutdown();
}

void RendererDebugger::beginRenderDocCapture() {

    if(renderDocAPI != nullptr)
        renderDocAPI->StartFrameCapture(nullptr, nullptr);
}

void RendererDebugger::endRenderDocCapture() {

    if(renderDocAPI != nullptr)
        renderDocAPI->EndFrameCapture(nullptr, nullptr);
}

bool RendererDebugger::isRenderDocFrameCapturing() {

    if(renderDocAPI != nullptr) return renderDocAPI->IsFrameCapturing();

    return false;
}

#endif

ShaderIndex Renderer::currentShader = ShaderIndex::BLUR;

Renderer::Renderer() {

    initBuffers();
}

Renderer::~Renderer() {

#if ENABLE_RENDERDOC

    RendererDebugger::unloadRenderDoc();

#endif
}

void Renderer::setCurrentShader(const ShaderIndex newCurrentShader) {

    currentShader = newCurrentShader;
}

// The playerVel is optional, only use for shaders that need it.
void Renderer::applyShader(Vector2 playerVelArg) {

    switch(currentShader) {

        case ShaderIndex::REMOVE_BLACK:

            applyShaderDirectly = true;
            break;

        case ShaderIndex::GREYSCALE:

            applyShaderDirectly = true;
            break;

        case ShaderIndex::FOG: {

            // If you don't know what a buffer is: It's just a temp pool of memory used to do stuff.

            Shaders::uniforms[UniformIndex::FOG_POS].data = &playerVelArg;

            SetShaderValueV(
                Shaders::shader[ShaderIndex::FOG],
                Shaders::uniforms[UniformIndex::FOG_POS].loc,
                Shaders::uniforms[UniformIndex::FOG_POS].data,
                SHADER_UNIFORM_VEC2, 1
            );
            
            Vector2 size = Utils::getScreenSizeV();
            Shaders::uniforms[UniformIndex::FOG_WINDOW_SIZE].data = &size;

            SetShaderValueV(
                Shaders::shader[currentShader],
                Shaders::uniforms[UniformIndex::FOG_WINDOW_SIZE].loc,
                Shaders::uniforms[UniformIndex::FOG_WINDOW_SIZE].data,
                SHADER_UNIFORM_VEC2, 1
            );
            
            float time = GetTime();
            Shaders::uniforms[UniformIndex::FOG_TIME].data = &time;

            SetShaderValue(
                Shaders::shader[currentShader],
                Shaders::uniforms[UniformIndex::FOG_TIME].loc,
                Shaders::uniforms[UniformIndex::FOG_TIME].data,
                SHADER_UNIFORM_FLOAT
            );
            
            applyShaderDirectly = true;
            break;
        }

        case ShaderIndex::BLUR: {

            // X-axis bluring

            Vector2 axis = {1.0f, 0.0f};
            applyShaderUniformV(UniformIndex::BLUR_AXIS, &axis);
            applyShaderToBufferWithDifferentSizes(TARGET_BUFFER, 2);

            // Y-axis bluring

            axis = {0.0f, 1.0f};
            Shaders::uniforms[UniformIndex::BLUR_AXIS].data = &axis;   
            applyShaderToBufferWithDifferentSizes(2, 3);

            // Merge Y-axis and X-axis Textures Together

            blendBuffersWithDifferentSizes(3, 2);
            copyBuffer(2, TARGET_BUFFER);

            // This code runs slower (the one commented) than the other one!

            // copyBuffer(2, TARGET_BUFFER);
            // copyBuffer(3, TARGET_BUFFER);

            break;
        }

        // Avoid using small circles. (This when using max bloom can reduce performance to -50%!)

        case ShaderIndex::BLOOM_FŬSI: {

            // Apply affects on second buffer
            copyBuffer(TARGET_BUFFER, 1);

            for(int i = 1; i < NUM_OF_RENDER_BUFFERS - 1; i++)
                downSampleBuffer(i, i + 1);

            BeginBlendMode(BLEND_ADDITIVE);
            {
                for(int i = NUM_OF_RENDER_BUFFERS - 1; i > 1; i--)
                    upSampleBuffer(i, i - 1);
            }
            EndBlendMode();

            // Render with exposure
            applyShaderToBufferWithDifferentSizes(1, TARGET_BUFFER);
            break;
        }

        case ShaderIndex::WAVE: {

            Vector2 windowSize = Utils::getScreenSizeV();
            applyShaderUniformV(UniformIndex::WAVE_RESOLUTION, &windowSize);

            float time = GetTime();
            applyShaderUniform(UniformIndex::WAVE_TIME, &time);

            applyShaderDirectly = true;
            break;
        }

        case ShaderIndex::RAYTACER: {

            // Need to use OpenGL cords, I'll write something to fix that. <- It will never be removed

            Vector2 windowSize = Utils::getScreenSizeV(); 
            applyShaderUniformV(UniformIndex::RAYTRACER_WINDOW_SIZE, &windowSize);

            float time = GetTime();
            applyShaderUniform(UniformIndex::RAYTRACER_TIME, &time);

            Vector2 mousePos = Utils::getMousePosForOpenGL();
            applyShaderUniformV(UniformIndex::RAYTRACER_MOUSE_POS, &mousePos);
            
            int numOfLights = graphicElements.lightSources.size();
            applyShaderUniform(
                UniformIndex::RAYTRACER_NUM_OF_LIGHTS, &numOfLights,
                ShaderIndex::RAYTACER, SHADER_UNIFORM_INT
            );

            int lightStrideI = LIGHT_POS_START_INDEX;

            for(const auto lightSource : graphicElements.lightSources) {

                Vector2 lightPos = Utils::convertToGLCoords(lightSource.position);
                applyShaderUniformV((UniformIndex) lightStrideI, &lightPos);

                Utils::cVector3 color = lightSource.color;

                applyShaderUniformV(
                    (UniformIndex) (lightStrideI + 1), 
                    &color, ShaderIndex::RAYTACER, 
                    SHADER_UNIFORM_VEC3
                );

                // skips 2 strides for each element

                lightStrideI += LIGHT_POS_STRIDE;
            }

            int NumOfobjects = graphicElements.shadowBoxes.size();
            applyShaderUniform(
                UniformIndex::RAYTRACER_NUM_OBJECTS,
                &NumOfobjects, ShaderIndex::RAYTACER,
                SHADER_UNIFORM_INT
            );
            
            int i = SHADOW_BOXES_START_INDEX;

            for(const auto shadowBox : graphicElements.shadowBoxes) {

                Rectangle shadowBoxGL = Utils::convertToGLRect(shadowBox);

                applyShaderUniformV(
                    (UniformIndex) i++,
                    &shadowBoxGL, ShaderIndex::RAYTACER,
                    SHADER_UNIFORM_VEC4
                );
            }

            applyShaderToSelfBuffer(1);
            blendBuffersWithDifferentSizes(1, TARGET_BUFFER);
            break;
        }
    }
}

void Renderer::drawResult() {

    if(applyShaderDirectly) {

        applyShaderToTarget();
        applyShaderDirectly = false;
        return;
    }

    DrawTextureRec(
        renderBuffers[TARGET_BUFFER].texture,
        {
            0, 0, 
            (float) renderBuffers[TARGET_BUFFER].texture.width, 
            -(float) renderBuffers[TARGET_BUFFER].texture.height
        }, {0, 0}, 
        WHITE
    );
}

void Renderer::drawDebugExternal() {

    if(Global::selectedShadowBox_p) {

        DrawRectangleLinesEx(*Global::selectedShadowBox_p, 4.0f, DEBUG_COLOR);

        if(Global::deleteSelectedGraphicElement) {

            Global::deleteSelectedGraphicElement = false;

            for(
                auto it = graphicElements.shadowBoxes.begin(); 
                it < graphicElements.shadowBoxes.end();
                it++
            ) {

                if(Utils::isSameXY(*Global::selectedShadowBox_p, *it)) {

                    it = graphicElements.shadowBoxes.erase(it);
                    Global::selectedShadowBox_p = nullptr;
                    return;
                }
            }

        }
    }

    if(Global::selectedLightSource_p) {

        DrawCircleLinesV(Global::selectedLightSource_p->position, 40.0f, DEBUG_COLOR);

        if(Global::deleteSelectedGraphicElement) {

            Global::deleteSelectedGraphicElement = false;

            for(
                auto it = graphicElements.lightSources.begin(); 
                it < graphicElements.lightSources.end();
                it++
            ) {

                if(Utils::isSameLightSource(*Global::selectedLightSource_p, *it)) {

                    it = graphicElements.lightSources.erase(it);
                    Global::selectedLightSource_p = nullptr;
                    return;
                }
            }
        }
    }

    if(Global::showAllShadowBoxesDebug) {

        for(int i = 0; i < graphicElements.shadowBoxes.size(); i++) {

            if(Mouse::isClickedL(graphicElements.shadowBoxes[i]))
                Global::selectedShadowBox_p = &graphicElements.shadowBoxes[i];

            DrawRectangleLinesEx(graphicElements.shadowBoxes[i], 2.0f, DEBUG_COLOR2);
        }
    }

    if(Global::showAllLightSourcesDebug) {

        for(int i = 0; i < graphicElements.lightSources.size(); i++) {
            
            if(Mouse::isClickedLforCircle(graphicElements.lightSources[i].position))
                Global::selectedLightSource_p = &graphicElements.lightSources[i];

            DrawCircleLinesV(graphicElements.lightSources[i].position, 20.0f, DEBUG_COLOR2);
        }
    }
}

GraphicElements &Renderer::giveGraphicElements_r() {

    return graphicElements;
}

void Renderer::applyShaderToBuffer(int inputBuffer, int outputBuffer) {

    BeginTextureMode(renderBuffers[outputBuffer]);
    {
        BeginShaderMode(Shaders::shader[currentShader]);
        {
            drawBuffer(inputBuffer);
        }
        EndShaderMode();
    }
    EndTextureMode();
}

void Renderer::applyShaderToBufferWithDifferentSizes(int inputBuffer, int outputBuffer) {

    BeginTextureMode(renderBuffers[outputBuffer]);
    {
        BeginShaderMode(Shaders::shader[currentShader]);
        {
            drawBufferWithDifferentSizes(inputBuffer, outputBuffer);
        }
        EndShaderMode();
    }
    EndTextureMode();
}

void Renderer::applyShaderToSelfBuffer(int inputBuffer) {

    BeginTextureMode(renderBuffers[inputBuffer]);
    {
        BeginShaderMode(Shaders::shader[currentShader]);
        {
            drawBuffer(inputBuffer);
        }
        EndShaderMode();
    }
    EndTextureMode();
}

void Renderer::applyShaderToTarget() {

    BeginShaderMode(Shaders::shader[currentShader]);
    {
        DrawTextureRec(
            renderBuffers[TARGET_BUFFER].texture,
            {
                0, 0, 
                (float) renderBuffers[TARGET_BUFFER].texture.width, 
                -(float) renderBuffers[TARGET_BUFFER].texture.height
            }, {0, 0}, 
            WHITE
        );
    }
    EndShaderMode();
}

// Doesn't require HD monitors.

RenderTexture2D Renderer::LoadHDRRender(int width, int height) {

    RenderTexture2D tempBuffer;

    // Load an empty framebuffer
    tempBuffer.id = rlLoadFramebuffer(); 

    if(tempBuffer.id > 0) {
        rlEnableFramebuffer(tempBuffer.id);

        // Create color texture (default to RGBA)
        tempBuffer.texture.id = rlLoadTexture(
            NULL,
            width,
            height,
            PIXELFORMAT_UNCOMPRESSED_R16G16B16A16,
            1
        );

        tempBuffer.texture.width = width;
        tempBuffer.texture.height = height;
        tempBuffer.texture.format = PIXELFORMAT_UNCOMPRESSED_R16G16B16A16;
        tempBuffer.texture.mipmaps = 1;

        // Create depth renderbuffer/texture
        tempBuffer.depth.id = rlLoadTextureDepth(width, height, true);
        tempBuffer.depth.width = width;
        tempBuffer.depth.height = height;
        tempBuffer.depth.format = 19; // DEPTH_COMPONENT_24BIT?
        tempBuffer.depth.mipmaps = 1;

        // Attach color texture and depth renderbuffer/texture to FBO
        rlFramebufferAttach(
            tempBuffer.id,
            tempBuffer.texture.id,
            RL_ATTACHMENT_COLOR_CHANNEL0,
            RL_ATTACHMENT_TEXTURE2D,
            0
        );

        rlFramebufferAttach(
            tempBuffer.id,
            tempBuffer.depth.id,
            RL_ATTACHMENT_DEPTH,
            RL_ATTACHMENT_RENDERBUFFER,
            0
        );

        // Check if buffer is complete with attachments (valid)
        if(rlFramebufferComplete(tempBuffer.id))
            TRACELOG(
                LOG_INFO,
                "FBO: [ID %i] renderBuffer object created successfully",
                tempBuffer.id
            );

        rlDisableFramebuffer();
    } else 
        TRACELOG(LOG_WARNING, "FBO: renderBuffer object can not be created");

    // I use windows btw, sorry for flexing. :)

    SetTextureFilter(tempBuffer.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureWrap(tempBuffer.texture, TEXTURE_WRAP_CLAMP);

    return tempBuffer;
}

void Renderer::blendBuffers(int inputBuffer, int outputBuffer) {

    // The texture.height it negative since OpenGL flips y-axis. LOL

    BeginTextureMode(renderBuffers[outputBuffer]);
    {
        BeginBlendMode(BLEND_ADDITIVE);
        {
            drawBuffer(inputBuffer);
        }
        EndBlendMode();
    }
    EndTextureMode();
}

void Renderer::blendBuffersWithDifferentSizes(int inputBuffer, int outputBuffer) {

    BeginTextureMode(renderBuffers[outputBuffer]);
    {
        BeginBlendMode(BLEND_ADDITIVE);
        {
            drawBufferWithDifferentSizes(inputBuffer, outputBuffer);
        }
        EndBlendMode();
    }
    EndTextureMode();
}

void Renderer::initBuffers() {

    // Some Vendors can struggle with this many buffers. Use lower when in OpenGL-ES
    renderBuffers[TARGET_BUFFER] = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());

    Vector2 bufferSize = {Utils::getScreenSizeV().x / 2.0f, Utils::getScreenSizeV().y / 2.0f};

    for(int i = 1; i < NUM_OF_RENDER_BUFFERS; i++) {

        renderBuffers[i] = LoadHDRRender(bufferSize.x, bufferSize.y);

        bufferSize.x /= 2.0f;
        bufferSize.y /= 2.0f;
    }
}

void Renderer::copyBuffer(int inputBuffer, int outputBuffer) {

    // The buffers can have different sizes

    BeginTextureMode(renderBuffers[outputBuffer]);
    {
        drawBufferWithDifferentSizes(inputBuffer, outputBuffer);
    }
    EndTextureMode();
}

void Renderer::copyBufferWithDifferentSizes(int inputBuffer, int outputBuffer) {

    BeginTextureMode(renderBuffers[outputBuffer]);
    {
        DrawTexturePro(
            renderBuffers[inputBuffer].texture,
            {
                0, 0,
                (float) renderBuffers[inputBuffer].texture.width,
                -(float) renderBuffers[inputBuffer].texture.height,
            },
            {
                0, 0, 
                (float) renderBuffers[outputBuffer].texture.width, 
                -(float) renderBuffers[outputBuffer].texture.height
            }, 
            {0, 0}, 0.0f,
            WHITE
        );
    }
    EndTextureMode();
}

void Renderer::downSampleBuffer(int inputBuffer, int outputBuffer) {

    Vector2 bufferSize = {
        (float)  renderBuffers[outputBuffer].texture.width,
        (float) renderBuffers[outputBuffer].texture.height
    };

    applyShaderUniformV(UniformIndex::DOWN_SAMPLE_TEXTURE_SIZE, &bufferSize, ShaderIndex::DOWN_SAMPLING);

    BeginTextureMode(renderBuffers[outputBuffer]);
    {
        ClearBackground(BLANK);
        BeginShaderMode(Shaders::shader[ShaderIndex::DOWN_SAMPLING]);
        {
            drawBufferWithDifferentSizes(inputBuffer, outputBuffer);
        }
        EndShaderMode();
    }   
    EndTextureMode();
}

void Renderer::upSampleBuffer(int inputBuffer, int outputBuffer) {

    // We use filter radius instead of bufferSize

    Vector2 bufferSize = {
        (float)  renderBuffers[outputBuffer].texture.width,
        (float) renderBuffers[outputBuffer].texture.height
    };

    applyShaderUniformV(UniformIndex::UP_SAMPLE_TEXTURE_SIZE, &bufferSize, ShaderIndex::UP_SAMPLING);                                                         

    BeginTextureMode(renderBuffers[outputBuffer]);
    {
        BeginShaderMode(Shaders::shader[ShaderIndex::UP_SAMPLING]);
        {
            drawBufferWithDifferentSizes(inputBuffer, outputBuffer);
        }
        EndShaderMode();
    }   
    EndTextureMode();
}

void Renderer::drawBuffer(int inputBuffer) {

    DrawTextureRec(
        renderBuffers[inputBuffer].texture,
        {
            0, 0,
            (float) renderBuffers[inputBuffer].texture.width,
            -(float) renderBuffers[inputBuffer].texture.height,
        },
        {0, 0}, WHITE
    );
}

void Renderer::drawBufferWithDifferentSizes(int inputBuffer, int outputBuffer) {

    DrawTexturePro(
        renderBuffers[inputBuffer].texture,
        {
            0, 0,
            (float) renderBuffers[inputBuffer].texture.width,
            -(float) renderBuffers[inputBuffer].texture.height,
        },
        {
            0, 0,
            (float) renderBuffers[outputBuffer].texture.width,
            (float) renderBuffers[outputBuffer].texture.height,
        }, 
        {0, 0}, 0.0f,
        WHITE
    );
}

void Renderer::applyShaderUniform(
    UniformIndex uniform, void *data, 
    ShaderIndex shader, ShaderUniformDataType uniformType
) {

    // Hopefully no-scoping doesn't happen!

    Shaders::uniforms[uniform].data = data;

    SetShaderValue(
        Shaders::shader[shader],
        Shaders::uniforms[uniform].loc,
        Shaders::uniforms[uniform].data,
        uniformType
    );
}

void Renderer::applyShaderUniformV(
    UniformIndex uniform, void *data, 
    ShaderIndex shader, ShaderUniformDataType uniformType
) {

    // Hopefully no-scoping doesn't happen!

    Shaders::uniforms[uniform].data = data;

    SetShaderValueV(
        Shaders::shader[shader],
        Shaders::uniforms[uniform].loc,
        Shaders::uniforms[uniform].data,
        uniformType, 1
    );
}
