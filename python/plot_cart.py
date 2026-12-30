"""比较采样控制与相同增益下的连续控制。无需图形桌面。"""
from pathlib import Path

import control as ct
import matplotlib.pyplot as plt
import numpy as np

out = Path("results")
data = np.genfromtxt(out / "cart.csv", delimiter=",", names=True)
kp, kd = data["kp"][0], data["kd"][0]
dt = data["time"][1] - data["time"][0]

# 由 x'' = Kp (r - x) - Kd x' 得到闭环传递函数 X(s)/R(s)。
system = ct.tf([kp], [1, kd, kp])
t, x = ct.step_response(system, np.linspace(0, data["time"][-1], 1001))
sim = data["position"]
print(f"连续控制超调量 {max(0, x.max()-1):.1%}，采样控制超调量 {max(0, sim.max()-1):.1%}")

fig, ax = plt.subplots(figsize=(8, 4.5), layout="constrained")
ax.axhline(1, color="#64748b", linestyle="--", linewidth=1, label="Target")
ax.plot(t, x, color="#165c97", linewidth=2, label="Continuous (Python)")
ax.plot(data["time"], sim, "o", ms=3.5, color="#d05725", label=f"Sampled (C++, {dt*1000:g} ms)")
ax.set(title=f"Cart position   /   Kp = {kp:g}, Kd = {kd:g}", xlabel="Time (s)", ylabel="Position (m)")
ax.set_xlim(0, t[-1])
ax.grid(alpha=0.2)
ax.legend(loc="lower right")
fig.savefig(out / "cart.png", dpi=160)
