# Control Learning

用 C++20 写控制算法，在 Python 中检查模型，再通过 ROS 2 和 Gazebo 做闭环仿真。
两台 Ubuntu PC 各自在本地 SSD 保存仓库、镜像和编译缓存，移动硬盘用于迁移离线归档。

## 第一次运行

从本项目根目录执行。已有 `control-sim:jazzy-v1.0` 镜像时直接运行检查。

```bash
./docker/docker-run.sh ./scripts/check.sh
```

检查会编译算法库的测试和 ROS 2 节点，输出小车阶跃曲线，然后启动无窗口 Gazebo，
验证转子达到 6 rad/s 并在 ±2% 内连续保持至少 0.5 秒仿真时间。检查结束会关闭仿真。
首次检查完成后可单独运行以下实验。

| 操作 | 宿主机命令 |
| --- | --- |
| 编译 C++20、运行单测、构建 ROS 工作空间 | `./docker/docker-run.sh ./scripts/build.sh` |
| 小车 PD 采样实验 | `./docker/docker-run.sh ./scripts/cart.sh` |
| 电机 PI 仿真，无窗口 | `./docker/docker-run.sh ./scripts/motor.sh` |
| 桌面软件渲染 | `./docker/docker-run.sh --gui ./scripts/motor.sh gui:=true` |
| 桌面 NVIDIA 渲染 | `./docker/docker-run.sh --nvidia ./scripts/motor.sh gui:=true` |
| 进入新的交互终端 | `./docker/docker-run.sh` |
| 仿真运行时，从另一终端查看反馈 | `./docker/docker-enter.sh ros2 topic echo /motor/state --once` |

按 Ctrl+C 关闭仿真。默认只运行一个名为 `control-learning` 的临时容器。
在交互终端中执行 `source ros_ws/install/setup.bash` 可使用已编译的 ROS 包。
修改 C++ 或新增文件后重新运行构建脚本。仅修改代码时无需重建镜像。

## 构建和迁移

[Dockerfile](docker/Dockerfile) 基于 Ubuntu 24.04 和 ROS 2 Jazzy，含 Gazebo Harmonic、
ros_gz、ros2_control、gz_ros2_control、RViz2、GCC、CMake、Eigen、GDB、Python 3、
NumPy、SciPy、Matplotlib、python-control、pyserial 和 can-utils。
[版本搭配说明](https://gazebosim.org/docs/harmonic/ros_installation/)

如需从头构建，任选一个命令。第二种仅在本次构建时使用中科大软件镜像站。

```bash
./docker/docker-build.sh
APT_MIRROR=https://mirrors.ustc.edu.cn ./docker/docker-build.sh
```

要转移到另一台 x86_64 电脑，先在本机归档。导出脚本拒绝覆盖已有文件。

```bash
mkdir -p images
./docker/docker-save.sh images
```

复制 `images/control-sim-jazzy-v1.0-amd64.tar.gz` 和同名的 `.sha256` 到移动硬盘。
在另一台装有 Docker 的电脑上同步本仓库，在仓库根目录运行以下命令。把示例路径替换为实际归档路径。

```bash
./docker/docker-load.sh /path/to/control-sim-jazzy-v1.0-amd64.tar.gz
./docker/docker-run.sh ./scripts/check.sh
```

镜像归档保存依赖，项目源码另用 Git 同步。使用本地 Linux 文件系统编译，保留脚本可执行位。
`build/`、`ros_ws/{build,install,log}/`、`results/`、`images/` 均已忽略。
镜像中的工作目录是 `/work`，启动脚本只挂载开发目录和根 CMake 文件。
退出主终端后容器的临时家目录会清空，挂载目录中的源码和结果会保留。

如果要使用首次交付的离线源码快照，可把 `images/` 中的两个压缩包和两个校验文件复制到移动硬盘。
在第二台电脑的归档目录执行以下命令。请使用尚不存在的本地项目目录，避免覆盖已有源码。

```bash
sha256sum -c control-learning-source-v1.0.tar.gz.sha256 &&
    mkdir ~/Control-Learning &&
    tar -xzf control-learning-source-v1.0.tar.gz -C ~/Control-Learning &&
    ~/Control-Learning/docker/docker-load.sh control-sim-jazzy-v1.0-amd64.tar.gz &&
    ~/Control-Learning/docker/docker-run.sh ./scripts/check.sh
```

快照只包含这次交付的源文件，后续修改请单独同步。

图形模式使用 X11 或 XWayland，需要宿主机提供 `xauth`。NVIDIA 模式还需要每台 PC
分别安装兼容显卡驱动并配置 [NVIDIA Container Toolkit](https://docs.nvidia.com/datacenter/cloud-native/container-toolkit/latest/install-guide.html)。
可用 `./docker/docker-run.sh --nvidia glxinfo -B` 查看渲染器。若不可用，先用 `--gui` 或无窗口模式。
默认不暴露宿主机串口、CAN 或其他控制硬件。

## 仓库结构

| 路径 | 内容 |
| --- | --- |
| [algorithms/](algorithms/) | 仅依赖 C++20 标准库的 PID 和平面两连杆模型 |
| [examples/](examples/) 和 [python/](python/) | C++ 离线仿真和 Python 理论曲线 |
| [ros_ws/src/motor_lab/](ros_ws/src/motor_lab/) | ROS 2 转速控制节点、启动文件和 Gazebo 桥接 |
| [simulation/motor/](simulation/motor/) | 可以离线运行的单轴转子模型 |
| [simulation/arm/](simulation/arm/) 和 [simulation/wheel_leg/](simulation/wheel_leg/) | 机械臂和轮腿机器人的建模约定与算例 |
| [platforms/](platforms/) | 实物驱动、工具链与硬件适配边界 |
| [tests/](tests/) 和 [scripts/](scripts/) | 算法测试、仿真验收与运行入口 |

## 从哪里开始改

1. 编辑 [cart.cpp](examples/cart.cpp)，把采样周期从 0.05 改为 0.01 秒，重跑小车实验。
   比较 `results/cart.png` 中的采样点和连续模型，原始数据在 `results/cart.csv`。
2. 电机示例用理想力矩源驱动带黏性阻尼的转子，忽略电流环、驱动器延迟和摩擦非线性。
   [C++ 节点](ros_ws/src/motor_lab/src/speed_pi.cpp) 根据仿真时间戳计算采样周期，
   从 `/motor/state` 读取角速度，向 `/model/motor/joint/shaft/cmd_force` 输出力矩。
   参照[电机实验步骤](docs/motor.md)比较 P 和 PI 的稳态误差。

   ```bash
   ./docker/docker-run.sh ./scripts/motor.sh target:=4.0 kp:=0.08 ki:=0.20
   ```

3. 机械臂和轮腿实验先从 [两连杆算例](tests/core_test.cpp) 开始。完整机构模型需要真实的
   连杆、关节和惯量数据。接板前请阅读[实物适配说明](platforms/README.md)。

仅测试独立算法时，可以在装有 CMake 3.20+ 和 C++20 编译器的宿主机执行以下命令。
使用单独构建目录，避免容器路径与宿主机路径混用。

```bash
cmake -S . -B build/host -DBUILD_EXAMPLES=OFF
cmake --build build/host
ctest --test-dir build/host --output-on-failure
```
