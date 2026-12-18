#include "Include/Renderer/Render/GraphicsPipeline.h"
namespace Origin
{
	bool GraphicsPipeline::Initialize(
		ID3D12Device& device,
		IDxcBlob& vertexShader,
		IDxcBlob& pixelShader)
	{
		if (!CreateRootSignature(device))
		{
			return false;
		}
		if (!CreatePipelineState(device, vertexShader, pixelShader))
		{
			return false;
		}
		return true;	
	}

	//どのようなリソースを使うか
	bool GraphicsPipeline::CreateRootSignature(ID3D12Device& device)
	{
		// ルートシグネチャの作成ロジック
        D3D12_DESCRIPTOR_RANGE range{};
        range.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
        range.NumDescriptors = 1;
        range.BaseShaderRegister = 0; // t0
        range.RegisterSpace = 0;
        range.OffsetInDescriptorsFromTableStart =
            D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;
        D3D12_ROOT_DESCRIPTOR_TABLE table{};
        table.NumDescriptorRanges = 1;
        table.pDescriptorRanges = &range;

        D3D12_ROOT_PARAMETER rootParameters[2] = {};
        rootParameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
        rootParameters[0].Descriptor.ShaderRegister = 0;
        rootParameters[0].Descriptor.RegisterSpace = 0;
        rootParameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;

        rootParameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
        rootParameters[1].DescriptorTable = table;
        rootParameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

        D3D12_STATIC_SAMPLER_DESC samplerDesc{};
        samplerDesc.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;//ぼかし
        samplerDesc.AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
        samplerDesc.AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
        samplerDesc.AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
        samplerDesc.MipLODBias = 0.0f;
        samplerDesc.MaxAnisotropy = 1;
        samplerDesc.ComparisonFunc = D3D12_COMPARISON_FUNC_ALWAYS;
        samplerDesc.BorderColor = D3D12_STATIC_BORDER_COLOR_TRANSPARENT_BLACK;
        samplerDesc.MinLOD = 0.0f;
        samplerDesc.MaxLOD = D3D12_FLOAT32_MAX;
        samplerDesc.ShaderRegister = 0; // s0
        samplerDesc.RegisterSpace = 0;
        samplerDesc.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

        D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc = {};
        rootSignatureDesc.NumParameters = 2;
        rootSignatureDesc.pParameters = rootParameters;
        rootSignatureDesc.NumStaticSamplers = 1;//画像のサンプラーを使う場合はここに設定する
        rootSignatureDesc.pStaticSamplers = &samplerDesc;
        rootSignatureDesc.Flags =
            D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

        Microsoft::WRL::ComPtr<ID3DBlob> signatureBlob;
        Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;

        HRESULT hr = D3D12SerializeRootSignature(
            &rootSignatureDesc,
            D3D_ROOT_SIGNATURE_VERSION_1,
            signatureBlob.GetAddressOf(),
            errorBlob.GetAddressOf()
        );

        if (FAILED(hr))
        {
            if (errorBlob)
            {
                OutputDebugStringA(
                    static_cast<const char*>(
                        errorBlob->GetBufferPointer()
                        )
                );
            }

            return false;
        }

        hr = device.CreateRootSignature(
            0,
            signatureBlob->GetBufferPointer(),
            signatureBlob->GetBufferSize(),
            IID_PPV_ARGS(rootSignature_.GetAddressOf())
        );

        if (FAILED(hr))
        {
            return false;
        }

        return true;
	}
	bool GraphicsPipeline::CreatePipelineState(
		ID3D12Device& device,
		IDxcBlob& vertexShader,
		IDxcBlob& pixelShader
	)//どのように描画するか
	{
		// パイプラインステートの作成ロジック
         /*---D3D12_GRAPHICS_PIPELINE_STATE_DESCの設定に必要な情報の設定---*/
        D3D12_INPUT_ELEMENT_DESC inputElementDesc[3] = {};
        inputElementDesc[0].SemanticName = "POSITION";
        inputElementDesc[0].SemanticIndex = 0;
        inputElementDesc[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
        inputElementDesc[0].InputSlot = 0;
        inputElementDesc[0].AlignedByteOffset = 0;
        inputElementDesc[0].InputSlotClass =
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA;
        inputElementDesc[0].InstanceDataStepRate = 0;

        inputElementDesc[1].SemanticName = "TEXCOORD";
        inputElementDesc[1].SemanticIndex = 0;
        inputElementDesc[1].Format = DXGI_FORMAT_R32G32_FLOAT;
        inputElementDesc[1].InputSlot = 0;
        inputElementDesc[1].AlignedByteOffset = 12;
        inputElementDesc[1].InputSlotClass =
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA;
        inputElementDesc[1].InstanceDataStepRate = 0;

        inputElementDesc[2].SemanticName = "NORMAL";
        inputElementDesc[2].SemanticIndex = 0;
        inputElementDesc[2].Format = DXGI_FORMAT_R32G32B32_FLOAT;
        inputElementDesc[2].InputSlot = 0;
        inputElementDesc[2].AlignedByteOffset = 20;
        inputElementDesc[2].InputSlotClass =
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA;
        inputElementDesc[2].InstanceDataStepRate = 0;

        D3D12_BLEND_DESC blendDesc = {};
        blendDesc.AlphaToCoverageEnable = FALSE;
        blendDesc.IndependentBlendEnable = FALSE;
        blendDesc.RenderTarget[0].BlendEnable = FALSE;
        blendDesc.RenderTarget[0].RenderTargetWriteMask =
            D3D12_COLOR_WRITE_ENABLE_ALL;


        D3D12_RENDER_TARGET_BLEND_DESC& rtBlend =
            blendDesc.RenderTarget[0];

        rtBlend.BlendEnable = FALSE;
        rtBlend.LogicOpEnable = FALSE;

        rtBlend.SrcBlend = D3D12_BLEND_ONE;
        rtBlend.DestBlend = D3D12_BLEND_ZERO;
        rtBlend.BlendOp = D3D12_BLEND_OP_ADD;

        rtBlend.SrcBlendAlpha = D3D12_BLEND_ONE;
        rtBlend.DestBlendAlpha = D3D12_BLEND_ZERO;
        rtBlend.BlendOpAlpha = D3D12_BLEND_OP_ADD;

        rtBlend.LogicOp = D3D12_LOGIC_OP_NOOP;

        rtBlend.RenderTargetWriteMask =
            D3D12_COLOR_WRITE_ENABLE_ALL;

        D3D12_DEPTH_STENCIL_DESC depthStencilDesc = {};

        depthStencilDesc.DepthEnable = TRUE;
        depthStencilDesc.DepthWriteMask =
            D3D12_DEPTH_WRITE_MASK_ALL;

        depthStencilDesc.DepthFunc =
            D3D12_COMPARISON_FUNC_LESS;

        depthStencilDesc.StencilEnable = FALSE;

        /*---D3D12_GRAPHICS_PIPELINE_STATE_DESCの設定---*/
        D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};
        // ① RootSignature
        psoDesc.pRootSignature = rootSignature_.Get();
        //② VertexShader
        psoDesc.VS.pShaderBytecode = vertexShader.GetBufferPointer();
        psoDesc.VS.BytecodeLength = vertexShader.GetBufferSize();
        //③ PixelShader
        psoDesc.PS.pShaderBytecode = pixelShader.GetBufferPointer();
        psoDesc.PS.BytecodeLength = pixelShader.GetBufferSize();
        //④ InputLayout
        psoDesc.InputLayout.pInputElementDescs = inputElementDesc;
        psoDesc.InputLayout.NumElements = _countof(inputElementDesc);
        //⑤ Rasterizer
        psoDesc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
        //psoDesc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
        psoDesc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;
        psoDesc.RasterizerState.FrontCounterClockwise = FALSE;
        psoDesc.RasterizerState.DepthClipEnable = TRUE;
        // //⑥ Blend
        psoDesc.BlendState = blendDesc;
        // // ⑦ DepthStencil
        psoDesc.DepthStencilState = depthStencilDesc;
        psoDesc.DSVFormat = DXGI_FORMAT_D32_FLOAT;
        //// ⑧ PrimitiveTopology
        psoDesc.PrimitiveTopologyType =
            D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        // ⑨ RenderTarget
        psoDesc.NumRenderTargets = 1;
        psoDesc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;
        // ⑩ Sample
        psoDesc.SampleMask = UINT_MAX;
        psoDesc.SampleDesc.Count = 1;
        psoDesc.SampleDesc.Quality = 0;

        // ⑪ PSO生成
        HRESULT hr = device.CreateGraphicsPipelineState(
            &psoDesc,
            IID_PPV_ARGS(pipelineState_.GetAddressOf())
        );

        if (FAILED(hr))
        {
            return false;
        }

        return true;
		return true;
	}
}