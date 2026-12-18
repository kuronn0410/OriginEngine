#include <wrl/client.h>
#include <d3dcommon.h>
#include <Windows.h>
#include <dxcapi.h>
#include <dxgiformat.h>
#include <cstdlib>
#include <cstdint>
#include <climits>
#include <d3d12.h>
#include "Include/Renderer/Render/Renderer.h"
#include "Include/Renderer/Render/ShaderCompiler.h"
#include "Include/Renderer/Mesh/Mesh.h"
#include "Include/Renderer/Object/Object.h"
#include "Include/Renderer/Resource/ResourceManager.h"
#include "Include/Renderer/Render/WorldTransform.h"
#include "Include/Renderer/Object/RenderObject.h"
#include "Include/Renderer/Texture/Texture.h"
//#include <d3dx12.h>
#include <filesystem>
#include <iostream>

namespace Origin
{

    bool Renderer::Initialize(
        ID3D12Device& device)
    {
        std::cout << std::filesystem::current_path() << std::endl;
        
        
        

        // シェーダーのコンパイル
        
        if (!CreateWorldConstantBuffer(device))
        {

            return false;
        }

        return true;
    }

    bool Renderer::CreateWorldConstantBuffer(ID3D12Device& device)
    {
        // ① ConstantBufferに必要なサイズを計算
       // ※256byte境界に揃える
        constexpr UINT MaxObjects = 100;

        alignedWorldTransformSize_ =
            (sizeof(WorldTransform) + 255) & ~255;

        UINT bufferSize =
            alignedWorldTransformSize_ * MaxObjects;

        // ② HEAP_PROPERTIESを設定
        // CPUから毎フレーム書き込みたいのでUPLOAD
        D3D12_HEAP_PROPERTIES heapProperties = {};
        heapProperties.Type = D3D12_HEAP_TYPE_UPLOAD;

        // ③ RESOURCE_DESCを設定
        // BUFFERとして作る
        D3D12_RESOURCE_DESC resourceDesc = {};
        resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        resourceDesc.Width = bufferSize;
        resourceDesc.Height = 1;
        resourceDesc.DepthOrArraySize = 1;
        resourceDesc.MipLevels = 1;
        resourceDesc.SampleDesc.Count = 1;
        resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
        D3D12_RESOURCE_STATES initialState = D3D12_RESOURCE_STATE_GENERIC_READ;

        // ④ CreateCommittedResourceでResource生成
        HRESULT hr = device.CreateCommittedResource(
            &heapProperties,
            D3D12_HEAP_FLAG_NONE,
            &resourceDesc,
            initialState,
            nullptr,
            IID_PPV_ARGS(worldConstantBuffer_.GetAddressOf())
        );
        if (FAILED(hr))
        {
            return false;
        }

        // ⑤ MapしてCPUから書き込めるポインターを取得
        void* mappedData = nullptr;
        D3D12_RANGE readRange = { 0, 0 };
        hr = worldConstantBuffer_->Map(
            0,
            &readRange,
            &mappedData
        );

        if (FAILED(hr))
        {
            return false;
        }

        mappedWorldTransform_ = static_cast<WorldTransform*>(mappedData);

        return true;
    }

    void Renderer::BeginFrame(ID3D12GraphicsCommandList* commandList, ID3D12DescriptorHeap* srvHeap)
    {

        commandList_ = commandList;
        srvHeap_ = srvHeap;
        drawCount_ = 0;
        commandList_->SetDescriptorHeaps(1, &srvHeap_); 

    }

    void Renderer::Draw(const Object& object)
    {
        /*----Objectから情報を取得----*/
        const RenderObject& renderObject = object.GetRenderObject();
        if (camera_ == nullptr)
        {
            return;
        }
        //Meshの情報を取得
        const Mesh* mesh = resourceManager_->GetMesh(renderObject.mesh);
        if (mesh == nullptr)
        {
            return;
        }
        D3D12_VERTEX_BUFFER_VIEW view = mesh->GetVertexBufferView();
        UINT vertexCount = mesh->GetVertexCount();
        D3D12_INDEX_BUFFER_VIEW indexView = mesh->GetIndexBufferView();
        UINT indexCount = mesh->GetIndexCount();

        //Textureの情報を取得
        const Texture* texture = resourceManager_->GetTexture(renderObject.texture);
        if (texture == nullptr)
        {
            return;
        }


        UINT offset = drawCount_ * alignedWorldTransformSize_;


        // WorldTransformの情報を更新
        WorldTransform* current =
            reinterpret_cast<WorldTransform*>(
                reinterpret_cast<uint8_t*>(mappedWorldTransform_) + offset
                );

        current->world = object.GetWorldMatrix();
        current->view = camera_->GetViewMatrix();
        current->projection = camera_->GetProjectionMatrix();

        D3D12_GPU_VIRTUAL_ADDRESS gpuAddress =
            worldConstantBuffer_->GetGPUVirtualAddress() + offset;

        // コマンドリストの設定
        //commandList_->SetDescriptorHeaps(1, &srvHeap_);
        commandList_->SetGraphicsRootSignature(graphicsPipeline_->GetRootSignature());
        commandList_->SetPipelineState(graphicsPipeline_->GetPipelineState());
        commandList_->SetGraphicsRootConstantBufferView(0, gpuAddress);
        commandList_->SetGraphicsRootDescriptorTable(1, texture->GetGPUHandle());
        commandList_->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        commandList_->IASetVertexBuffers(0, 1, &view);
        commandList_->IASetIndexBuffer(&indexView);
        //DrawIndexedInstancedで描画
        commandList_->DrawIndexedInstanced(
            indexCount,
            1,
            0,
            0,
            0
        );
        ++drawCount_;
    }
}

