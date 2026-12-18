#pragma once
#include <d3d12.h>
#include <wrl/client.h>
#include <dxcapi.h>
namespace Origin
{
	/// <summary>
	/// 描画方法とリソースの受け取り方をまとめて管理する
	/// </summary>
	class GraphicsPipeline
	{
	public:
		bool Initialize(
			ID3D12Device& device,
			IDxcBlob& vertexShader,
			IDxcBlob& pixelShader);
		ID3D12PipelineState* GetPipelineState() const
		{
			return pipelineState_.Get();
		}
		ID3D12RootSignature* GetRootSignature() const
		{
			return rootSignature_.Get();
		}
	private:
		bool CreateRootSignature(ID3D12Device& device);//どのようなリソースを使うか
		bool CreatePipelineState(
			ID3D12Device& device,
			IDxcBlob& vertexShader,
			IDxcBlob& pixelShader
		);//どのように描画するか
		Microsoft::WRL::ComPtr<ID3D12PipelineState> pipelineState_;//どのように描画するか
		Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature_;//どのようなリソースを使うか
	};
}