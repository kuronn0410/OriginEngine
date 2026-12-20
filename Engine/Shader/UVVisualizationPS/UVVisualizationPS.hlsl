struct VSOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
};


//uv座標を可視化するピクセルシェーダー
float4 main(VSOutput input) : SV_TARGET
{
    //uv座標をRGBAの4チャンネルで表現する
    //uv.xをRチャンネル、uv.yをGチャンネル
    float4 color = float4(input.uv.x, input.uv.y, 0.0f, 1.0f);
	return color;
}