// 保存一个网格实例的蒙皮开关和模型矩阵，布局与 CPU 侧存储缓冲一致。
struct VulkanMeshInstance
{
    // 大于零时，顶点阶段读取关节矩阵执行蒙皮。
    highp float enable_vertex_blending;
    // 对齐到 vec4 边界的填充分量。
    highp float _padding_enable_vertex_blending_1;
    // 对齐到 vec4 边界的填充分量。
    highp float _padding_enable_vertex_blending_2;
    // 对齐到 vec4 边界的填充分量。
    highp float _padding_enable_vertex_blending_3;
    // 从对象空间转换到世界空间的模型矩阵。
    highp mat4  model_matrix;
};

// 保存单个顶点最多四个关节索引及归一化权重。
struct VulkanMeshVertexJointBinding
{
    // 关节矩阵数组索引。
    highp ivec4 indices;
    // 各关节对顶点变换的贡献权重。
    highp vec4  weights;
};
