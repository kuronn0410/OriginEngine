struct VSOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
};
Texture2D texture0 : register(t0);
SamplerState sampler0 : register(s0);
//ローカル空間の法線を可視化するピクセルシェーダー
float4 main(VSOutput input) : SV_TARGET
{
    //光の方向を設定する
    float3 lightDirection = normalize(float3(1.0f, -1.0f, 0.0f));
    //ラスタライザーによる補間が行われるため、法線ベクトルは正規化されていない可能性があるので正規化する
    float3 normal = normalize(input.normal);
    //光の進行方向を反転させて内積を計算
    
    float dotProduct = dot(normal, -lightDirection);
    // 負の値を0に制限
    float finalDotProduct = max(0.0f, dotProduct);
    //テクスチャをサンプリングして色を取得する
    float4 sampledColor = texture0.Sample(sampler0, input.uv);
    //取得した色にライティングの影響を反映させる
    float4 color = float4(
        sampledColor.r*finalDotProduct,
        sampledColor.g*finalDotProduct,
        sampledColor.b*finalDotProduct,
        1.0f
    );
    return color;
}