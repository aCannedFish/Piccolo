#version 310 es

layout(early_fragment_tests) in;

layout(location = 0) out highp float out_depth;

// 完成方向光阴影深度 Pass；深度由固定功能管线写入。
void main()
{
    out_depth = gl_FragCoord.z;
}