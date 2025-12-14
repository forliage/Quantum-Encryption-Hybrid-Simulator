# Quantum Encryption Hybrid Simulator (PQC & QKD)

这是一个在 Debian 环境下构建的混合量子安全模拟系统。本项目旨在演示当前应对量子威胁的两大主流技术路线：**后量子密码 (PQC)** 与 **量子密钥分发 (QKD)**。

本项目完全从零构建，不依赖任何外部加密库（如 OpenSSL 或 liboqs），核心数学运算使用 **C 语言** 与 **x86_64 汇编** 混合实现，量子物理过程使用 **C++** 模拟，数据分析与可视化使用 **Python**。

## 项目特性

### 1. 后量子密码 (PQC) - 软件层防御
*   **算法核心**：基于 **Ring-LWE** (环学习误差) 问题，模拟 NIST FIPS 203 (ML-KEM/Kyber) 的核心逻辑。
*   **混合编程**：
    *   **C 语言**：实现密钥生成 (KeyGen)、封装 (Encaps) 和解封装 (Decaps)。
    *   **Assembly (AT&T)**：手写 x86_64 汇编实现高性能多项式模加法 (`(a + b) % 3329`)。
*   **安全特性**：实现了恒定时间 (Constant-Time) 比较逻辑，防御时序侧信道攻击。

### 2. 量子密钥分发 (QKD) - 物理层防御
*   **协议**：模拟 **BB84** 协议。
*   **物理模拟器**：使用 C++ 对象模拟光子的量子态（基与偏振）。
*   **攻击模型**：实现了中间人攻击 (Man-in-the-Middle) 和量子态塌缩机制。
*   **指标分析**：计算量子误码率 (QBER) 与窃听者 (Eve) 活动强度的线性关系。

---

## 文件结构

```text
quantum_project/
├── Makefile                // 自动化编译脚本
├── README.md               // 项目说明文档
├── src/
│   ├── asm_math.S          // [Asm] x86_64 汇编优化的模运算
│   ├── pqc_core.h          // [C] PQC 头文件定义
│   ├── pqc_core.c          // [C] LWE 核心算法 (KeyGen, Encaps, Decaps)
│   ├── qkd_sim.hpp         // [C++] QKD 类定义
│   ├── qkd_sim.cpp         // [C++] BB84 协议模拟与光子传输逻辑
│   └── utils.c             // [C] 基础工具 (PRNG, Constant-time ops)
├── tests/
│   └── main_test.cpp       // [C++] 综合测试入口与数据导出
└── viz/
    └── plot_results.py     // [Python] 结果可视化脚本
```

---

## 🛠️ 构建与运行 (Debian)

### 1. 环境准备
确保系统已安装必要的编译器和 Python 环境：

```bash
sudo apt update
sudo apt install build-essential gcc g++ python3-full python3-venv git make
```

### 2. 编译模拟器
在项目根目录下执行 `make`。这将自动汇编 `.S` 文件，编译 C/C++ 代码并链接。

```bash
make
```

### 3. 运行核心程序
运行生成的可执行文件。程序将执行 PQC 密钥协商测试，并模拟不同窃听强度下的 QKD 传输，最终生成 `qkd_results.csv` 数据文件。

```bash
./quantum_sim
```

**预期输出示例：**
```text
=== Testing PQC (Lattice-based LWE) ===
[Alice] Generated Keys.
[Bob] Encapsulated Shared Secret.
[Alice] Decapsulated Ciphertext.
Shared Secret Match: YES
---------------------------------------
=== Testing QKD (BB84 Simulation) ===
Eve Rate: 0 | Sifted: 2480 | Errors: 26 | QBER: 0.0104
...
Eve Rate: 0.5 | Sifted: 2510 | Errors: 650 | QBER: 0.258
...
Data saved to qkd_results.csv
```

---

## 数据可视化

我们使用 Python 生成 QBER (量子误码率) 趋势图。脚本会自动配置清华镜像源以加速依赖下载。

### 1. 设置虚拟环境
```bash
# 创建虚拟环境
python3 -m venv .venv

# 激活环境
source .venv/bin/activate

# 配置 pip 使用清华镜像源 (TUNA)
pip config set global.index-url https://pypi.tuna.tsinghua.edu.cn/simple

# 安装绘图依赖
pip install matplotlib pandas
```

### 2. 生成图表
确保你已经运行过 `./quantum_sim` 并生成了 `qkd_results.csv`。

```bash
python3 viz/plot_results.py
```

执行成功后，目录下将生成 **`qkd_viz.png`**。该图展示了随着窃听者 (Eve) 攻击频率的增加，系统误码率如何线性上升并突破 11% 的安全阈值。

---

## 技术细节说明

### PQC 实现细节
*   **模数 q=3329**：这是 Kyber 标准使用的素数，有利于 NTT (数论变换) 优化。
*   **汇编优化**：`src/asm_math.S` 演示了如何绕过 C 编译器，直接操作 CPU 寄存器进行向量加法和条件减法，这是高性能密码学库的常见优化手段。
*   **LWE 噪声**：模拟了 Centered Binomial Distribution (CBD) 噪声采样，这是保证格密码安全性的数学基础。

### QKD 模拟原理
*   **塌缩原理**：代码模拟了海森堡测不准原理。当 Eve 使用错误的基 (Basis) 测量光子时，光子状态发生随机改变。
*   **BB84 流程**：完全复现了 `制备 -> 传输 -> 测量 -> 筛选 (Sifting) -> 误码估算` 的标准流程。

---

## 免责声明

本项目仅供**教学与研究使用**。
1.  其中的 PRNG (伪随机数生成器) 基于简单的 Xorshift 算法，**不可**用于生产环境的密钥生成。
2.  QKD 部分是软件模拟，无法利用真实的量子物理信道，仅用于验证协议逻辑。
3.  侧信道防御代码仅为逻辑演示，未经过严苛的硬件抗泄露测试。