# 电机转速实验

沿转轴建立一个单自由度理想转子。模型位于 [motor.sdf](../simulation/motor/motor.sdf)。
转子惯量为 0.01 kg·m²，黏性阻尼为 0.02 N·m·s/rad，物理步长为 5 ms。

```text
给定转速 ──→ 速度误差 ──→ PI ──→ 力矩限幅 ──→ Gazebo 转子
               ↑ −                                │
               └───────── 转速反馈 ─────────────────┘
```

连续近似下，动力学为 `J dω/dt = τ − bω`。默认目标为 6 rad/s，稳定时理想力矩为
`0.02 × 6 = 0.12 N·m`。控制器在每次收到关节状态后才更新，实际更新间隔由消息时间戳计算。
[PI 控制节点](../ros_ws/src/motor_lab/src/speed_pi.cpp) 将命令限制在 ±0.40 N·m。

## 观察反馈

第一个宿主机终端启动实验。保留此终端，结束时按 Ctrl+C。

```bash
./docker/docker-run.sh ./scripts/motor.sh
```

第二个宿主机终端可分别观察转速和命令。速度位于第一条消息的 `velocity[0]`，力矩位于第二条消息的 `data`。

```bash
./docker/docker-enter.sh ros2 topic echo /motor/state --once
./docker/docker-enter.sh ros2 topic echo /model/motor/joint/shaft/cmd_force --once
```

## 观察稳态误差

停止第一次实验，再关闭积分项。

```bash
./docker/docker-run.sh ./scripts/motor.sh ki:=0.0
```

在比例增益 0.1 下，稳态满足 `0.1 × (6 − ω) = 0.02 × ω`，因此预期得到 5 rad/s。
重新加入积分后再观察差别。这个模型直接接受理想力矩指令，无法用于验证电压、电流、温升或真实驱动器保护。
