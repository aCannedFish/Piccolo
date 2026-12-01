#!/usr/bin/env python3
"""为 Piccolo 第一方 C++ 源码补充基础中文接口注释，并报告未覆盖的声明。"""

from __future__ import annotations

import argparse
from pathlib import Path
import re


CONTROL_WORDS = {"if", "for", "while", "switch", "catch", "return", "sizeof", "alignof", "decltype", "assert"}
DECLARATION_PREFIXES = ("typedef ", "using ", "namespace ", "static_assert")


def split_words(name: str) -> list[str]:
    """拆分 snake_case 与 CamelCase 标识符，供注释生成使用。"""
    name = re.sub(r"^(m_|s_|k_)", "", name)
    name = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", name)
    return [word.lower() for word in name.strip("_").split("_") if word]


NOUNS = {
    "accessor": "访问器",
    "affine": "仿射变换",
    "angle": "角度",
    "array": "数组",
    "axis": "坐标轴",
    "animation": "动画",
    "asset": "资产",
    "attachment": "附件",
    "buffer": "缓冲区",
    "bounding": "包围盒",
    "camera": "相机",
    "center": "中心点",
    "clip": "片段",
    "command": "命令",
    "compute": "计算管线",
    "component": "组件",
    "config": "配置",
    "context": "上下文",
    "corner": "边界角点",
    "controller": "控制器",
    "descriptor": "描述符",
    "degree": "角度值",
    "degrees": "角度值",
    "determinant": "行列式",
    "direction": "方向",
    "distribution": "随机分布",
    "engine": "引擎",
    "extent": "范围",
    "device": "设备",
    "editor": "编辑器",
    "entity": "渲染实体",
    "event": "事件",
    "fence": "栅栏",
    "field": "字段",
    "file": "文件",
    "frame": "帧",
    "framebuffer": "帧缓冲",
    "functions": "函数表",
    "global": "全局",
    "image": "图像",
    "index": "索引",
    "instance": "实例",
    "input": "输入",
    "layout": "布局",
    "half": "半尺寸",
    "list": "列表",
    "level": "关卡",
    "light": "光源",
    "manager": "管理器",
    "map": "映射表",
    "material": "材质",
    "memory": "内存",
    "meta": "元数据",
    "method": "方法",
    "mesh": "网格",
    "node": "节点",
    "normal": "法线",
    "owner": "所属类型",
    "object": "对象",
    "particle": "粒子",
    "pass": "渲染 Pass",
    "physics": "物理",
    "pipeline": "管线",
    "present": "呈现模式",
    "position": "位置",
    "projection": "投影",
    "radian": "弧度值",
    "radians": "弧度值",
    "rad": "弧度值",
    "deg": "角度值",
    "render": "渲染",
    "resource": "资源",
    "result": "结果",
    "rotation": "旋转",
    "scene": "场景",
    "shader": "着色器",
    "shadow": "阴影",
    "skeleton": "骨架",
    "state": "状态",
    "string": "字符串",
    "swapchain": "交换链",
    "swap": "交换缓冲",
    "system": "系统",
    "texture": "纹理",
    "transform": "变换",
    "type": "类型",
    "ui": "界面",
    "unit": "单位值",
    "units": "单位值",
    "value": "数值",
    "vertex": "顶点",
    "viewport": "视口",
    "window": "窗口",
    "world": "世界",
}

# 渲染、工具链和资源结构中常见的字段词汇。集中维护这些名称，可让自动覆盖
# 生成的字段说明保留具体语义，避免只重复 C++ 标识符。
NOUNS.update({
    "acceleration": "加速度", "access": "访问标志", "address": "寻址模式",
    "alive": "存活粒子", "alpha": "透明度", "allocator": "分配器",
    "api": "API 版本", "application": "应用信息", "argument": "参数",
    "aspect": "宽高比", "attribute": "顶点属性", "binding": "绑定",
    "blend": "混合", "body": "刚体", "bones": "骨骼", "box": "包围盒",
    "broad": "宽相位", "capsule": "胶囊体", "cached": "缓存",
    "character": "角色", "children": "子节点", "class": "类",
    "clear": "清除参数", "code": "代码", "coherent": "一致性标志",
    "compare": "比较操作", "components": "组件", "constant": "常量",
    "count": "数量", "create": "创建参数", "cull": "剔除模式",
    "cursor": "Cursor", "data": "数据", "dead": "死亡粒子",
    "debug": "调试状态", "default": "默认值", "definition": "资源定义",
    "delta": "增量", "descriptions": "描述列表", "display": "显示名称",
    "draw": "绘制参数", "dst": "目标", "dynamic": "动态状态",
    "emit": "发射", "emitter": "发射器", "enabled": "启用状态",
    "extension": "扩展", "factor": "系数", "far": "远裁剪面",
    "family": "队列族", "features": "设备特性", "filter": "过滤模式",
    "first": "起始索引", "flags": "标志位", "flight": "在途帧",
    "folder": "目录", "format": "格式", "fov": "视场角", "fps": "帧率",
    "fragment": "片元阶段", "frames": "帧", "func": "函数表",
    "geometry": "几何形状", "gobject": "游戏对象", "gravity": "重力",
    "graphics": "图形队列", "guid": "全局 ID", "handle": "原生句柄",
    "height": "高度", "horizontal": "水平运动", "id": "ID",
    "indices": "索引", "initial": "初始状态", "intensity": "强度",
    "inverse": "逆变换", "job": "任务", "joint": "关节", "jump": "跳跃",
    "kind": "类型枚举", "label": "标签", "last": "上一值", "layer": "图层",
    "left": "左方向", "levels": "层级数", "life": "生命周期", "line": "行号",
    "linear": "线性采样器", "load": "加载操作", "logic": "逻辑侧数据",
    "locomotion": "移动动画", "lod": "LOD", "mask": "掩码", "matrices": "矩阵",
    "max": "最大值", "metallic": "金属度", "min": "最小值", "mip": "mip 层级",
    "mipmap": "mipmap", "mode": "模式", "model": "模型矩阵", "move": "移动",
    "mutex": "互斥量", "name": "名称", "near": "近裁剪面",
    "nearest": "最近点采样器", "next": "下一个值", "nodes": "节点",
    "number": "数量", "occlusion": "环境遮蔽", "offset": "偏移",
    "op": "操作类型", "orientation": "朝向", "output": "输出",
    "padding": "对齐填充", "parent": "父节点", "patch": "曲面细分 patch",
    "pers": "透视投影", "pitch": "俯仰角", "plane": "平面", "pool": "资源池",
    "pos": "位置", "precision": "精度", "priorities": "优先级",
    "property": "属性", "push": "push constant", "qualified": "完整限定名",
    "queue": "队列", "radius": "半径", "range": "范围", "ratio": "比例",
    "residency": "驻留状态", "resources": "资源", "root": "根目录",
    "roughness": "粗糙度", "rt": "渲染目标", "sample": "采样",
    "sampler": "采样器", "samples": "采样数", "schema": "Schema",
    "scissor": "裁剪矩形", "selected": "选中项", "semaphore": "信号量",
    "semaphores": "信号量", "shape": "碰撞形状", "sharing": "共享模式",
    "signal": "信号", "sparse": "稀疏资源", "speed": "速度",
    "sprint": "冲刺", "stage": "管线阶段", "start": "起始位置",
    "stencil": "模板测试", "step": "步长", "store": "存储操作",
    "strength": "强度", "subpass": "subpass", "subresource": "子资源",
    "surface": "表面", "text": "文本", "texcoord": "纹理坐标",
    "texel": "纹素", "time": "时间", "timestamp": "时间戳",
    "tiling": "图像排布", "total": "总数", "tpose": "T Pose",
    "triangle": "三角形", "uniform": "uniform 数据", "usage": "用途标志",
    "velocity": "速度", "version": "版本", "vertical": "竖直运动",
    "view": "图像视图", "viewports": "视口", "vk": "Vulkan 对象",
    "vulkan": "Vulkan 对象", "wait": "等待条件", "weight": "权重",
    "width": "宽度", "write": "写入标志", "yaw": "偏航角",
})

NOUNS.update({
    "allocation": "内存分配", "base": "基础色", "bind": "蒙皮绑定",
    "boxes": "包围盒", "capsules": "胶囊体", "capabilities": "表面能力",
    "char": "字符字段", "color": "颜色", "content": "文本内容",
    "depth": "深度", "desired": "期望值", "displacement": "位移",
    "formats": "表面格式", "framebuffers": "帧缓冲", "frequency": "更新频率",
    "inherited": "继承查询", "layers": "图层数", "limits": "设备限制",
    "lines": "线段", "location": "属性位置", "module": "着色器模块",
    "quads": "四边形", "rect": "矩形", "reference": "引用索引",
    "renderer": "调试渲染器", "rotate": "旋转", "size": "尺寸",
    "spheres": "球体", "stride": "步长", "topology": "图元拓扑", "matrix": "矩阵",
    "cylinders": "圆柱体", "r": "红色分量", "g": "绿色分量", "b": "蓝色分量",
    "front": "正面", "primitive": "图元", "restart": "重启", "enable": "开关",
    "rasterizer": "光栅化", "discard": "丢弃", "face": "绕序",
    "anisotropy": "各向异性过滤", "unnormalized": "非归一化", "coordinates": "坐标",
    "ubo": "uniform 缓冲", "vel": "速度", "views": "图像视图",
})

NOUNS.update({
    "a": "A 分量", "acc": "加速度", "airborne": "腾空状态", "alias": "别名",
    "alignment": "内存对齐", "attachments": "附件", "average": "平均值",
    "back": "后向量", "bindings": "绑定", "bounds": "边界", "ceiling": "触顶状态",
    "classes": "类列表", "cn": "中文名", "collision": "碰撞", "const": "常量标记",
    "convert": "动画骨骼映射", "coordinate": "坐标", "derived": "派生变换",
    "dirty": "脏标记", "dist": "概率分布", "double": "双面标记", "duration": "帧时长",
    "errors": "错误输出开关", "flat": "扁平骨架标记", "flux": "光通量",
    "font": "字体", "forward": "前方向", "frustum": "视锥", "fullscreen": "全屏标记",
    "fxaa": "FXAA 开关", "gobjects": "游戏对象表", "grounded": "接地状态",
    "headfiles": "头文件", "hit": "命中", "images": "图像", "include": "include 列表",
    "index0": "第一关节索引", "index1": "第二关节索引", "index2": "第三关节索引",
    "index3": "第四关节索引", "integration": "积分", "int": "整数字段",
    "inv": "逆矩阵", "irradiance": "辐照度", "is": "状态", "keys": "关键帧",
    "landed": "落地事件", "large": "大范围支持", "layouts": "布局", "lights": "光源列表",
    "loaded": "加载状态", "lua": "Lua", "mem": "设备内存", "meshes": "网格",
    "motion": "运动状态", "moving": "移动状态", "multisample": "多重采样",
    "namespace": "命名空间", "normals": "法线", "nx": "法线 X 分量", "ny": "法线 Y 分量",
    "nz": "法线 Z 分量", "objects": "对象列表", "p": "指针", "parameter": "相机参数",
    "pixels": "像素数据", "points": "点", "pose": "姿态", "positions": "位置",
    "properties": "属性表", "px": "位置 X 分量", "py": "位置 Y 分量", "pz": "位置 Z 分量",
    "quit": "退出状态", "raw": "原始网格", "readback": "GPU 回读缓冲", "res": "资源",
    "rhi": "RHI 后端", "rigidbody": "刚体", "rotation": "旋转", "runtime": "运行时",
    "scale": "缩放", "scenes": "物理场景", "scissors": "裁剪矩形", "set": "集合",
    "shapes": "碰撞形状", "show": "显示开关", "sided": "面剔除", "src": "源资源",
    "stages": "管线阶段", "strict": "严格模式", "sub": "子资源", "tangent": "切线",
    "tangents": "切线", "target": "观察目标", "texts": "文本", "title": "窗口标题",
    "transforms": "变换矩阵", "triangles": "三角形", "tx": "切线 X 分量",
    "ty": "切线 Y 分量", "tz": "切线 Z 分量", "u": "纹理 U 坐标", "up": "上方向",
    "uvs": "纹理坐标", "v": "纹理 V 坐标", "validation": "验证层", "variable": "可变采样率",
    "vector": "向量", "views": "图像视图", "vignette": "暗角参数", "weight0": "第一关节权重",
    "weight1": "第二关节权重", "weight2": "第三关节权重", "weight3": "第四关节权重",
    "weights": "权重", "wide": "宽线支持", "x": "X 分量", "y": "Y 分量", "z": "Z 分量",
    "znear": "近裁剪面", "zfar": "远裁剪面", "fovy": "垂直视场角",
})


def subject(name: str) -> str:
    """把标识符转换为简短中文对象名，无法翻译的部分保留原标识符。"""
    words = split_words(name)
    translated = [NOUNS[word] for word in words if word in NOUNS]
    return "".join(translated) if translated else f"{name} 数据"


def function_summary(name: str) -> str:
    """根据函数命名约定生成接口级功能说明。"""
    plain = name.split("::")[-1]
    if plain.startswith("operator"):
        return "执行该类型定义的运算，并返回运算结果。"
    class_name = name.split("::")[-2] if "::" in name else ""
    if class_name and plain in (class_name, f"~{class_name}"):
        return f"{'释放' if plain.startswith('~') else '构造'} {class_name} 实例所需的状态。"
    words = split_words(plain.lstrip("~"))
    if not words:
        return "执行该函数对应的处理流程。"
    first = words[0]
    object_name = subject("_".join(words[1:])) if len(words) > 1 else "当前对象"
    actions = {
        "add": "添加",
        "allocate": "分配",
        "alloc": "分配",
        "apply": "应用",
        "begin": "开始处理",
        "bind": "绑定",
        "build": "构建",
        "calculate": "计算",
        "cache": "缓存",
        "check": "检查",
        "clear": "清理",
        "copy": "复制",
        "choose": "选择",
        "cmd": "向命令缓冲记录",
        "compute": "计算",
        "convert": "转换",
        "create": "创建",
        "delete": "删除",
        "destroy": "销毁",
        "draw": "绘制",
        "end": "结束处理",
        "find": "查找",
        "finish": "完成",
        "flush": "刷新",
        "format": "格式化",
        "free": "释放",
        "from": "根据输入设置",
        "generate": "生成",
        "get": "返回",
        "has": "检查是否存在",
        "initialize": "初始化",
        "invoke": "调用",
        "is": "检查",
        "load": "加载",
        "join": "连接",
        "look": "设置观察",
        "make": "生成",
        "move": "移动",
        "new": "创建",
        "on": "处理",
        "output": "输出",
        "parse": "解析",
        "prepare": "准备",
        "populate": "填充",
        "poll": "轮询",
        "pop": "弹出",
        "post": "完成后处理",
        "pre": "执行前置处理",
        "process": "处理",
        "push": "压入",
        "query": "查询",
        "queue": "提交到队列",
        "read": "读取",
        "recreate": "重新创建",
        "register": "注册",
        "remove": "移除",
        "reset": "重置",
        "replace": "替换",
        "rotate": "旋转",
        "save": "保存",
        "sample": "采样",
        "set": "设置",
        "setup": "配置",
        "shutdown": "关闭",
        "simulate": "模拟",
        "show": "显示",
        "should": "检查是否需要",
        "solve": "求解",
        "split": "拆分",
        "start": "启动",
        "stop": "停止",
        "submit": "提交",
        "swap": "交换",
        "to": "转换",
        "toggle": "切换",
        "transition": "转换",
        "trim": "移除",
        "tick": "更新",
        "try": "尝试处理",
        "unload": "卸载",
        "unregister": "注销",
        "update": "更新",
        "upload": "上传",
        "visit": "遍历",
        "wait": "等待",
        "value": "返回",
        "extract": "提取",
        "merge": "合并",
        "concatenate": "拼接",
        "write": "写入",
    }
    exact = {
        "postLoadResource": "资源反序列化后连接父对象，并创建组件运行时依赖。",
        "postInitialize": "依赖 Pass 初始化完成后，补充需要延后绑定的资源。",
        "main": "解析启动参数并执行该可执行程序的主流程。",
        "run": "进入主循环，持续更新逻辑和渲染，直到收到退出请求。",
        "logicalTick": "更新当前世界、关卡和输入系统的逻辑状态。",
        "rendererTick": "提交本帧渲染系统更新和 GPU 命令。",
        "forwardRender": "使用前向路径记录并提交当前帧渲染命令。",
        "deferredRender": "使用延迟路径记录并提交当前帧渲染命令。",
        "ptr": "返回底层连续数据的首地址，供数学运算或图形接口直接访问。",
        "length": "计算并返回向量或四元数的长度。",
        "squaredLength": "计算并返回长度平方，避免不必要的开方运算。",
        "normalise": "将当前值归一化为单位长度。",
        "inverse": "计算并返回当前变换或数值的逆。",
        "dot": "计算并返回两个值的点积。",
        "crossProduct": "计算并返回两个向量的叉积。",
        "isNaN": "检查各分量是否包含非数值结果。",
        "isZeroLength": "检查向量长度是否接近零。",
        "distance": "计算并返回两点之间的距离。",
        "squaredDistance": "计算并返回两点距离的平方。",
        "dotProduct": "计算并返回两个向量的点积。",
        "angleBetween": "计算并返回两个向量之间的夹角。",
        "normalisedCopy": "返回当前值的归一化副本，并保持原值不变。",
        "reflect": "计算向量关于给定法线的反射方向。",
        "project": "计算向量在给定方向上的投影。",
        "lerp": "按给定比例在线性空间内插值。",
        "clamp": "把输入值限制在给定的最小值和最大值之间。",
        "transpose": "计算并返回当前矩阵的转置矩阵。",
        "determinant": "计算并返回当前矩阵的行列式。",
        "decomposition": "把矩阵分解为平移、缩放和旋转。",
        "decompositionWithoutScale": "把矩阵分解为平移和旋转，并忽略缩放。",
        "inverseAffine": "计算并返回仿射矩阵的逆矩阵。",
        "transformAffine": "使用当前仿射矩阵变换输入向量。",
        "seed": "设置随机数引擎的种子。",
        "generator": "返回当前随机数生成器。",
        "xAxis": "计算并返回旋转后的局部 X 轴方向。",
        "yAxis": "计算并返回旋转后的局部 Y 轴方向。",
        "zAxis": "计算并返回旋转后的局部 Z 轴方向。",
        "sLerp": "沿四元数球面按给定比例插值，并可选择最短旋转路径。",
        "nLerp": "对四元数做归一化线性插值，并可选择最短旋转路径。",
        "conjugate": "计算并返回当前四元数的共轭。",
        "getRoll": "计算并返回当前旋转的滚转角。",
        "getPitch": "计算并返回当前旋转的俯仰角。",
        "getYaw": "计算并返回当前旋转的偏航角。",
        "absoluteCopy": "返回各分量绝对值组成的新向量。",
        "midPoint": "计算并返回两个向量的中点。",
        "perpendicular": "计算并返回与当前二维向量垂直的向量。",
        "adjoint": "计算并返回当前矩阵的伴随矩阵。",
        "transformCoord": "使用当前矩阵变换坐标，并完成齐次除法。",
        "hash_combine": "把一个值的哈希结果混入现有种子。",
        "fatalCallback": "格式化致命错误信息并抛出异常，中止当前流程。",
        "lexically_relative": "按词法规则计算目标路径相对基础路径的结果。",
        "log": "按指定级别格式化并输出日志；fatal 级别会继续抛出异常。",
        "metaRegister": "调用生成代码，把全部反射类型注册到运行时表中。",
        "metaUnregister": "清空运行时反射注册表。",
        "getFiles": "递归枚举目录中的普通文件并返回路径列表。",
        "getRelativePath": "计算文件相对指定目录的路径。",
        "getPathSegments": "把路径按目录层级拆分为字符串列表。",
        "getFileExtensions": "返回文件的目录、主文件名和扩展名。",
        "getFilePureName": "返回不含目录和扩展名的文件名。",
        "realEqual": "按给定容差比较两个浮点数是否近似相等。",
        "degreesToRadians": "把角度制数值转换为弧度。",
        "radiansToDegrees": "把弧度数值转换为角度制。",
        "angleUnitsToRadians": "把当前角度单位转换为弧度。",
        "radiansToAngleUnits": "把弧度转换为当前角度单位。",
        "angleUnitsToDegrees": "把当前角度单位转换为角度制。",
        "degreesToAngleUnits": "把角度制转换为当前角度单位。",
        "abs": "返回输入值的绝对值。",
        "sqr": "返回输入值的平方。",
        "sqrt": "计算并返回输入值的平方根。",
        "invSqrt": "计算并返回输入值平方根的倒数。",
        "sin": "计算并返回输入角度的正弦值。",
        "cos": "计算并返回输入角度的余弦值。",
        "tan": "计算并返回输入角度的正切值。",
        "acos": "计算并返回反余弦角度，并限制输入避免浮点越界。",
        "asin": "计算并返回反正弦角度，并限制输入避免浮点越界。",
        "atan": "计算并返回输入值的反正切角度。",
        "getMaxElement": "返回向量各分量中的最大值。",
        "getMinElement": "返回向量各分量中的最小值。",
        "getColumn": "返回矩阵指定列组成的向量。",
        "setColumn": "把输入向量写入矩阵的指定列。",
        "mirrorMatrix": "构造并返回关于给定平面的镜像矩阵。",
        "rotationMatrix": "构造并返回绕给定轴旋转的矩阵。",
        "getMatrix": "根据当前平移、旋转和缩放生成变换矩阵。",
        "toVector3": "把颜色的 RGB 分量转换为三维向量。",
        "distribution": "使用当前随机数引擎和分布生成一个样本。",
        "uniformDistribution": "生成指定闭区间内的均匀分布随机数。",
        "uniformUnit": "生成零到一之间的均匀随机数。",
        "uniformSymmetry": "生成负一到一之间的均匀随机数。",
        "bernoulliDistribution": "按给定成功概率生成布尔随机值。",
        "normalDistribution": "按给定均值和标准差生成正态分布随机数。",
        "next": "生成并返回下一个随机样本。",
        "getX": "返回 X 分量。",
        "getY": "返回 Y 分量。",
        "getZ": "返回 Z 分量。",
        "getW": "返回 W 分量。",
    }
    if plain in exact:
        return exact[plain]
    action = actions.get(first)
    if action:
        return f"{action}{object_name}。"
    return f"执行 {plain} 对应的处理流程。"


def type_summary(kind: str, name: str) -> str:
    """生成类、结构体和枚举的职责说明。"""
    object_name = subject(name)
    exact = {
        "Vector2": "表示二维向量，并提供常用的向量运算。",
        "Vector3": "表示三维向量，并提供长度、方向和几何运算。",
        "Vector4": "表示四维向量或齐次坐标。",
        "Quaternion": "表示三维旋转四元数，并提供旋转插值和转换操作。",
        "Matrix3x3": "表示三阶矩阵，主要用于三维旋转与线性变换。",
        "Matrix4x4": "表示四阶矩阵，用于组合三维平移、旋转、缩放和投影。",
        "Transform": "保存对象的平移、旋转和缩放，并生成对应的变换矩阵。",
        "Color": "保存线性颜色的红、绿、蓝和透明度分量。",
        "Radian": "以弧度保存角度，并提供角度制转换和算术运算。",
        "Degree": "以角度制保存角度，并提供弧度转换和算术运算。",
        "Angle": "按照 Math 当前使用的角度单位保存角度。",
        "Math": "提供标量数学函数、角度转换和投影矩阵构造方法。",
        "AxisAlignedBox": "保存轴对齐包围盒的中心与半尺寸，并计算边界角点。",
        "RandomNumberGenerator": "封装标准随机数引擎，并提供常用概率分布。",
        "DistRandomNumberGenerator": "把指定概率分布绑定到随机数引擎，生成对应类型的样本。",
        "LogSystem": "统一创建日志器，并按日志级别输出运行信息。",
        "Serializer": "在 JSON 与 C++ 对象之间执行序列化和反序列化。",
        "TypeMeta": "保存反射类型名称、字段和方法，并提供按名称访问入口。",
        "FieldAccessor": "封装反射字段的读取、写入和字段类型查询。",
        "MethodAccessor": "封装反射方法的名称和调用入口。",
        "ArrayAccessor": "封装反射数组的元素访问、修改和长度查询。",
        "ReflectionInstance": "关联一份类型元数据和对应的对象实例指针。",
        "ReflectionPtr": "保存带运行时类型名称的反射对象指针。",
        "Path": "提供资源路径的相对化和路径分段工具。",
    }
    if name in exact:
        return exact[name]
    if kind.startswith("enum"):
        return f"列出{object_name}可使用的离散取值。"
    if name.endswith("Manager"):
        return f"管理{object_name.removesuffix('管理器')}的生命周期、缓存与访问入口。"
    if name.endswith("System"):
        return f"组织{object_name.removesuffix('系统')}系统的初始化、逐帧更新与清理流程。"
    if name.endswith("Pass"):
        return f"实现{object_name}所需的资源绑定、管线配置与绘制命令。"
    if name.endswith(("Res", "Desc", "Info", "Data", "Config", "Settings")):
        return f"保存{object_name}所需的配置与运行数据。"
    return f"封装 {name} 类型相关的数据和操作。"


def member_summary(name: str, type_text: str) -> str:
    """根据成员名称与类型生成字段说明。"""
    object_name = subject(name)
    stripped = name.removeprefix("m_")
    component_names = {
        "x": "X 轴分量",
        "y": "Y 轴分量",
        "z": "Z 轴分量",
        "w": "四元数的实部分量",
    }
    if stripped in component_names:
        return f"保存{component_names[stripped]}。"
    exact = {
        "ZERO": "定义所有分量为零的常量。",
        "ZEROAFFINE": "定义零仿射矩阵常量。",
        "IDENTITY": "定义单位值常量。",
        "UNIT_X": "定义 X 轴单位向量。",
        "UNIT_Y": "定义 Y 轴单位向量。",
        "UNIT_Z": "定义 Z 轴单位向量。",
        "UNIT_SCALE": "定义各轴缩放均为一的向量。",
        "k_epsilon": "定义四元数插值判断近似重合时使用的容差。",
        "m_scale": "保存当前变换的三轴缩放。",
        "m_logger": "持有 spdlog 日志器，供各日志级别复用。",
    }
    if stripped in exact:
        return exact[stripped]
    if stripped.startswith(("is_", "has_", "enable_", "should_")) or "bool" in type_text:
        return f"记录{object_name}是否成立或启用。"
    if "shared_ptr" in type_text or "unique_ptr" in type_text or "weak_ptr" in type_text or "*" in type_text:
        return f"引用当前流程使用的{object_name}。"
    if "vector" in type_text or "array" in type_text or "map" in type_text or "set" in type_text:
        return f"保存当前流程维护的{object_name}集合。"
    return f"保存当前对象使用的{object_name}。"


def previous_has_comment(lines: list[str], index: int) -> bool:
    """检查声明前最近的有效行是否已经提供注释。"""
    cursor = index - 1
    while cursor >= 0 and not lines[cursor].strip():
        cursor -= 1
    if cursor < 0:
        return False
    text = lines[cursor].lstrip()
    return text.startswith(("//", "/*", "*", "///", "//!")) and re.search(r"[\u4e00-\u9fff]", text) is not None


def annotate_file(path: Path, check_only: bool) -> tuple[int, int]:
    """处理单个 C++ 文件，返回新增注释数与未覆盖候选数。"""
    lines = path.read_text(errors="ignore").splitlines(keepends=True)
    additions: dict[int, list[str]] = {}
    uncovered = 0
    class_scopes: list[tuple[int, str]] = []
    function_depths: list[int] = []
    brace_depth = 0
    pending_class = False
    pending_class_name = ""
    pending_function = False
    in_macro = False
    in_block_comment = False

    for index, line in enumerate(lines):
        stripped = line.strip()
        indent = line[: len(line) - len(line.lstrip())]
        if in_block_comment:
            if "*/" in stripped:
                in_block_comment = False
            continue
        if stripped.startswith("/*"):
            in_block_comment = "*/" not in stripped
            continue
        if stripped.startswith("//"):
            continue
        if in_macro:
            in_macro = line.rstrip().endswith("\\")
            continue
        if stripped.startswith("#"):
            in_macro = stripped.startswith("#define") and line.rstrip().endswith("\\")
            continue
        if not stripped:
            brace_depth += line.count("{") - line.count("}")
            continue

        type_match = re.match(r"(?:CLASS|STRUCT)\(([^,:\s)]+)|(?:class|struct|enum\s+class|enum)\s+([A-Za-z_]\w*)", stripped)
        if type_match:
            name = type_match.group(1) or type_match.group(2)
            kind = "enum" if stripped.startswith("enum") else "class"
            if not previous_has_comment(lines, index):
                additions[index] = [f"{indent}/// {type_summary(kind, name)}\n"]
                uncovered += 1
            if "{" in stripped:
                class_scopes.append((brace_depth + line.count("{"), name))
            else:
                pending_class = True
                pending_class_name = name
            brace_depth += line.count("{") - line.count("}")
            continue

        if pending_class and "{" in stripped:
            class_scopes.append((brace_depth + line.count("{"), pending_class_name))
            pending_class = False

        if pending_function:
            if line.count("{") > line.count("}"):
                function_depths.append(brace_depth + line.count("{"))
                pending_function = False
                brace_depth += line.count("{") - line.count("}")
            elif ";" in stripped:
                # 多行函数声明在分号处结束，不会进入函数体作用域。
                pending_function = False
            continue

        if stripped.startswith(("META(", "REFLECTION_")):
            brace_depth += line.count("{") - line.count("}")
            continue

        # 函数候选覆盖声明、类内实现和命名空间作用域定义。控制语句不参与。
        direct_class_scope = bool(class_scopes) and brace_depth == class_scopes[-1][0] and not function_depths
        namespace_scope = not class_scopes and not function_depths
        if "(" in stripped and (direct_class_scope or namespace_scope) and not stripped.startswith(DECLARATION_PREFIXES):
            name_match = re.search(r"([A-Za-z_~][\w:~]*|operator\s*[^\s(]+)\s*\(", stripped)
            if name_match and name_match.group(1).split("::")[-1] not in CONTROL_WORDS:
                end = stripped.rstrip()
                if "=" in stripped[: name_match.start()]:
                    brace_depth += line.count("{") - line.count("}")
                    continue
                if not previous_has_comment(lines, index):
                    qualified = name_match.group(1)
                    if "::" not in qualified and class_scopes:
                        qualified = f"{class_scopes[-1][1]}::{qualified}"
                    plain = qualified.split("::")[-1]
                    summary = (f"定义 {plain} 静态常量。" if plain.replace("_", "").isupper()
                               else function_summary(qualified))
                    additions[index] = [f"{indent}/// {summary}\n"]
                    uncovered += 1
                looks_like_function = end.endswith((";", "{", "}", "= default;", "= delete;")) or " override" in end
                if looks_like_function:
                    if line.count("{") > line.count("}"):
                        function_depths.append(brace_depth + line.count("{"))
                    brace_depth += line.count("{") - line.count("}")
                    while function_depths and brace_depth < function_depths[-1]:
                        function_depths.pop()
                    continue
                pending_function = True

        # 类体内以分号结尾的普通字段。宏、别名、函数与访问控制标签均跳过。
        if direct_class_scope and stripped.endswith(";") and "(" not in stripped and not stripped.startswith(DECLARATION_PREFIXES):
            if not stripped.startswith(("public:", "private:", "protected:", "return ", "friend ")):
                # 先移除等号或花括号初始化器，再取声明部分最后一个标识符。
                declaration = stripped[:-1].split("=", 1)[0]
                declaration = re.sub(r"\{[^{}]*\}\s*$", "", declaration)
                declaration = re.sub(r"\[[^\]]*\]\s*$", "", declaration)
                member_match = re.search(r"([A-Za-z_]\w*)\s*$", declaration)
                if member_match and not previous_has_comment(lines, index):
                    name = member_match.group(1)
                    type_text = stripped[: member_match.start(1)]
                    if re.search(r"\bx\b.*\by\b.*;", stripped):
                        components = "X、Y、Z、W" if re.search(r"\bz\b.*\bw\b", stripped) else (
                            "X、Y、Z" if re.search(r"\bz\b", stripped) else "X、Y"
                        )
                        summary = f"保存{components}分量。"
                    else:
                        summary = member_summary(name, type_text)
                    additions[index] = [f"{indent}/// {summary}\n"]
                    uncovered += 1

        brace_depth += line.count("{") - line.count("}")
        while function_depths and brace_depth < function_depths[-1]:
            function_depths.pop()
        while class_scopes and brace_depth < class_scopes[-1][0]:
            class_scopes.pop()

    if additions and not check_only:
        output: list[str] = []
        for index, line in enumerate(lines):
            output.extend(additions.get(index, []))
            output.append(line)
        path.write_text("".join(output))
    return len(additions), uncovered


def main() -> None:
    """按目录批量处理源码，供分模块提交和覆盖检查使用。"""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("paths", nargs="+", type=Path)
    parser.add_argument("--check", action="store_true", help="只报告缺少注释的候选声明")
    args = parser.parse_args()
    files: list[Path] = []
    for root in args.paths:
        if root.is_file():
            files.append(root)
        else:
            files.extend(root.rglob("*.h"))
            files.extend(root.rglob("*.cpp"))
    files = sorted(path for path in files if "3rd_party" not in path.parts and "_generated" not in path.parts)
    total = 0
    for path in files:
        additions, _ = annotate_file(path, args.check)
        total += additions
        if additions:
            print(f"{path}: {additions}")
    print(f"共扫描 {len(files)} 个文件，{'发现' if args.check else '新增'} {total} 处接口注释。")
    if args.check and total:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
