# 完成日志

## 工作范围

参考 [GAMES104 课程作业](https://games104.boomingtech.com/sc/course-work/)，在当前 Piccolo 版本中补齐课程涉及的功能。课程文档使用的部分 Pilot 接口已经变化，下文记录当前版本的对应实现。每项任务验证后独立提交，并推送到 `ygt/games104-coursework` 分支。

| 任务 | 目标 | 状态 |
| --- | --- | --- |
| 构建基础 | 整理现有 macOS 适配，验证编辑器构建 | 已完成 |
| 调色 | 验证二维 LUT 插值，提供可复现的自定义 LUT | 已完成 |
| 动画融合 | 多片段采样、逐骨骼权重和旋转插值 | 已完成 |
| 动画切换 | 根据运动状态切换走、跑、跳动画 | 已完成 |
| 角色碰撞 | 形状扫描、平台落地、墙面滑动 | 已完成 |
| 参数编辑 | 通过反射编辑跳跃参数并在运行时生效 | 已完成 |
| 额外后处理 | 独立暗角 Pass、配置、GPU 验证和窗口重建 | 已完成 |

## 01 构建基础

日期：2026-11-14。

### 起点

仓库起点为 `f505370`。开始任务时已有构建、编辑器配置、架构文档及 Color Grading 的未提交改动。用户已确认将这些改动检查后作为独立基础提交推送。本节列出的实现来自该工作区，本次检查确认其用途和构建结果。`imgui.ini` 是本机窗口布局，不纳入提交。

### 代码改动

- `CMakePresets.json`、`build_macos.sh`：使用 Ninja 分开构建 Debug 和 Release，生成编译数据库。
- 根目录及编辑器 `CMakeLists.txt`：按配置输出到 `bin/Debug`、`bin/Release`，生成匹配的资源路径，修正构建后复制命令。
- `engine/3rdparty/CMakeLists.txt`：兼容 CMake 4，为新 Clang 检测并设置 Jolt 的警告选项。
- `sol/optional_implementation.hpp`：引用类型的 `emplace` 重新绑定引用，并返回绑定的对象，修复新版编译器报错。
- `meta_parser`、`precompile`：使用当前 Xcode 的 libclang 和 SDK，按 C++17 解析，清理头文件列表中的空白，修正列表分隔符。
- `.vscode/`、`.clang-format`、`.gitignore`、`README.md`：保留共享调试配置、修正格式配置中的重复键，并说明构建入口。
- `ARCHITECTURE.md`：保留已有模块说明和代码索引。
- `color_grading.frag`：现有实现将蓝色通道映射到相邻 LUT 切片，分别进行双线性采样，再沿蓝色通道插值。

### 设计思路

构建配置、反射生成工具和资源目录需要一致。Parser 使用当前 SDK 解析运行时头文件，再生成序列化与反射代码；编辑器链接运行时后复制资源。Debug 与 Release 使用独立目录，便于调试和验证。

调色贴图采用横向排列的蓝色切片，尺寸为 `N² × N`。红、绿通道定位切片中的像素，半像素偏移让坐标落在 texel 中心。后续任务会为这段已有实现补充说明和测试。

### 阅读顺序

先读 `README.md` 的 macOS 构建说明，再读 `CMakePresets.json` 和 `build_macos.sh`。追踪代码生成时，从 `engine/source/precompile/precompile.cmake` 进入 `MetaParser::parseProject()`。运行时模块入口见 `ARCHITECTURE.md` 的快速定位表。

### 验证结果

- `cmake --build --preset macos-debug --parallel 6` 成功，完成 shader 编译、39 组反射元数据生成和编辑器链接。
- `bash -n build_macos.sh` 通过。
- CMake presets 和四份 VS Code 配置通过 JSON 解析。
- 架构文档的本地文件链接检查通过。

本节完成构建验证。编辑器运行检查及功能测试记录在后续任务中。

## 02 调色

日期：2026-11-14。基础提交 `e83563a` 已推送。

### 代码改动

- `engine/shader/glsl/color_grading.frag`：保留已有的三线性插值算法，使用完整变量名，补充色彩空间、切片布局、texel 中心和插值过程的注释，并统一换行。
- `scripts/generate_color_lut.py`：新增只依赖 Python 标准库的 LUT 生成器，支持 identity 和 warm 两种映射，输出带校验和的 RGB PNG。
- `engine/asset/texture/lut/color_grading_warm.png`：新增 256 × 16 的暖色 LUT；`rendering.global.json` 默认加载该资源。
- `tests/test_color_lut.py`：验证恒等映射、切片交界、输入钳制、暖色映射量化误差和资源可重复生成。

### 设计思路

对应 PA02 的 Color Grading 与自定义 LUT 要求。Tone Mapping 的输出已经是 sRGB，LUT 直接存储调整后的 sRGB 值。暖色映射略微增加红绿通道的交叉贡献，并降低蓝通道。生成公式的每行系数和不超过 1，输出保持在有效范围内。

红绿通道使用纹理的线性过滤，蓝通道使用两个切片之间的插值。红色到达 1 时仍采样本切片的最后一个 texel 中心，避免相邻切片串色。alpha 从输入保留。

### 阅读顺序

从 `rendering.global.json` 的 `color_grading_map` 开始，沿 `RenderSystem::initialize()`、`RenderResource::uploadGlobalRenderResource()`、`ColorGradingPass::setupDescriptorSet()` 找到纹理绑定，再读片元 shader。LUT 的布局和调色公式见生成脚本。

重新生成默认资源：

```sh
python3 scripts/generate_color_lut.py engine/asset/texture/lut/color_grading_warm.png
python3 -m unittest discover -s tests -p 'test_color_lut.py' -v
cmake --build --preset macos-debug --parallel 6
```

### 验证结果

4 项数值与资源测试通过，200 个固定随机样本的误差均在半个 8-bit 量化级以内。Debug shader 编译和编辑器链接成功。CPU 测试检查采样约定与资源数据，shader 另由 glslang 编译验证。

基础编辑器进程成功初始化渲染、加载默认世界及 29 个刚体。完整启动日志中存在 `VK_KHR_portability_subset` 未启用的 validation error，修复记录见下一节。当前 UI 工具无法绑定此独立可执行文件的窗口，画面和交互尚未人工验收。PA02 的额外后处理 Pass 属于选做项，本任务范围为调色与自定义 LUT。

## 03 设备扩展

日期：2026-11-14。调色提交 `22c9992` 已推送。

### 问题原因

启动日志报告 `VUID-VkDeviceCreateInfo-pProperties-04451`。根据 [Vulkan 设备创建规则](https://docs.vulkan.org/refpages/latest/refpages/source/VkDeviceCreateInfo.html)，设备提供 `VK_KHR_portability_subset` 时，创建逻辑设备必须启用该扩展。当前 macOS 的 MoltenVK 提供此扩展。

### 代码改动

修改 `VulkanRHI::createLogicalDevice()`：枚举选中物理设备的扩展，将其提供的 portability subset 加入本次设备创建列表。设备筛选仍使用原有必需扩展列表；其他平台的原生 Vulkan 设备可以继续使用。

### 阅读顺序

先看 `checkDeviceExtensionSupport()` 的设备筛选，再看 `createLogicalDevice()` 中的扩展枚举和 `VkDeviceCreateInfo`。扩展名称使用字符串，与仓库中的旧版 Vulkan 头文件兼容。

### 验证结果

Debug 构建通过。重新启动编辑器并等待默认世界加载完成，再运行两秒；进程保持运行，日志中没有 `Validation Error` 或 `[error]`。本次启动加载了新的暖色 LUT。检查完成后终止测试进程。

同时更正上一节最初遗漏的 validation error 记录。

## 04 动画融合

日期：2026-11-14。设备扩展修复 `fd86a13` 已推送。

### 问题原因

当前 `Skeleton::applyAnimation()` 固定遍历第一个片段，权重也固定为 1。短轨道会修改后续通道使用的帧索引，空轨道可能越界。资源管理器把 skeleton 路径传给了动画映射加载器，并在总权重为零时继续做除法。这些问题会影响 PA03 要求的融合效果。

### 代码改动

- `skeleton.cpp/.h`：遍历全部有效片段，独立采样每个轨道，累加逐骨骼平移、缩放和旋转；应用局部变换后按父子顺序更新骨骼。重建失败时清空旧骨骼指针和数量。
- `animation_system.cpp/.h`：使用正确的 skeleton 缓存，检查片段数组和骨骼遮罩，屏蔽禁用骨骼后归一化权重。总权重为零时保留零权重。
- `animation_component.cpp/.h`：按各自的时长推进所有片段。
- `skeleton_data.h`、`blend_state.h`：为根骨骼父索引和片段数量设置确定的默认值。
- 根 `CMakeLists.txt`、`tests/`：新增可选 CTest 目标，直接链接生产运行时，测试无须窗口或 GPU。

### 设计思路

现有动画资源存储相对 bind pose 的局部偏移，保留这一约定。先混合偏移，再对 bind pose 应用一次。平移和缩放按总权重归一化；旋转先统一四元数符号，再加权求和并归一化。等价的 `q` 和 `-q` 因此不会互相抵消。

轨道时间由片段的总帧数计算，每条轨道独立处理末帧。空平移、旋转、缩放轨道分别使用零位移、单位旋转、单位缩放。没有有效贡献的骨骼保持 bind pose。

随附资源包含 58 根骨骼和 213 项遮罩。遮罩检查要求覆盖所有骨骼，允许资源保留多余项。这个兼容规则来自实际资源测试。

### 阅读顺序

从 `AnimationComponent::tick()` 看时间推进，再看 `AnimationManager::getBlendStateWithClipData()` 的资源与权重处理，最后看 `Skeleton::applyAnimation()` 的采样、累加和层级更新。`tests/animation_tests.cpp` 中的两根骨骼夹具便于手算结果。

### 验证结果

```sh
cmake --preset macos-debug -DPICCOLO_BUILD_TESTS=ON
cmake --build build/macos-debug --target PiccoloAnimationTests PiccoloEditor --parallel 6
ctest --test-dir build/macos-debug --output-on-failure
```

Debug 构建通过，CTest 的动画目标通过 6 组回归用例：加权位置与父子传播、旋转及缩放、空轨道和不同轨道长度、零权重与无效映射、骨骼重建、真实资源权重归一化。测试使用显式异常检查，在 Release 下也会执行。

## 05 角色碰撞

日期：2026-11-14。动画融合提交 `447fb40` 已推送。

### 问题原因

原控制器只检查终点是否重叠，碰到墙壁后取消全部位移，下落也随之停止。Motor 用固定 `z = 0` 模拟地面，无法在平台上结束跳跃。PA03 的碰撞要求需要沿路径查询接触位置，并将接触状态传回 Motor。

### 代码改动

- `character_controller.cpp/.h`：使用胶囊体扫描，先处理竖直位移，再处理水平位移。碰墙后将剩余位移投影到接触面，最多继续扫描三次。新增地面与天花板状态，以及显式传入 PhysicsScene 的重载。
- `physics_scene.cpp/.h`：统一 sweep 的外向法线，清空未命中查询结果，为临时 Jolt Shape 使用引用计数所有权。形状尺寸已包含缩放，扫描矩阵使用单位缩放，避免重复缩放。
- `motor_component.cpp`：通过接触状态结束落地、触顶后转入下落、离开平台后开始下落。无物理控制器的对象保留原有地面平面，并修正重复计入竖直位移的问题。
- `tests/controller_tests.cpp`：用真实 Jolt 场景建立地面、墙、平台和天花板。

### 设计思路

接触查询只接受朝运动方向迎来的表面，切向接触不会阻止平移。角色与表面保留 0.005 米距离，减少数值误差导致的初始重叠。最终位置向下探测 0.05 米，用于确认支撑和离开平台。可站立表面的法线与竖直方向夹角不超过 45 度。

Motor 继续计算期望速度，控制器负责实际位移和接触。落地时清零竖直速度；触顶时开始下落。修改跳跃高度为零也不会关闭已有的下落过程。

### 阅读顺序

从 `MotorComponent::calculateTargetPosition()` 看接触反馈，再进入 `CharacterController::move()` 的竖直、水平和地面探测流程。底层查询见 `PhysicsScene::sweep()`。测试夹具中的尺寸可以直接对应预期落点。

### 验证结果

Debug 编辑器及两个测试目标构建成功。CTest 全部通过，新增 6 组控制器用例覆盖平台落地与再次起跳、20 米位移撞墙与沿墙滑动、贴墙下落、离开平台、触顶、扫描法线和缩放约定。测试同时检查未命中及零方向查询会清空旧结果。

测试初次运行在退出时触发异步日志销毁顺序问题。测试夹具现于进程退出前释放日志系统，重新运行正常退出。

## 06 动画切换

日期：2026-11-14。角色碰撞提交 `b782e66` 已推送。

### 代码改动

- `animation_fsm.cpp/.h`：增加 idle、walk_start、walk_run、walk_stop、jump_start、jump_loop、jump_end 状态，处理运动、跳跃、落地和片段结束信号。
- `AnimationStateRes`：为状态配置名称、BlendState 和可选速度采样点，沿用现有反射与序列化流程。
- `AnimationComponent`：从 Motor 读取当前运动状态，推进循环或单次动画；新增显式信号入口，供预览工具和测试复用。速度采样点之间只启用相邻两个片段。
- `MotorComponent::isJumping()`：提供起跳和下落状态。
- `player.object.json`：配置完整状态资源，并将 Motor 排在 Animation 前，使动画读取本帧碰撞结果。旧资源默认继续使用原有 BlendState 播放路径。
- `data/`：导入官方 PA03 分支的八个动画片段，来源见同目录上级的 `SOURCES.md`。

### 资源来源

通过官方仓库的 `games104/homework03-animation-physics` 分支定位资源，固定上游提交 `b46af1a2b998b5976063b7a6b091cdd1bb62ccca`。上游 skeleton JSON 与本仓库完全一致，片段复用当前骨骼及映射。资源保持上游原始内容。

### 设计思路

跳跃优先于地面运动切换；起跳片段结束后进入腾空循环，接触地面后进入落地片段。落地可以提前打断起跳，新的跳跃也可以打断落地。idle、walk_run、jump_loop 循环，其余状态在末帧等待下一次状态更新。

walk_run 使用速度比例 1、2 作为走和跑的采样点。权重决定混合时长，两个片段使用同一相位，避免各自循环造成脚步错位。状态机只判断状态，播放和资源访问由 AnimationComponent 完成。静止与移动起跳共用当前资源中的跳跃片段。

### 阅读顺序

先读 `animation_fsm.cpp` 的状态转换，再看 `AnimationComponent::updateAnimation()` 如何选择资源和推进时间。随后看 `player.object.json` 的 `locomotion_states`。实际骨骼混合继续进入上一任务的 Skeleton 代码。

### 验证结果

Debug 编辑器及测试构建通过。动画测试增加到 9 组，控制器 6 组继续通过。新增测试覆盖跳跃优先级、提前落地、重新起跳、停止后恢复移动，以及真实玩家资源的 idle → walk → jump → land → idle 播放。还验证了速度中点的 0.5/0.5 权重、共享相位和旧资源循环兼容性。

## 07 跳跃参数

日期：2026-11-14。动画切换提交 `d19e5b6` 已推送。

### 代码改动

- `MotorComponentRes`：新增 `m_use_jump_initial_speed` 和 `m_jump_initial_speed`，分别控制参数模式和竖直起跳速度，单位为米每秒。类已有 `Fields` 标签，新字段自动参与反射和序列化。
- `MotorComponent`：新增 `calculateJumpInitialSpeed()`。起跳时读取当前参数，速度模式直接使用初速度，高度模式使用 `sqrt(2gh)`。负参数按零处理。
- `player.object.json`：默认启用 4.5 米每秒的初速度；移除每帧覆盖跳跃高度并输出日志的演示 Lua 组件。
- `tests/motor_tests.cpp`：检查两种参数模式、生成的反射访问器、保存与重新读取、旧资源默认行为。

### 设计思路

对应 PA04 的参数反射和运行时生效要求。已有资源缺少模式字段时默认使用高度模式，原来的跳跃高度保持有效。默认玩家使用速度模式，参数在每次起跳时求值，空中修改参数不会直接重置当前速度。

编辑器已为 `bool` 注册 Checkbox、为 `float` 注册 InputFloat。`createClassUI()` 递归展开 MotorComponent 的 `m_motor_res`，即可显示新字段。无需为该组件增加专用面板。

### 阅读顺序

先读 `resource/res_type/components/motor.h` 的字段和默认值，再看 `MotorComponent::calculateJumpInitialSpeed()` 及 `calculatedDesiredVerticalMoveSpeed()` 的调用。跟踪 UI 时，从 `EditorUI::createClassUI()` 进入 `createLeafNodeUI()`，查找 `m_editor_ui_creator` 的 bool 与 float 控件。

使用时选中 Player，展开 Components Details → MotorComponent → m_motor_res。勾选 `m_use_jump_initial_speed` 后编辑 `m_jump_initial_speed`，进入游戏模式按空格测试；取消勾选后使用 `m_jump_height`。

### 验证结果

Debug 编辑器、动画、控制器和 Motor 测试构建通过，CTest 三个目标全部通过。新增 3 组 Motor 用例覆盖高度公式、速度直接设置、负值、反射修改后计算结果、JSON 保存与重载、旧资源保持高度模式。

反射用例使用与默认玩家相同的 PhysicsControllerConfig，检查完整组件资源的序列化。面板控件类型已经通过生成元数据和现有 UI 注册代码核对，交互画面仍待人工查看。

## 08 空指针

日期：2026-11-14。跳跃参数提交 `b479ac7` 已推送。

### 问题原因

参数保存测试发现，没有 ControllerConfig 的 Motor 资源会将空指针写成空类型名的对象，读取时触发类型名断言。无控制器本来就是 Motor 支持的模式，需要保存这种资源配置。

### 代码改动

`Serializer::writePointer()` 和反射指针的 `write()` 将空指针写为 JSON null；`readPointer()` 在读取 null 时保留空指针。非空指针继续使用原有的类型名称与内容表示。

### 阅读顺序

先看 `core/meta/serializer/serializer.h` 的指针读写入口，再看生成的 MotorComponentRes 序列化代码如何调用这些入口。`testEmptyControllerRoundTrip()` 用无控制器资源完成保存与读取，同时检查普通可选指针。

### 验证结果

Debug 编辑器与三个 CTest 目标通过。Motor 测试增至 4 组，空控制器保存为 null，重载后保留跳跃参数且不触发断言。

## 09 调色层级

日期：2026-11-14。空指针修复 `63e7528` 已推送。

### 问题原因

实际 GPU 画面在天空和墙面上出现了有色轮廓。`createGlobalImage()` 默认自动生成 mipmap；片元 shader 根据相邻像素的颜色坐标隐式选择层级。LUT 的二维布局在蓝色切片边界处不连续，低分辨率 mipmap 会混入相邻切片的颜色。

### 代码改动

- `RenderResource::uploadGlobalRenderResource()`：为 Color Grading LUT 显式指定一个 mip 层级，避免生成无效的下采样数据。
- `color_grading.frag`：用 `textureLod(..., 0.0)` 采样原始 LUT，保持每个像素独立的颜色映射。

### 阅读顺序

从全局资源上传的 `createGlobalImage()` 参数进入 VulkanUtil，检查默认 mip 层级的生成逻辑，再对照 shader 中的显式层级采样。两次采样后的蓝通道插值保持不变。

### 验证结果

Debug shader 和编辑器构建通过。使用构建目录中的临时 macOS app 包连接 UI 工具，重启编辑器后观察相同场景：天空、墙面和地面的彩色轮廓消失，颜色过渡连续。

此次界面检查还确认 Player → MotorComponent → MotorComponentRes 中显示了 `m_use_jump_initial_speed` 复选框和数值为 4.500 的 `m_jump_initial_speed` 输入框。临时 app 包仅用于测试，位于忽略的 `build/` 目录。

## 10 整体验证

日期：2026-11-14。调色层级修复 `e82cbae` 已推送。

### 代码改动

- `tests/gameplay_smoke.cpp`：增加完整场景测试，启动真实引擎、加载默认世界，通过 InputSystem 触发跳跃与持续移动，经由反射修改起跳速度，并检查动画状态、落地、骨骼矩阵数量及位移。
- `tests/CMakeLists.txt`：增加 `PiccoloGameplaySmoke` 目标。该测试需要显示设备和 Vulkan，因此独立运行。
- `README.md`：补充功能入口、参数位置、Debug/Release 测试命令和 LUT 重建命令。
- `ARCHITECTURE.md`：更新调色实现说明，补充状态机、碰撞反馈和测试目录索引。

### 设计思路

单元与模块测试负责检查具体公式和边界行为。完整场景测试把输入、Motor、Jolt、动画和 GPU 渲染串起来，用默认资源验证系统之间的数据传递。测试按 1/60 秒推进，共执行 432 帧，退出前调用正常关闭流程。

默认关卡重力为 15 米每二次方秒，测试从关卡读取重力，并用 `v² / (2g)` 比较最高点。容差包含一个时间步的离散积分误差。初次测试曾误用固定跳高门槛，查明关卡重力后改为物理公式。

### 验证结果

| 检查 | 结果 |
| --- | --- |
| macOS Debug 编辑器构建 | 通过 |
| macOS Release 编辑器构建 | 通过 |
| Debug CTest | 3 个目标通过，含 9 组动画、6 组控制器、4 组 Motor 用例 |
| Release CTest | 3 个目标通过，相同的 19 组用例保持有效 |
| Python LUT 测试 | 4 项通过 |
| Debug 完整场景 | 432 帧完成，正常退出 |
| Release 完整场景 | 最终调色修复后重新运行 432 帧，正常退出 |
| 起跳速度修改 | 4.5 m/s 时跳高 0.7125 m，6 m/s 时跳高约 1.25 m |
| 动画状态 | 实际运行进入 idle、walk_start、walk_run、jump_start、jump_loop、jump_end |
| Vulkan 检查 | 最终运行日志无 `Validation Error`、`[error]` 或断言 |
| 编辑器界面 | 新字段显示正确，LUT 色带修复可见 |

### 复现命令

```sh
cmake --preset macos-release -DPICCOLO_BUILD_TESTS=ON
cmake --build build/macos-release --parallel 6 --target \
  PiccoloEditor PiccoloAnimationTests PiccoloControllerTests PiccoloMotorTests PiccoloGameplaySmoke
ctest --test-dir build/macos-release --output-on-failure
python3 -m unittest discover -s tests -p 'test_color_lut.py' -v
build/macos-release/tests/PiccoloGameplaySmoke "$PWD/bin/Release/PiccoloEditor.ini"
```

### 课程对照

- [PA01](https://cdn.boomingtech.com/games104_static/upload/PA01%EF%BC%9ABuild%20and%20Run%20Pilot%20Engine.pdf)：完成本机构建、资源加载与运行验证。
- [PA02](https://cdn.boomingtech.com/games104_static/upload/PA02%EF%BC%9ARendering.pdf)：完成 Color Grading 和自定义 LUT，修复实际画面中发现的 mipmap 串色。
- [PA03](https://cdn.boomingtech.com/games104_static/upload/PA03%EF%BC%9AAnimation%20and%20Physics.pdf)：完成动画融合、走跑跳切换、墙面阻挡、贴墙下落、平台落地与沿墙滑动。
- [PA04](https://cdn.boomingtech.com/games104_static/upload/PA04%EF%BC%9ATool%20Chains.pdf)：完成新参数反射、面板显示、序列化及运行时生效。

各步骤均独立提交并推送。课程的额外后处理 Pass 等选做扩展未纳入本次实现；本次未执行课程平台提交。跨平台构建配置保留，本轮实际验证环境为 macOS。

## 11 暗角效果

日期：2026-11-14。继续实现 PA02 的额外后处理 Pass，起点为 `21a3116`。

### 代码改动

- `vignette_pass.cpp/.h`、`vignette.frag`：增加独立 VignettePass，在场景边缘进行平滑暗化，保留中心亮度和输入 alpha。
- `vignette_settings.h`、`GlobalRenderingRes`、`rendering.global.json`：增加反射配置，包含开关、强度、内半径和外半径。默认场景启用强度 0.35 的暗角，旧 JSON 缺少配置时关闭效果。
- `RenderPipeline`、`MainCameraPass`：在 FXAA 与 UI 之间增加 subpass，接入前向、延迟两条绘制路径，以及 framebuffer 重建后的 descriptor 更新。
- `RenderSystem::setVignetteSettings()`：支持下一帧更新效果参数，无须重建图形管线。
- `RHI`、`VulkanRHI`：补充 push constant 记录命令，并让 pipeline layout 正确传递已有的 push constant range 字段。descriptor pool 增加一个 input attachment 和一个 set 的容量。
- `tests/vignette_tests.cpp`：增加旧配置兼容、参数边界和序列化测试。

### 设计思路

渲染顺序为 `Tone Mapping → Color Grading → FXAA → Vignette → UI → Combine UI`。Vignette 读取完成抗锯齿的场景颜色，输出到已有的 `post_process_buffer_even`。UI 绘制期间保留这份结果，最终合成时再叠加 UI，因此文字和编辑器控件保持原有亮度。

暗角按像素到视口中心的距离计算，半径 1 表示半个视口高度。shader 使用视口原点和宽高计算距离，编辑器中的偏移视口和非正方形窗口都可以保持圆形等距线。内外半径之间使用 smoothstep，边缘颜色乘以 `1 - strength × weight`。关闭效果时仍绘制该 subpass，强度为零，保持固定的附件传递路径。

每次 draw 将视口和效果参数写入 32 字节 push constants。参数随命令记录，多帧并行时没有共享 uniform buffer 的写入冲突。shader 只读取当前像素，适合使用 input attachment。

FXAA 关闭后仍声明输入和输出附件。验证发现，跳过它到 Vignette 的依赖会触发 render pass 错误。因此保留 `FXAA → Vignette` 的执行顺序，并添加 `Color Grading → Vignette` 的直接颜色依赖。Vignette 输出另有到 Combine UI 的读取依赖。

### 阅读顺序

先看 `rendering.global.json` 的 `vignette` 和 `VignetteSettings`，了解参数。再从 `RenderSystem::initialize()` 跟到 `RenderPipeline::initialize()`，查看 Pass 的创建和输入绑定。随后读 `MainCameraPass::setupRenderPass()` 中新增的附件引用、保留附件和依赖，最后读 `VignettePass::draw()` 与 `vignette.frag`。窗口变化时的处理入口是 `RenderPipeline::passUpdateAfterRecreateSwapchain()`。

### 验证结果

Debug shader、编辑器和完整场景测试构建通过。默认延迟路径运行 432 帧，正常退出，修正依赖后日志中没有 `Validation Error`、`[error]` 或断言。新增的 3 组配置测试通过。GPU 像素读回、前向/FXAA 组合及窗口缩放验证记录在下一步。

## 12 后处理验证

日期：2026-11-14。暗角实现 `9a589de` 已推送。

### 代码改动

- `tests/vignette_gpu_tests.cpp`：建立离屏 render pass，输入已知 RGBA 颜色，调用生产代码的 VignettePass，将输出复制到主机可见 buffer 后检查实际像素。测试还销毁、重建图像及 framebuffer，重新绑定输入后再次执行。
- `tests/post_process_smoke.cpp`：在默认世界中切换前向/延迟管线、暗角开关和三种窗口尺寸，并使用带偏移的游戏视口。
- `scripts/test_post_process.py`：通过两份临时配置分别关闭、开启 FXAA，运行上述测试，并将 Vulkan validation error、引擎错误和断言作为失败处理。原始资源文件保持不变。
- `tests/CMakeLists.txt`：添加两个显式运行的 GPU 测试目标；它们需要显示设备与 Vulkan。
- `README.md`、`ARCHITECTURE.md`：补充配置含义、渲染顺序、附件流向及复现命令。

### 设计思路

GPU 测试直接执行新增的图形管线与 shader，读回输出颜色。它覆盖 CPU 配置测试无法确认的 push constant 布局、descriptor 绑定、实际视口坐标和附件重建。

已知输入颜色为 `(0.8, 0.4, 0.2, 0.6)`。中心应保持该颜色，强度 0.6 的最外侧应保留 40% 的 RGB，alpha 始终保持 0.6。横向与竖向距离中心相同像素数的位置应有相同衰减，用于验证非正方形视口中的半径计算。设置为关闭和强度为零时，两份 GPU 输出逐字节相同。

组合测试覆盖 `2 种管线 × 2 种 FXAA 状态 × 2 种暗角状态 × 3 种窗口尺寸`，共 24 种配置。每个配置绘制 6 帧，让交换链重建和后续帧都经过检查。

### 阅读顺序

先读 `vignette_gpu_tests.cpp` 的 `verifyViewport()`，了解像素断言，再读 `OffscreenVignette::render()` 的命令记录与读回。附件和保留规则在 `createRenderPass()`。随后看 `post_process_smoke.cpp` 的 `runScenarios()`，最后读 Python 脚本的临时配置和日志检查。

### 验证结果

| 检查 | 结果 |
| --- | --- |
| Debug、Release 编辑器和 shader 构建 | 通过 |
| Debug、Release CTest | 各 4 个目标通过，包含原有 19 组运行时用例和新增 3 组暗角配置用例 |
| GPU 像素读回 | Debug、Release 均通过，包含颜色、alpha、对称性、宽高比、偏移视口和重建后重新绑定 |
| 后处理组合测试 | Debug、Release 各 24 种配置通过，无 Vulkan validation error |
| 默认玩法回归 | Debug 运行 432 帧，跳跃和移动通过 |
| 编辑器画面 | 场景边缘平滑变暗，中心与 UI 文字保持原样 |

复制可执行文件到新临时 app 包时，进程停留在动态库加载阶段，界面工具连接超时。改用上一轮的 app 入口重启后，完成画面检查。临时阻塞进程已终止，测试包装文件位于忽略的 `build/` 目录。

### 复现命令

```sh
cmake --preset macos-debug -DPICCOLO_BUILD_TESTS=ON
cmake --build build/macos-debug --parallel 6 --target \
  PiccoloEditor PiccoloAnimationTests PiccoloControllerTests PiccoloMotorTests PiccoloVignetteTests \
  PiccoloVignetteGpuTests PiccoloPostProcessSmoke
ctest --test-dir build/macos-debug --output-on-failure
build/macos-debug/tests/PiccoloVignetteGpuTests
python3 scripts/test_post_process.py \
  build/macos-debug/tests/PiccoloPostProcessSmoke bin/Debug/PiccoloEditor.ini
```

Release 使用 `macos-release` 和 `bin/Release`。本步骤完成 PA02 中新增独立后处理 Pass 的选做要求。

## 13 触控板

日期：2026-11-14。起点为后处理验证提交 `3d4c871`。按用户补充要求，本次范围仅为触控板操作适配。

### 代码改动

只修改 `EditorInputManager::onScroll()`：在 macOS 上，没有按住鼠标右键时，检测左右 Option。按住 Option 的滚动事件使用两个轴旋转编辑器相机，并提前返回；普通滚动继续执行原有缩放逻辑。

同步在 `README.md` 添加操作说明。右键拖动、光标锁定、负坐标判断、失焦和模式切换代码均保持原样。

### 设计思路

GLFW 将双指滑动传给 scroll callback，现有回调已有编辑器模式和场景视口范围检查。新增快捷键复用这些检查，通过 `RenderCamera::rotate()` 处理左右转动和俯仰。每个滚动单位对应 1 度，滚动灵敏度独立于视口像素尺寸。

Option 使用 GLFW 的左右 Alt 键码。新增分支位于原有右键分支之后，保持右键滚动调整相机速度的优先级。该操作不捕获光标，不增加输入状态或窗口回调。GLFW 的 scroll 接口同时承载滚轮事件，因此 macOS 上的 Option + 滚轮也使用这个快捷键。

### 阅读顺序

先看 `editor_input_manager.cpp` 中 `onScroll()` 的模式和视口检查，再看原有右键分支之后的 `__APPLE__` 条件编译代码。横向偏移传给 yaw，纵向偏移转换到相机 pitch 的方向，最终调用 `RenderCamera::rotate()`。

### 验证结果

- macOS Debug 和 Release 编辑器构建通过。
- 临时验证程序复用已编译的编辑器目标文件，向独立测试窗口的 GLFW 状态注入按键，调用真实 `onScroll()`。左右 Option、水平旋转、俯仰、缩放保持、视口限制、游戏模式排除、右键滚动保持、光标模式不变均通过。
- 本次没有用真实触控板进行手势实测。操作入口为编辑器场景视口内的“Option + 双指滑动”，无需按下触控板。
- 工作区原有 `imgui.ini` 保留本地。

## 14 旋转插值

2026-11-28。骨骼旋转在关键帧采样和片段混合两个位置改用最短弧 SLERP。

先读 `Skeleton::applyAnimation()` 中对 `rotation_keys` 的采样。代码将资源中的四元数归一化，再按小数帧位置调用 `Quaternion::sLerp()`。接着看同一函数中 `combined_weight` 的计算。每根骨骼以首个有效片段的旋转为起点，再按资源顺序逐次插值，新片段的插值比例等于其权重除以累计权重。三个及以上片段参与时，结果与片段顺序有关。球面插值的公式和小角度处理见 `quaternion.cpp` 中的 `Quaternion::sLerp()`。

`tests/animation_tests.cpp` 的 `testSphericalRotation()` 使用 120° 旋转弧，在关键帧进度 25% 和片段权重 3∶1 两种情况下检查结果是否为 30°，并用符号相反的四元数验证短弧选择。旧实现的关键帧用例实测得到方向向量的 y 分量 0.466321，SLERP 的期望值是 0.5。改动后，macOS Debug 和 Release 编辑器均重新构建成功，两种配置下的 10 组动画回归用例均通过。

## 15 启动脚本

2026-11-28。仓库根目录新增 `run_macos_debug.sh` 和 `run_macos_release.sh`。两个入口分别检查 `bin/Debug/PiccoloEditor` 和 `bin/Release/PiccoloEditor`。脚本根据自身位置定位仓库，找到可执行文件便进入对应的部署目录，用 `exec` 启动编辑器。文件缺失时调用 `build_macos.sh` 并传入对应模式。构建失败会把退出状态返回给调用方。

阅读时先看任一启动脚本中的路径与文件检查，再看 `build_macos.sh` 如何选择 preset。编辑器 CMake 文件的 POST_BUILD 负责部署程序和资源。本次将部署的编辑器登记为 macOS Ninja 构建的副产物，使增量构建也能识别部署文件缺失。

从仓库外分别调用两个脚本，已有的 Debug 和 Release 编辑器均加载了默认世界。在含空格的临时目录中用替身构建脚本验证了首次启动会构建指定模式、再次启动跳过构建，以及构建失败时返回错误码。两个 preset 生成的 Ninja 规则都包含对应部署路径。

## 16 停步与落地

2026-11-28。原状态机依据移动速度比例判断停步，角色减速接近结束时才开始收步。跑跳和原地跳共用 0.8 秒的落地片段，持续奔跑时角色会在落地动作期间继续前移。

从 `MotorComponent::tickPlayerMotor()` 开始读。Motor 在碰撞处理后计算水平位移和实际速度，将它们连同移动意图、腾空状态和本帧落地事件写入 LocomotionMotion。动画的走跑比例取实际水平速度与配置步速之比。松开方向键便可开始收步，按住方向键撞墙时不会反复起步。接着读 `AnimationFSM::update()` 的 jump_end 分支。静止时播放完整落地动作，仍在移动时先保留 0.12 秒屈膝动作，然后根据移动意图接走跑或收步。0.12 秒为这套资源的初始调节值。

Debug 动画回归通过，包括提前落地、重新起跳、带余速落地后进入收步。物理位移继续由 Motor 计算。

## 17 姿态过渡

原先每次切换状态就清零相位并立即使用新动作，松键时两腿会从当前步态跳到收步动作的开头。现在 Skeleton 先采样出包含绑定姿态的局部骨骼变换，再由 AnimationComponent 混合两段动作，最后按骨骼层级更新一次。平移和缩放使用线性插值，旋转使用最短弧 SLERP。

普通切换保留旧片段的相位、播放速率和循环规则，源动作与目标动作同时推进。过渡时长为 0.15 秒，进入落地时为 0.10 秒，权重使用 smoothstep。过渡被打断时截取当前显示的局部姿态，从这个姿态过渡到下一个动作。

先读 `Skeleton::sampleLocalPose()` 和 `applyLocalPose()`，再读 `AnimationComponent::updateAnimation()` 中 PoseTransition 的建立和采样。新增用例在起步过渡中松键，检查同一时刻全部骨骼的位置、旋转连续；Debug 的 11 组动画测试通过。

## 18 步态相位

走和跑原先共用相同的播放百分比。通过只读采样原始骨架发现，左脚踝在 walk 的一个周期内前后移动约 0.94 米，在 run 内约 1.15 米；两段动画落脚的相位也有差异。固定播放速度还会在碰墙和减速时继续倒脚。

`GaitProfile::build()` 在组件加载时用独立骨架采样每段动画的踝、趾和骨盆，按踝和趾距最低点的高度标注支撑区间。在循环步态中，按支撑期间踝部沿前进反方向的行程及持续的相位比例估算周期距离。每只脚的接触起点作为同步标记，左右触地对应公共步态相位 0 和 0.5。数据缓存在组件中，磁盘资源保持原样。

再读 `AnimationComponent::advanceGait()`。实际水平位移除以按走跑权重混合的周期距离，得到本帧相位增量，各片段根据触地标记换算回自己的采样相位。进入步态、收步或落地时，根据两脚的接触状态、踝趾位置和骨盆位置选择相近的入口；收步只搜索前 55%，落地只搜索前 20%，为余下动作留出时间。缺少匹配骨架或有效步态标记的资源继续按片段时间播放。

Debug 的 12 组动画测试通过，新增用例使用真实玩家资源检查保持移动意图但位移为零时步态冻结，有实际位移后恢复推进。

## 19 支撑脚

2026-11-28。原实现按胶囊体更新世界位置，支撑期的脚趾会随角色一起移动。上一阶段已将走跑周期与实际位移关联，本步处理落地、减速和姿态过渡时仍然可见的脚底漂移。

### 实现

从 `AnimationComponent::applyFootLocks()` 开始读。左右脚独立跟踪。动画采样标记和实际显示姿态都指向支撑时，记录脚趾的世界位置。每帧用 MeshComponent 渲染时使用的角色变换，将锚点转换回模型空间。支撑权重用 0.045 秒建立，离地用 0.065 秒释放，进入和退出支撑使用不同阈值，减少接触边界抖动。

下一步读 `Skeleton::solveLeg()`。按大腿和小腿长度用余弦定理解算膝关节位置，使用动画中的弯曲平面确定膝盖方向，旋转髋和膝，并恢复原有脚掌朝向。腿部保持原长。单次目标修正最多为腿长的 30%，超过可达范围时允许足端移动。截取被打断的过渡时保存 IK 前的局部姿态，避免对同一姿态重复施加约束。

### 急停修正

实测发现，第 16 步在松键瞬间播放完整收步，对满速急停过早。以 4 m/s 开始减速时，Motor 还要行进约 2 米，超出了这个收步片段的行程。第一次测量即使加上足部约束仍有近 0.9 米漂移。现在高速减速阶段继续按位移迈步，松键且实际速度比例降至 0.55 后开始最后一步。默认步速下对应 1.1 m/s，剩余制动距离约 0.15 米。跑跳落地后也根据余速决定先接步态还是直接收步。闭环步态的触地筛选同时检查踝部沿模型 +Y 的运动方向，排除摆动脚从低处向前掠过造成的假接触。最终规则见 `AnimationFSM::update()` 和 `GaitProfile::build()`。

### 验证

`testFootDrift()` 使用原始机器人资源，在固定 60 Hz 的满速前进轨迹上检查两种动作。比较时使用完全相同的 Motor 位移、状态和混合姿态，分别取 IK 前后的脚趾世界坐标。每个支撑区间从首个观测点起计，取水平偏移的最大值，包括淡入和触及可达边界的帧。表中数据衡量 IK 在新步态上的贡献。

| 场景 | IK 前 | IK 后 |
| --- | ---: | ---: |
| 4 m/s 前进后松键，观察 60 帧 | 30.84 cm | 4.48 cm |
| 4 m/s 前进中落地，观察触地起 17 帧 | 24.22 cm | 1.97 cm |

回归同时检查腾空后锚点释放、小腿长度、左右脚着地标记的相位换算、碰墙时步态冻结和过渡中断的姿态连续性。以上漂移值适用于这两条前进轨迹。默认机器人使用前向动作，倒退、横移和斜坡需要单独评估。

完整关卡测试 `tests/gameplay_smoke.cpp` 通过真实输入持续移动、起跳、落地后再松键。程序检查接触信号、进入收步时仍有水平速度以及最终进入 idle。按住移动键落地时，jump_end 实际停留 8 帧（约 0.13 秒）。复现可运行：

```sh
cmake --preset macos-debug -DPICCOLO_BUILD_TESTS=ON
cmake --build build/macos-debug --target PiccoloEditor PiccoloAnimationTests PiccoloGameplaySmoke --parallel 8
ctest --test-dir build/macos-debug -R PiccoloAnimationTests -V
build/macos-debug/tests/PiccoloGameplaySmoke "$PWD/bin/Debug/PiccoloEditor.ini"
```

macOS Debug 和 Release 编辑器均已重新构建。两个配置的 4 个 CTest 目标及完整关卡测试均通过，其中动画目标包含 14 组用例。默认跳跃高度与原玩法测试一致，两次完整运行日志中均未出现 Vulkan validation error。

## 20 斜向步态

2026-11-28。W+A/D 会让角色斜向前进，旧动画输入只保留水平位移长度。模型面向前方播放走跑时，锁脚需要用髋、膝补偿约 45° 的方向差，在交换支撑脚时容易出现扭摆。

Motor 现在把碰撞后的水平位移向量传给动画。AnimationComponent 将它转换到角色局部空间，求出模型前轴（−Y）到行进方向的偏航角。模型沿最短方向转动，响应采用按时间计算的指数衰减，角速度上限为每秒 360°。停下和腾空时保留最后的局部朝向。这个偏航只作用于显示，玩家输入、胶囊和第三人称相机仍以角色自身的朝向为基准。MeshComponent 绘制与足部 IK 使用同一个模型变换，脚趾的世界锚点因此与画面一致。

阅读时从 `MotorComponent::tickPlayerMotor()` 的 horizontal_displacement 开始，再读 `AnimationComponent::updateMeshFacing()`、`getMeshTransform()` 与 `MeshComponent::tick()`。验证见 `testDiagonalGait()`。测试在旋转了 30° 的角色坐标系中以 2 m/s 先向左前、再向右前行进，检查换向角速度、稳定后的朝向及支撑脚漂移。两条轨迹测得的最大水平漂移分别为 0.42 cm 和 0.43 cm。Debug 编辑器构建和 15 组动画用例通过。

## 21 楼梯接地

2026-11-28。默认楼梯由 8 个相邻盒体组成，每级高、深各 0.25 m。旧控制器靠胶囊沿棱边滑动抬升，随后用约 0.055 m 的短扫描判断接地。此前的 60 Hz 复现中，角色直走上楼出现了 8 次离地和 8 次落地。Motor 将失去支撑解释为下落，动画随即切换起跳或落地并释放支撑脚，导致每上一阶都会屈膝。下楼也会因高度超过探测距离而触发下落。

### 实现思路

从 `CharacterController::move()` 读起。角色已经接地并水平受阻时，`tryStepUp()` 依次用完整胶囊检查上方净空、抬高后的水平通路和下方支撑。最大步高为 0.30 m，遇到低顶会按可用净空缩短抬升距离，所有检查通过才接受候选位置。胶囊接触尖锐棱边时，`isTreadEdge()` 在碰撞点内侧用短射线确认同一刚体上的可站立顶面。被拒绝的陡面只允许沿墙侧移，避免水平滑动分量继续把角色顶起来。下楼时，上一帧接地的角色可在步高以内找到下一阶；主动起跳与空中下落沿用原有短探测。

再读 `AnimationComponent::updateGroundHeight()`、`applyFootLocks()` 和 `CameraComponent::tickThirdPersonCamera()`。碰撞体及时跟随踏面，显示模型平滑跟随接地高度，第三人称相机取相同的显示高度。左右脚各自在建立锚点时向下查询踏面，高低差明显时使用各自的地面高度。腾空、真实落地或大幅位置跳变会清掉显示高度滞后。

### 验证结果

- `testStaircase()` 复用默认楼梯的 8 个盒体尺寸和排列。以 2、4 m/s 分别在 30、60、120 Hz 上下楼，共 12 种组合，全部到达目标高度，途中离地帧数为零。修复前，新增测试的首个上楼用例在 30 Hz 出现了 56 个无支撑帧。
- `testStepLimits()` 检查 0.5 m 高台、顶部净空不足的台阶，以及走出高平台后正常离地。已有平台起跳、贴墙下落、滑墙和触顶测试继续通过。
- `tests/gameplay_smoke.cpp` 在默认关卡中实际输入 W+A、W+D，再用 W、S 往返楼梯。整个楼梯区间没有 airborne、just_landed 或跳跃动画状态。Debug 的 60 Hz 读回中，上楼单帧最大高度变化为胶囊 9.17 cm、模型 4.21 cm；下楼分别为 9.18 cm、4.95 cm。该数值来自关卡内一次往返，描述的是峰值。
- 玩法测试中的急停用例改在默认关卡的空走廊内开始，以便区分按键制动和撞墙停止。它仍检查跑跳落地、减速收步以及最后进入 idle。

macOS Debug 和 Release 编辑器均已重新构建。两个配置的 4 个 CTest 目标、上述默认关卡玩法测试均通过，玩法日志中均未出现 Vulkan validation error。

## 22 核心层注释

2026-12-01。开始为第一方 C++ 源码补充中文注释。范围排除 `3rdparty`、`3rd_party` 和 `_generated`，保留外部库及生成文件的原文。本步骤覆盖 `runtime/core` 与 `runtime/platform` 共 38 个文件。

新增 `scripts/add_cpp_comments.py`，用于识别命名空间或类作用域中的类型、直接成员和函数接口，并检查中文注释覆盖。脚本跳过函数体局部变量、预处理宏、行注释和块注释，避免把调用表达式识别成接口。自动生成结果只作为覆盖基线，反射、序列化、日志、路径和数学类型的职责说明经过人工补充，说明了所有权、注册表、JSON 构造、角度单位、矩阵分解及随机分布等实际语义。

阅读核心层时，可先从 `math/transform.h`、`matrix4.h` 和 `quaternion.h` 理解变换约定，再读 `meta/reflection/reflection.h` 与 `meta/serializer/serializer.h`。反射访问器依赖 MetaParser 生成的函数元组，Serializer 通过运行时类型名称选择构造和写入函数。平台层的 `Path` 和 `FileSystem` 为资产管理器提供路径处理和目录枚举。

覆盖检查未发现脚本可识别的未注释类型、直接成员或函数。macOS Debug 编辑器构建成功，4 个 CTest 目标通过。注释修改没有改变运行逻辑。

## 23 资源与玩法注释

本步骤覆盖 `runtime/resource`、Framework、动画、角色、输入和物理模块，共 84 个第一方 C++ 文件。资源结构的注释说明 JSON 字段含义、路径单位和运行时用途。AssetManager 注释说明 ConfigManager、json11 与生成 Serializer 之间的调用关系。

玩法代码重点补充了动画状态机、步态缓存、姿态过渡、足部 IK、Motor 运动数据、胶囊控制器和 Jolt 场景查询。复杂函数内部使用中文说明采样顺序、相位换算、支撑迟滞、世界与模型空间转换、跨台阶三段扫描、墙面滑动和地面吸附。阅读角色运动可按 `InputSystem → MotorComponent → CharacterController → AnimationComponent → Skeleton → MeshComponent` 的顺序进行。

覆盖检查未发现脚本可识别的未注释类型、直接成员或函数。macOS Debug 编辑器构建成功，4 个 CTest 目标通过。注释修改没有改变资源格式或运行逻辑。

## 24 渲染层注释

本步骤覆盖 Engine 入口、GlobalContext、粒子、UI 与 `runtime/function/render`，共 88 个第一方 C++ 文件。RHI 数据结构的注释说明其与底层图形 API 对象、创建参数和同步范围的关系。RHI 接口说明资源创建、命令记录、映射内存、交换链和同步对象的职责。

渲染实现重点补充了 RenderSystem 的交换数据消费流程、RenderPipeline 的 Pass 连接顺序、MainCameraPass 的附件与 subpass 依赖，以及 VulkanRHI 的图像获取、命令提交和交换链重建。后处理 Pass 的注释说明输入附件、输出附件、描述符更新和 push constant 布局。阅读主渲染流程可从 `RenderSystem::tick()` 进入 `RenderPipeline::deferredRender()`，再按 `MainCameraPass::draw()` 的 subpass 顺序查看各 Pass。

覆盖检查未发现脚本可识别的未注释类型、直接成员或函数。macOS Debug 编辑器构建成功，4 个 CTest 目标通过。注释修改没有改变 shader、管线配置或运行逻辑。

## 25 编辑器与工具链注释

本步骤覆盖 Editor、MetaParser 和根目录测试代码，共 54 个第一方 C++ 文件。编辑器注释说明 GLFW 输入如何进入相机、拾取和坐标轴操作，EditorUI 如何通过反射递归展开组件字段，以及文件树和停靠窗口的更新流程。

MetaParser 注释说明 libclang 索引、翻译单元、Cursor 封装、类与字段元数据、Mustache 渲染数据和生成器输出路径。阅读代码生成流程可从 `MetaParser::parse()` 进入 `buildClassAST()`，再查看 ReflectionGenerator 与 SerializerGenerator 如何使用模板。测试代码的函数注释说明各用例覆盖的运行模块。

覆盖检查未发现脚本可识别的未注释类型、直接成员或函数。PiccoloParser、macOS Debug 编辑器和 4 个 CTest 目标构建及运行通过。

## 26 Shader 注释与全工程验证

本步骤覆盖 `engine/shader/glsl` 和 `engine/shader/include` 中的第一方 shader。30 个 shader 入口和公共头文件中的辅助函数均增加中文说明，内容包括顶点空间变换、G-buffer 编解码、GGX BRDF、阴影映射、粒子发射与模拟、Tone Mapping、FXAA、调色、暗角和 UI 合成。G-buffer 与公共结构体字段补充了纹理通道、坐标空间和 CPU/GPU 布局约定。

`mesh_lighting.inl` 的实现注释说明点光源衰减、双抛物面阴影层选择、方向光阴影和 IBL 汇总顺序。新增 `scripts/add_shader_comments.py`，按文件和函数名称检查 shader 入口说明。检查结果为 55 个可识别 shader 函数全部具有中文注释。

最终覆盖检查扫描 `engine/source` 与根目录测试共 264 个第一方 C++ 文件，未发现脚本可识别的未注释类型、直接成员或函数。Debug、Release 均完成 PiccoloParser、PiccoloEditor 和四个 CTest 目标的构建，两个配置的测试全部通过。第三方库和 `_generated` 自动生成文件不在本轮修改范围内。

## 27 注释质量审查

全工程覆盖后再次检查自动生成内容，发现三类问题：多行函数声明会让后续接口被跳过；带 `= true` 或 `= nullptr` 初始化器的成员可能把初始值识别成成员名；`GameEngine` 中的 engine 会与随机数引擎混淆。脚本已改为在分号处结束多行声明，移除成员初始化器后再提取名称，并扩充渲染、资源、物理和工具链词汇。

本步骤重新生成并人工复核字段说明。统一将成员注释写成“保存……”“持有……引用或句柄”或“标记……是否启用”，去除只重复 C++ 标识符的模板句。编辑器输入、EditorUI、反射系统、动画步态、角色控制器、RenderSystem、RenderPipeline、RHI、MainCameraPass、VignettePass 和 MetaParser 等复杂模块保留人工编写的职责、依赖和实现顺序说明。

最终检查扫描 `engine/source` 与 `tests` 共 264 个第一方 C++ 文件，可识别的类型、直接成员和函数均有中文注释。55 个可识别 shader 函数也全部具有中文说明。Debug、Release 均重新构建 PiccoloParser、PiccoloEditor 和四个 CTest 目标，测试全部通过。
