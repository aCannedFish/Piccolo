// 保存延迟光照阶段恢复材质所需的逐像素数据。
struct PGBufferData
{
    // 世界空间单位法线。
    highp vec3  worldNormal;
    // 线性空间基础色。
    highp vec3  baseColor;
    // 金属度参数。
    highp float metallic;
    // 镜面反射强度参数。
    highp float specular;
    // 感知粗糙度参数。
    highp float roughness;
    // 选择光照模型的整数编号。
    highp uint  shadingModelID;
};

#define SHADINGMODELID_UNLIT 0U
#define SHADINGMODELID_DEFAULT_LIT 1U

// 把世界空间法线从 [-1, 1] 编码到纹理的 [0, 1] 范围。
highp vec3 EncodeNormal(highp vec3 N) { return N * 0.5 + 0.5; }

// 把纹理中的法线从 [0, 1] 解码回 [-1, 1]。
highp vec3 DecodeNormal(highp vec3 N) { return N * 2.0 - 1.0; }

// 返回写入 sRGB G-buffer 的基础色。
highp vec3 EncodeBaseColor(highp vec3 baseColor)
{
    // we use sRGB on the render target to give more precision to the darks
    return baseColor;
}

// 读取 sRGB G-buffer 中的基础色。
highp vec3 DecodeBaseColor(highp vec3 baseColor)
{
    // we use sRGB on the render target to give more precision to the darks
    return baseColor;
}

// 把着色模型编号压缩到八位归一化通道。
highp float EncodeShadingModelId(highp uint ShadingModelId)
{
    highp uint Value = ShadingModelId;
    return (float(Value) / float(255));
}

// 从归一化通道恢复着色模型编号。
highp uint DecodeShadingModelId(highp float InPackedChannel) { return uint(round(InPackedChannel * float(255))); }

// 把材质数据分别写入三个 G-buffer 附件。
void EncodeGBufferData(PGBufferData   InGBuffer,
                       out highp vec4 OutGBufferA,
                       out highp vec4 OutGBufferB,
                       out highp vec4 OutGBufferC)
{
    OutGBufferA.rgb = EncodeNormal(InGBuffer.worldNormal);

    OutGBufferB.r = InGBuffer.metallic;
    OutGBufferB.g = InGBuffer.specular;
    OutGBufferB.b = InGBuffer.roughness;
    OutGBufferB.a = EncodeShadingModelId(InGBuffer.shadingModelID);

    OutGBufferC.rgb = EncodeBaseColor(InGBuffer.baseColor);
}

// 从三个 G-buffer 附件恢复材质数据。
void DecodeGBufferData(out PGBufferData OutGBuffer, highp vec4 InGBufferA, highp vec4 InGBufferB, highp vec4 InGBufferC)
{
    OutGBuffer.worldNormal = DecodeNormal(InGBufferA.xyz);

    OutGBuffer.metallic       = InGBufferB.r;
    OutGBuffer.specular       = InGBufferB.g;
    OutGBuffer.roughness      = InGBufferB.b;
    OutGBuffer.shadingModelID = DecodeShadingModelId(InGBufferB.a);

    OutGBuffer.baseColor = DecodeBaseColor(InGBufferC.rgb);
}
