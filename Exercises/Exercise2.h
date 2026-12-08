#pragma once

#include "Module.h"

class Exercise2 : public Module
{
    
    ComPtr<ID3D12Resource>      vertexBuffer;
    D3D12_VERTEX_BUFFER_VIEW    vertexBufferView;
    ComPtr<ID3D12Resource>      bufferUploadHeap;
    ComPtr<ID3D12RootSignature> rootSignature;
    ComPtr<ID3D12PipelineState> pso;
public:

    virtual void init() override;
    virtual void render() override;

private:

    void createVertexBuffer();
    void createRootSignature();
    void createPSO();
};
