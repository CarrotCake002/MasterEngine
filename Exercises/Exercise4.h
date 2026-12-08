#pragma once

#include "Module.h"
#include "DebugDrawPass.h"
#include "ImGuiPass.h"
#include "ModuleSamplers.h"
#include "ShaderTableDesc.h"

class Exercise4 : public Module
{
    ComPtr<ID3D12Resource>          textureDog;
    ShaderTableDesc                 dogDescriptor;
    ComPtr<ID3D12Resource>          vertexBuffer;
    D3D12_VERTEX_BUFFER_VIEW        vertexBufferView;
    ComPtr<ID3D12RootSignature>     rootSignature;
    ComPtr<ID3D12PipelineState>     pso;
    std::unique_ptr<DebugDrawPass>  debugDrawPass;
    std::unique_ptr<ImGuiPass>      imguiPass;
    bool                            showAxis = true;
    bool                            showGrid = true;
    int                             sampler = int(ModuleSamplers::LINEAR_WRAP);

public:

    virtual void init() override;
    virtual void cleanUp() override;
    virtual void preRender() override;
    virtual void render() override;

private:

    void createVertexBuffer(void* bufferData, unsigned bufferSize, unsigned stride);
    void createRootSignature();
    void createPSO();

};
