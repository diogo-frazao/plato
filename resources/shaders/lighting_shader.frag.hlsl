Texture2D u_texture : register(t0, space2);
SamplerState u_sampler : register(s0, space2);

cbuffer CharacterLightUB : register(b0, space3)
{
    float4 lightColor;
    
    float2 lightTopCenterPositionInScreenSpace;
    float lightRadiusInScreenSpace;
    float renderScale;
    
    uint isCharacterFlippedHorizontally;
    float lightIntensity;
    float2 padding;
};

struct PSInput
{
    float4 v_pos : SV_Position;
    float4 v_color : COLOR0;
    float2 v_uv : TEXCOORD0;
};

struct PSOutput
{
    float4 o_color : SV_Target0;
};

// 1 if solid, 0 if transparent or outside texture bounds
float isPixelSolidAt(float2 uv)
{
    if (uv.x < 0.0f || uv.x > 1.0f || uv.y < 0.0f || uv.y > 1.0f)
    {
        return 0.0f;
    }
    
    return u_texture.SampleLevel(u_sampler, uv, 0).a >= 0.5f ? 1.0f : 0.0f;
}

PSOutput main(PSInput input)
{
    PSOutput output;
    float4 pixel = u_texture.SampleLevel(u_sampler, input.v_uv, 0) * input.v_color;

    if (pixel.a < 0.5f)
    {
        output.o_color = float4(0.0f, 0.0f, 0.0f, 0.0f);
        return output;
    }

    uint textureWidth = 0;
    uint textureHeight = 0;
    u_texture.GetDimensions(textureWidth, textureHeight);
    float2 texelSize = float2(1.f / textureWidth, 1.f / textureHeight);

    // Sample all 8 surrounding neighbors (1 = solid, 0 = empty)
    float topLeft = isPixelSolidAt(input.v_uv + float2(-texelSize.x, -texelSize.y));
    float top = isPixelSolidAt(input.v_uv + float2(0.f, -texelSize.y));
    float topRight = isPixelSolidAt(input.v_uv + float2(texelSize.x, -texelSize.y));
    float left = isPixelSolidAt(input.v_uv + float2(-texelSize.x, 0.f));
    float right = isPixelSolidAt(input.v_uv + float2(texelSize.x, 0.f));
    float bottomLeft = isPixelSolidAt(input.v_uv + float2(-texelSize.x, texelSize.y));
    float bottom = isPixelSolidAt(input.v_uv + float2(0.f, texelSize.y));
    float bottomRight = isPixelSolidAt(input.v_uv + float2(texelSize.x, texelSize.y));

    float2 pixelScreenPosOriginalScale = floor(input.v_pos.xy / renderScale) + 0.5f;
    float2 pixelToLight = lightTopCenterPositionInScreenSpace - pixelScreenPosOriginalScale;
    float distanceToLight = length(pixelToLight);

    bool isEdgePixel = (top + right + bottom + left) < 4.0f;
    if (isEdgePixel && (distanceToLight < lightRadiusInScreenSpace) && (distanceToLight > 0.001f))
    {
        float2 pixelNormal;
        pixelNormal.x = (topLeft + 2.0f * left + bottomLeft) - (topRight + 2.0f * right + bottomRight);
        pixelNormal.y = (topLeft + 2.0f * top + topRight) - (bottomLeft + 2.0f * bottom + bottomRight);

        if (isCharacterFlippedHorizontally != 0)
        {
            pixelNormal.x = -pixelNormal.x;
        }

        float dotFromPixelNormalToLight = 1.0f;
        float normalLen = length(pixelNormal);
        if (normalLen > 0.0001f)
        {
            // Normalize normal
            pixelNormal /= normalLen;
            float2 pixelToLightDirection = pixelToLight / distanceToLight;
            dotFromPixelNormalToLight = saturate(dot(pixelNormal, pixelToLightDirection) * 0.7f + 0.3f);
        }

        float attenuation = 1.0f - (distanceToLight / lightRadiusInScreenSpace);
        float intensityFactor = attenuation * dotFromPixelNormalToLight * lightIntensity;
        pixel.rgb = lerp(pixel.rgb, float3(lightColor.r, lightColor.g, lightColor.b), intensityFactor);
    }

    output.o_color = pixel;
    return output;
}
