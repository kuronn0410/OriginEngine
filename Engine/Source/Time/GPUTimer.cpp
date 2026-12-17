#include "Include/Time/GPUTimer.h"
namespace Origin
{
	bool GPUTimer::Initialize(
		ID3D12Device* device,
		ID3D12GraphicsCommandList* commandList,
		ID3D12CommandQueue* commandQueue
	)
	{
		/*========QueryHeapの生成========*/
		// 引数の有効性を確認
		if (!device || !commandList || !commandQueue)
		{
			return false;
		}

		// CommandListを保持
		commandList_ = commandList;

		// QueryHeapの設定
		D3D12_QUERY_HEAP_DESC desc{};
		desc.Type = D3D12_QUERY_HEAP_TYPE_TIMESTAMP;
		desc.Count = 2;
		desc.NodeMask = 0;//単一GPUの場合は0
		//D3D12_QUERY_HEAP_TYPE Type;
		//UINT Count;
		//UINT NodeMask;

		// QueryHeapの生成
		HRESULT hr = device->CreateQueryHeap(
			&desc,
			IID_PPV_ARGS(queryHeap_.GetAddressOf())
		);

		// 生成結果の確認
		if (FAILED(hr))
		{
			return false;
		}

		/*========QueryResultBufferの生成========*/
		D3D12_RESOURCE_DESC bufferDesc{};
		bufferDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		bufferDesc.Alignment = 0;
		bufferDesc.Width = 2 * sizeof(UINT64);
		bufferDesc.Height = 1;
		bufferDesc.DepthOrArraySize = 1;
		bufferDesc.MipLevels = 1;
		bufferDesc.Format = DXGI_FORMAT_UNKNOWN;
		bufferDesc.SampleDesc.Count = 1;
		bufferDesc.SampleDesc.Quality = 0;
		bufferDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		bufferDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

		D3D12_HEAP_PROPERTIES heapProperties{};
		heapProperties.Type = D3D12_HEAP_TYPE_READBACK;
		heapProperties.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
		heapProperties.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
		heapProperties.CreationNodeMask = 1;
		heapProperties.VisibleNodeMask = 1;
		// QueryResultBufferの生成
		hr = device->CreateCommittedResource(
			&heapProperties,
			D3D12_HEAP_FLAG_NONE,
			&bufferDesc,
			D3D12_RESOURCE_STATE_COPY_DEST,
			nullptr,
			IID_PPV_ARGS(queryResultBuffer_.GetAddressOf())
		);
		if (FAILED(hr))
		{
			return false;
		}
		/*========TimestampFrequencyの取得========*/
		hr = commandQueue->GetTimestampFrequency(&timestampFrequency_);
		if (FAILED(hr))
		{
			return false;
		}
		return true;
	}
	void GPUTimer::Start()
	{
		commandList_->EndQuery(
			queryHeap_.Get(),
			D3D12_QUERY_TYPE_TIMESTAMP,
			0
		);

	}
	void GPUTimer::Stop()
	{
		commandList_->EndQuery(
			queryHeap_.Get(),
			D3D12_QUERY_TYPE_TIMESTAMP,
			1
		);
	}
	void GPUTimer::Resolve()
	{
		commandList_->ResolveQueryData(
			// 転送元
			queryHeap_.Get(),
			// クエリの種類
			D3D12_QUERY_TYPE_TIMESTAMP,
			// 開始Index
			0,
			// クエリの個数
			2,
			// 転送先
			queryResultBuffer_.Get(),
			// 書き込み開始位置
			0
		);
	}
	float GPUTimer::GetElapsedMs() const
	{
		// TimestampFrequencyが0でないことを確認
		if (timestampFrequency_ == 0) 
		{
			return 0.0f;
		}
		// 読み取り範囲の設定
		D3D12_RANGE readRange{};
		readRange.Begin = 0;
		readRange.End = 2 * sizeof(UINT64);	

		// データの読み取り先となるポインター
		void* mappedData = nullptr;

		// Map()でポインターを取得
		HRESULT hr = queryResultBuffer_->Map(
			0,
			&readRange,
			&mappedData
		);
		// HRESULTの確認
		if (FAILED(hr))
		{
			return 0.0f;
		}

		// UINT64型のポインターに変換
		UINT64* timestampData = static_cast<UINT64*>(mappedData);

		// 開始・終了Timestampの取得
		UINT64 startTimestamp = timestampData[0];
		UINT64 endTimestamp = timestampData[1];

		// Unmap()でマッピングを解除
		D3D12_RANGE writtenRange{};
		queryResultBuffer_->Unmap(0, &writtenRange);

		// 経過時間をミリ秒に変換して返す
		UINT64 elapsedTicks = endTimestamp - startTimestamp;
		float elapsedMs = static_cast<float>(elapsedTicks) / static_cast<float>(timestampFrequency_) * 1000.0f;
		return elapsedMs;
	}

}