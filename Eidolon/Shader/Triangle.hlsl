/**
 * @file Shader/Triangle.hlsl
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-11-24
 */

struct VertexOutput
{
    float4 position : SV_POSITION;
    float4 color : COLOR0;
};

VertexOutput VertexMain(uint vertexId : SV_VertexID)
{
	static const float2 positions[3] = {
		float2(0.0f, 0.5f),
		float2(0.5f, -0.5f),
		float2(-0.5f, -0.5f)
	};
    VertexOutput output;
    output.position = float4(positions[vertexId], 0.0f, 1.0f);
    output.color = float4(0.3f, 0.5f, 0.8f, 1.0f);
    return output;
}

float PixelMain(VertexOutput input) : SV_TARGET
{
    return input.color;
}