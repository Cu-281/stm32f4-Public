# stm32f4-Public / STM32F4 公共库

> **说明 / Note**：本 README 由 AI 生成，并经作者检查，基本符合本工程实际情况；具体接口以代码为准。
> **Note**: this README is AI-generated and reviewed by the author; it broadly matches this project. Refer to the source code for exact APIs.

> 一个与具体业务解耦、可被多个工程复用的 STM32F4 软件基础设施公共库。
> A business-agnostic, reusable STM32F4 software-infrastructure common library.

本仓库把 STM32F4 项目里**可复用的软件基础设施**抽离成独立公共库，涵盖设备驱动的薄封装（`self_HAL`）、通用数据结构与算法（`Software_Algorithms`）、模块/模式/页面管理器（`Managers`），以及 FreeRTOS、CMSIS、STM32 标准外设库等第三方依赖，供上层工程以平级依赖（`..\Public\`）方式引用。

This repository extracts **reusable software infrastructure** from STM32F4 projects into an independent common library: thin driver wrappers (`self_HAL`), generic data structures & algorithms (`Software_Algorithms`), module/mode/page managers (`Managers`), plus third-party dependencies (FreeRTOS, CMSIS, STM32 std periph). It is referenced by upper-level projects as a sibling dependency (`..\Public\`).

---

## 目录结构 / Directory Layout

```
Public/
├── self_HAL/                  # 外设薄封装 / thin peripheral wrappers
│   ├── inc/                   #   SH_gpio / SH_clock / SH_i2c / SH_tim / SH_uart / SH_spi / SH_adc / SH_can / SH_nvic
│   ├── src/stm32f4/           #   STM32F4 实现 / implementations
│   └── commons/               #   公共类型 / common types
├── Software_Algorithms/       # 通用数据结构与算法 / generic data structures & algorithms
│   ├── ControlNode.h          #   控制节点（控制律 + 上下文 + 分频）
│   ├── ControlLink.h          #   控制链路（多节点级联调度）
│   ├── DataFrame.h            #   通用协议帧（组包/拆包/校验）
│   ├── s_Queue.h              #   队列（字节流 / 通用）
│   ├── PrioQueue.h            #   多优先级队列（活跃/冻结调度）
│   ├── soft_WWDG.h            #   软看门狗（延时调度器）
│   ├── pid.h                  #   定点 PID（位置式 / 增量式）
│   └── Servo.h                #   伺服控制（闭环电机参考实现）
├── Managers/                  # 模块管理器 / managers
│   ├── manager.c/.h           #   通用模块注册/切换框架
│   ├── mode_manager.c/.h      #   模式管理器
│   └── page_manager.c/.h      #   页面管理器
├── FreeRTOS/                  # FreeRTOS（第三方依赖 / third-party）
├── public_lib/                # CMSIS + STM32 标准外设库 / CMSIS + std periph
└── README.md
```

---

## 核心模块 / Core Modules

### 1. 控制链路数据流调度器 `ControlLink` / `CtrlNode`

把「控制律」抽象成「节点」（输入数据 + 控制律回调 + 输出缓冲 + 上下文 + 分频），把「串级结构」抽象成「链路」，`CtrlLink_Update` 按各自分频周期推进。节点之间通过共享缓冲区传递数据，实现级联（如角度环输出 → 角速度环目标）。

### 2. 自研 I2C 中间件 `I2C_Driver`

（注：`I2C_Driver` 位于上层工程的 `Hardwares/`，本库提供其依赖的 `DataFrame` / `s_Queue` / `soft_WWDG` / `self_HAL` 的 `SH_i2c`。）

### 3. 软看门狗延时调度器 `soft_WWDG`

不只是看门狗——可用于一切需要延时执行的任务。基于时基回调 + 超时回调，支持单次（`SINGLE`）与循环（`LOOP`）触发，轻量位图轮询。

### 4. 数据帧引擎 `DataFrame` 与队列 `s_Queue` / `PrioQueue`

- `DataFrame`：通用协议帧组包/拆包，帧头/帧尾/数据数/校验任意组合（`SendMask`），三种校验（SUM8/XOR8/CRC8）。
- `s_Queue`：字节流队列与通用队列。
- `PrioQueue`：带「活跃/冻结」周期调度的多优先级队列，防高优先级饿死低优先级。

### 5. 定点 PID `pid`

位置式 + 增量式，带积分限幅与输出限幅，`shift` 支持定点缩放。

### 6. 模块管理器 `Manager` / `mode_manager` / `page_manager`

模块（init/refresh/exit 或 init/update/exit）注册与切换框架，用于按键切换多模式、多调试页。

### 7. 外设薄封装 `self_HAL`（`SH_*`）

时钟/GPIO/I2C/TIM/UART/SPI/ADC/CAN/NVIC 的薄封装，配合上层工程的 `*_RecommandHWConfig.h` 提供推荐默认配置。

---

## 许可 / License

本仓库采用 [MIT License](https://opensource.org/licenses/MIT)，可自由复用、修改、分发及商用，仅需保留版权声明。

This repository is licensed under the [MIT License](https://opensource.org/licenses/MIT) — free to use, modify, distribute, and use commercially, provided the copyright notice is retained.
