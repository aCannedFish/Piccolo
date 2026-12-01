// 单帧场景存储缓冲允许上传的最大点光源数量。
#define m_max_point_light_count 15
// 每个点光源双抛物面阴影需要向两个图层输出一个三角形。
#define m_max_point_light_geom_vertices 90 // 90 = 2 * 3 * m_max_point_light_count
// 一次 draw call 的实例存储上限，必须与 CPU 侧常量一致。
#define m_mesh_per_drawcall_max_instance_count 64
// 单个蒙皮 draw call 可引用的关节矩阵上限。
#define m_mesh_vertex_blending_max_joint_count 1024
#define CHAOS_LAYOUT_MAJOR row_major
layout(CHAOS_LAYOUT_MAJOR) buffer;
layout(CHAOS_LAYOUT_MAJOR) uniform;
