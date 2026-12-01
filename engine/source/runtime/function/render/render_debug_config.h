namespace Piccolo
{
    /// 保存渲染配置所需的配置与运行数据。
    class RenderDebugConfig
    {
    public:
        /// 封装 Animation 类型相关的数据和操作。
        struct Animation
        {
            /// 标记骨架是否启用。
            bool show_skeleton = false;
            /// 标记名称是否启用。
            bool show_bone_name = false;
        };
        /// 封装 Camera 类型相关的数据和操作。
        struct Camera
        {
            /// 标记显示开关运行时是否启用。
            bool show_runtime_info = false;
        };
        /// 封装 GameObject 类型相关的数据和操作。
        struct GameObject
        {
            /// 标记包围盒包围盒是否启用。
            bool show_bounding_box = false;
        };

        /// 保存动画。
        Animation animation;
        /// 保存相机。
        Camera camera;
        /// 保存对象。
        GameObject gameObject;
    };
}