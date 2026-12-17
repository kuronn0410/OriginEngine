#pragma once
#include <d3d12.h>
#include <wrl/client.h>	
namespace Origin
{
	//GPU上で実行される、指定した描画処理の経過時間を計測するクラス。
	class GPUTimer
	{
	public:
		bool Initialize(
			ID3D12Device* device,
			ID3D12GraphicsCommandList* commandList,
			ID3D12CommandQueue* commandQueue
		);
		void Start();
		void Stop();
		void Resolve();
		float GetElapsedMs() const;

	private:
		Microsoft::WRL::ComPtr<ID3D12QueryHeap> queryHeap_;//GPUが計測結果を記録するための領域
		Microsoft::WRL::ComPtr<ID3D12Resource> queryResultBuffer_;//CPUが計測結果を読み取るための領域
		ID3D12GraphicsCommandList* commandList_ = nullptr;
		UINT64 timestampFrequency_ = 0;
	};
}