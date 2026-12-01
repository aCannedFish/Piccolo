#!/usr/bin/env python3
"""为 Piccolo 第一方 GLSL 函数补充中文功能注释。"""

from pathlib import Path
import re


MAIN_SUMMARIES = {
    "axis.frag": "输出编辑器坐标轴的插值颜色。",
    "axis.vert": "变换坐标轴顶点，并根据选中状态设置高亮颜色。",
    "color_grading.frag": "使用二维 LUT 对场景颜色执行三维 Color Grading 插值。",
    "combine_ui.frag": "按 UI 透明度把场景颜色与编辑器界面合成。",
    "debugdraw.frag": "输出调试绘制图元的顶点颜色。",
    "debugdraw.vert": "使用调试绘制常量变换线段或三角形顶点。",
    "deferred_lighting.frag": "读取 G-buffer，计算直接光、阴影和 IBL，输出 HDR 场景颜色。",
    "deferred_lighting.vert": "生成延迟光照使用的全屏三角形。",
    "fxaa.frag": "分析局部亮度梯度并沿边缘方向执行 FXAA 采样。",
    "fxaa.vert": "生成 FXAA 全屏三角形和对应纹理坐标。",
    "mesh.frag": "计算前向网格材质的法线、PBR 光照和阴影。",
    "mesh.vert": "变换静态或蒙皮网格顶点，并输出世界空间顶点属性。",
    "mesh_directional_light_shadow.frag": "完成方向光阴影深度 Pass；深度由固定功能管线写入。",
    "mesh_directional_light_shadow.vert": "把静态或蒙皮网格变换到方向光裁剪空间。",
    "mesh_gbuffer.frag": "把材质法线、基础色、金属度和粗糙度编码到 G-buffer。",
    "mesh_inefficient_pick.frag": "把渲染实例 ID 写入拾取附件。",
    "mesh_inefficient_pick.vert": "把网格变换到拾取 Pass 的裁剪空间。",
    "mesh_point_light_shadow.frag": "把点光源到片元的归一化距离写入阴影图层。",
    "mesh_point_light_shadow.geom": "把每个三角形复制到影响它的点光源双抛物面图层。",
    "mesh_point_light_shadow.vert": "准备点光源阴影几何阶段使用的世界空间顶点。",
    "particle_emit.comp": "根据发射器类型生成新粒子的初始位置、速度、颜色和寿命。",
    "particle_kickoff.comp": "重置粒子模拟计数器，并为存活粒子生成计算任务数量。",
    "particle_simulate.comp": "积分粒子速度和位置，处理深度碰撞并回收死亡粒子。",
    "particlebillboard.frag": "采样粒子纹理并与逐粒子颜色相乘。",
    "particlebillboard.vert": "把粒子扩展为面向相机的公告板顶点。",
    "post_process.vert": "生成 Tone Mapping、调色和暗角共用的全屏三角形。",
    "skybox.frag": "采样天空盒立方体纹理并输出背景颜色。",
    "skybox.vert": "生成天空盒立方体顶点，并移除视图矩阵中的平移。",
    "tone_mapping.frag": "把 HDR 场景颜色映射到显示范围并执行 gamma 校正。",
    "vignette.frag": "按游戏视口中心距离衰减场景边缘颜色。",
}

FUNCTION_SUMMARIES = {
    "EncodeNormal": "把世界空间法线从 [-1, 1] 编码到纹理的 [0, 1] 范围。",
    "DecodeNormal": "把纹理中的法线从 [0, 1] 解码回 [-1, 1]。",
    "EncodeBaseColor": "返回写入 sRGB G-buffer 的基础色。",
    "DecodeBaseColor": "读取 sRGB G-buffer 中的基础色。",
    "EncodeShadingModelId": "把着色模型编号压缩到八位归一化通道。",
    "DecodeShadingModelId": "从归一化通道恢复着色模型编号。",
    "EncodeGBufferData": "把材质数据分别写入三个 G-buffer 附件。",
    "DecodeGBufferData": "从三个 G-buffer 附件恢复材质数据。",
    "D_GGX": "计算 GGX 微表面法线分布项。",
    "G_SchlicksmithGGX": "计算 Schlick-Smith GGX 几何遮蔽项。",
    "Pow5": "计算输入值的五次方，供 Fresnel 近似复用。",
    "F_Schlick": "计算 Schlick Fresnel 反射率。",
    "F_SchlickR": "计算考虑粗糙度上限的环境光 Fresnel 反射率。",
    "BRDF": "组合漫反射与 GGX 镜面反射，返回给定光线方向的 BRDF。",
    "ndcxy_to_uv": "把 NDC 平面坐标转换为纹理 UV。",
    "uv_to_ndcxy": "把纹理 UV 转换为 NDC 平面坐标。",
    "QUALITY": "返回 FXAA 指定搜索步的采样距离。",
    "RGB2LUMA": "把 RGB 颜色转换为 FXAA 使用的亮度。",
    "gold_noise": "根据像素坐标和种子生成确定性伪随机数。",
    "Uncharted2Tonemap": "应用 Uncharted 2 电影曲线映射 HDR 颜色。",
}


def has_chinese_comment(lines: list[str], index: int) -> bool:
    """检查函数前最近一行是否已有中文注释。"""
    cursor = index - 1
    while cursor >= 0 and not lines[cursor].strip():
        cursor -= 1
    return cursor >= 0 and lines[cursor].lstrip().startswith("//") and re.search(r"[\u4e00-\u9fff]", lines[cursor])


def annotate(path: Path) -> int:
    """给单个 shader 的函数定义插入中文说明。"""
    lines = path.read_text(errors="ignore").splitlines(keepends=True)
    additions: dict[int, str] = {}
    for index, line in enumerate(lines):
        match = re.match(r"\s*(?:highp\s+)?(?:void|float|uint|vec[234]|mat[234])\s+(\w+)\s*\(", line)
        if not match or has_chinese_comment(lines, index):
            continue
        name = match.group(1)
        summary = MAIN_SUMMARIES.get(path.name) if name == "main" else FUNCTION_SUMMARIES.get(name)
        if summary:
            indent = line[: len(line) - len(line.lstrip())]
            additions[index] = f"{indent}// {summary}\n"
    if additions:
        output: list[str] = []
        for index, line in enumerate(lines):
            if index in additions:
                output.append(additions[index])
            output.append(line)
        path.write_text("".join(output))
    return len(additions)


def main() -> None:
    """扫描 shader 目录，并输出新增注释数量。"""
    roots = [Path("engine/shader/glsl"), Path("engine/shader/include")]
    total = 0
    for root in roots:
        for path in sorted(item for item in root.rglob("*") if item.is_file()):
            count = annotate(path)
            total += count
            if count:
                print(f"{path}: {count}")
    print(f"共新增 {total} 处 shader 函数注释。")


if __name__ == "__main__":
    main()
