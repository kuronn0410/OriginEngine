struct VSOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
};
//ローカル空間の法線を可視化するピクセルシェーダー
float4 main(VSOutput input) : SV_TARGET
{
    //-1~1を0~1に変換
    //(input.normal + 1)*(1 / 2);
    
    float4 color = float4(
        (input.normal.x + 1.0f) * (1.0f / 2.0f), 
        (input.normal.y + 1.0f) * (1.0f / 2.0f), 
        (input.normal.z + 1.0f) * (1.0f / 2.0f), 
        1.0f
    );
    return color;
}