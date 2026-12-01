namespace Piccolo
{
    /// 保存渲染配置所需的配置与运行数据。
    class RenderDebugConfig
    {
    public:
        /// 封装 Animation 类型相关的数据和操作。
        struct Animation
        {
            /// 记录false 数据是否成立或启用。
            bool show_skeleton = false;
            /// 记录false 数据是否成立或启用。
            bool show_bone_name = false;
        };
        /// 封装 Camera 类型相关的数据和操作。
        struct Camera
        {
            /// 记录false 数据是否成立或启用。
            bool show_runtime_info = false;
        };
        /// 封装 GameObject 类型相关的数据和操作。
        struct GameObject
        {
            /// 记录false 数据是否成立或启用。
            bool show_bounding_box = false;
        };

        /// 保存当前对象使用的动画。
        Animation animation;
        /// 保存当前对象使用的相机。
        Camera camera;
        /// 保存当前对象使用的对象。
        GameObject gameObject;
    };
}