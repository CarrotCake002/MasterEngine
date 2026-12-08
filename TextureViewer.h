#pragma once

#include "Module.h"
#include "DebugDrawPass.h"
#include "ImGuiPass.h"
#include "ModuleSamplers.h"
#include "ShaderTableDesc.h"

#define QUAD_VERTEX_COUNT 6

struct QuadVertex {
    Vector3 position;
    Vector2 uv;
};

class TextureViewer : public Module
{
public:
    TextureViewer() = default;
    ~TextureViewer() = default;

    // init
    bool init(void);
    void initVertexBuffer(void);
    void initRootSignature(void);
    void initPipelineState(void);
    void initTexture(void);
    void initDebugDraw(void);
    void initImgui(void);
    void initSystemInfo(void);

    // render
    void render(void);
    bool cleanUp(void);

    // Commands
    void resetCommands(void);
    void submitCommands(void);

    // Transition barrier
    void barrierTransitionToRenderTarget(void);
    void barrierTransitionToPresent(void);

    // Screen
    void clearScreen(void);

    // Draw
    void drawTexture(void);
    void renderDebugDraw(void);
    void renderImGui(void);

private:
    // Buffers
    ComPtr<ID3D12Resource> vertexBuffer;
    D3D12_VERTEX_BUFFER_VIEW vertexBufferView;

    // Texture
    ComPtr<ID3D12Resource> textureDog;
    ShaderTableDesc dogDescriptor;

    // Pipeline
    ComPtr<ID3D12RootSignature> rootSignature;
    ComPtr<ID3D12PipelineState> pso;

    // Debug / ImGui
    std::unique_ptr<DebugDrawPass> debugDrawPass;
    std::unique_ptr<ImGuiPass> imgui;

    // Options
    bool showAxis = true;
    bool showGrid = true;
    int  sampler = int(ModuleSamplers::LINEAR_WRAP);

    // Diagnostics
    float       fpsHistory[128] = {};
    int         fpsHistoryIndex = 0;
    std::string cpuName;
    unsigned    cpuCores = 0;

    QuadVertex vertices[QUAD_VERTEX_COUNT] = {
        { Vector3(-1.0f, -1.0f, 0.0f),  Vector2(-0.2f, 1.2f) },
        { Vector3(-1.0f, 1.0f, 0.0f),   Vector2(-0.2f, -0.2f) },
        { Vector3(1.0f, 1.0f, 0.0f),    Vector2(1.2f, -0.2f) },
        { Vector3(-1.0f, -1.0f, 0.0f),  Vector2(-0.2f, 1.2f) },
        { Vector3(1.0f, 1.0f, 0.0f),    Vector2(1.2f, -0.2f) },
        { Vector3(1.0f, -1.0f, 0.0f),   Vector2(1.2f, 1.2f) }
    };
};
