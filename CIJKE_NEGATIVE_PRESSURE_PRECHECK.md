# CIJKE 负压风扇合入前代码核查记录

记录日期：2026-07-10

核查对象：`C:\Users\lucky\Desktop\CIJKE\pro_go\1-LED Blink Demo`

本次仅做只读核查，未修改 CIJKE。

## 关键结论

CIJKE 中已经存在一套负压风扇测试逻辑，且安全参数与 BASE-TEST 当前保守基线一致：

- 默认占空比：5%。
- 默认脉冲时长：100ms。
- 占空比限制：5% 到 10%。
- 脉冲时长限制：100ms 到 300ms。
- 输出引脚：P33 / P3.3。
- 上电初始化：`vacuum_fan_test_init()` 将 P3.3 配为推挽输出并输出 OFF。
- 触发函数：`vacuum_fan_test_fire_once()`。

## 已发现的 CIJKE 代码位置

### `MDK\control.c`

已存在：

- `#define VACUUM_FAN_PWM_PERIOD_US 10000UL`
- `#define VACUUM_FAN_CTRL_PIN P33`
- `uint8 vacuum_fan_test_duty_percent = 5`
- `uint16 vacuum_fan_test_pulse_ms = 100`
- `vacuum_fan_test_init()`
- `vacuum_fan_test_fire_once()`

保护逻辑：

- 如果 `pwm_state != 0`，则拒绝触发并保持风扇 OFF。
- 占空比小于 5 时夹到 5。
- 占空比大于 10 时夹到 10。
- 时长小于 100ms 时夹到 100ms。
- 时长大于 300ms 时夹到 300ms。
- 脉冲结束后强制 OFF。

### `MDK\control.h`

已声明：

- `extern uint8 vacuum_fan_test_duty_percent`
- `extern uint16 vacuum_fan_test_pulse_ms`
- `extern uint8 vacuum_fan_test_last_result`
- `void vacuum_fan_test_init(void)`
- `bit vacuum_fan_test_fire_once(void)`

### `MDK\menu.c`

在 `display_submenu_charge_debug(uint8 key_press)` 中已经接入：

- 收到 `KEY_EVENT_RUN_TOGGLE` 时调用 `vacuum_fan_test_fire_once()`。
- 可调 `FAN_DUTY`，范围被限制到 5 到 10。
- 可调 `FAN_MS`，范围被限制到 100 到 300。
- 屏幕提示包含 `HOLD P70=FIRE`。
- 结果显示包括 `VFIRE`、`VLOCK`、`VOFF`。

### `USER\src\main.c`

已发现 charge debug 页面入口：

- 一处为 `case 13: display_submenu_charge_debug(key_value);`
- 另一处为 `case 12: display_submenu_charge_debug(key_value);`

同时 `menu_sign = 14`。

这说明当前 `main.c` 中存在两套菜单分支痕迹，必须实机确认实际编译运行的是哪一段逻辑。

## 当前风险点

### 1. P70 语义冲突

CIJKE 中 P70 已用于：

- 翻页/上一页。
- 长按 RUNSTOP 切换。
- 在 charge debug 页面通过 `KEY_EVENT_RUN_TOGGLE` 触发负压风扇测试。

代码中已有保护：当 `key_mode == 13` 时，长按 P70 不切换 `pwm_state`，而是交给页面逻辑触发风扇。

风险：如果实际运行页面编号是 12 而不是 13，`key_mode != 13` 保护可能失效，长按 P70 可能同时触发 RUNSTOP 切换语义。

### 2. 菜单页号存在历史分支痕迹

已看到：

- `menu_sign = 14`
- 一套分支中 charge debug 是 `case 13`
- 另一套分支中 charge debug 是 `case 12`

进一步核查 `USER\src\main.c` 后确认：

- 当前启用的是 `#if 1` 分支。
- 当前实际运行分支中 charge debug 是 `case 13`。
- `case 12: display_submenu_charge_debug(key_value)` 位于 `#if 0` 历史分支中。

因此当前实际运行路径与 `control.c` 中 `key_mode != 13` 的保护条件一致。该项不再视为当前阻塞，但仍建议保留记录，避免后续切换历史分支时误用。

### 3. P33 多功能复用需要保持冻结

库文件中 P33 也可用于：

- `PWMB_CH3_P33`
- `PWMA_CH4N_P33`
- `IIC4_SDA_P33`
- `SPI_CH4_MISO_P33`
- `INT1_P33`

当前项目核查未发现业务代码把 P33 用作这些外设，但合入后必须避免再次把 P33 初始化为 IIC/SPI/外部中断/PWM 外设。

### 4. charge 页面仍混有原 charge 调试参数

`display_submenu_charge_debug()` 同时显示/调整：

- `adc_vbat_tar`
- `encoder_charge_element_vbat_tar`
- `charge_pwm_open_val`
- `FAN_DUTY`
- `FAN_MS`

建议后续把负压测试项明确标识为风扇测试，不要把 `charge` 变量理解成负压控制本体。

## 建议下一步

进入 CIJKE 实机验证前，先做一个最小确认计划：

1. 保持当前 `#if 1` 分支，不切换到 `#if 0` 历史分支。
2. 保持 charge debug 页编号为 `case 13`。
3. 保持默认参数为 5% / 100ms。
4. 保持 `pwm_state != 0` 时拒绝触发的保护。
5. 编译通过后，不接风扇，先做空载 P21/P22 验证。
6. 再按 BASE-TEST 的安全流程走替代负载和风扇最小脉冲。

## 是否可以直接接风扇跑 CIJKE

不建议。

虽然 CIJKE 已经有接近可用的负压风扇测试逻辑，且当前实际运行分支的菜单页号与 P70 保护条件一致，但仍应按合入前验证流程执行：

1. 先编译。
2. 空载上电。
3. 确认默认 OFF。
4. 替代负载验证。
5. 最后风扇 `5% / 100ms` 单次验证。

## CIJKE 最小实机验证结果

记录日期：2026-07-10

已完成以下流程，结果正常：

1. 打开 CIJKE 工程，编译并下载。
2. 风扇先不接。
3. 上电后翻到 charge debug 页，屏幕显示 `FAN_DUTY`、`FAN_MS`、`HOLD P70=FIRE`。
4. 确认默认参数为 `FAN_DUTY = 5`、`FAN_MS = 100`。
5. 不接风扇，测得 P21-P22 默认约为 0V。
6. 使用 1kΩ/2.2kΩ 替代负载做一次 P70 长按触发，结果正常。
7. 替代负载通过后接入风扇，执行 `5% / 100ms` 单次触发，结果正常。

结论：

- CIJKE 中已有负压风扇测试逻辑可在保守基线下安全触发。
- charge debug 页、P70 长按触发、P33 输出、自动 OFF 逻辑在最小实机验证中通过。
- 该结果只代表 `5% / 100ms` 单次触发通过，不代表已完成整车吸附或连续运行验证。

建议下一步：

- 做 `5% / 100ms` CIJKE 连续 5 次间隔触发验证。
- 每次间隔至少 10 秒。
- 每次后检查 D5/Q2、电池、线材和风扇停止状态。

## CIJKE 5% / 100ms 连续触发验证结果

记录日期：2026-07-10

配置：

- `FAN_DUTY = 5`
- `FAN_MS = 100`
- charge debug 页长按 P70 触发
- 每次触发间隔约 10 秒

连续 5 次结果：

- 第 1 次：自动停止，D5/Q2 不发热，电池/线材正常。
- 第 2 次：自动停止，D5/Q2 不发热，电池/线材正常。
- 第 3 次：自动停止，D5/Q2 不发热，电池/线材正常。
- 第 4 次：自动停止，D5/Q2 不发热，电池/线材正常。
- 第 5 次：自动停止，D5/Q2 不发热，电池/线材正常。

结论：

- CIJKE 已完成负压风扇 `5% / 100ms` 最小安全触发验收。
- 当前可确认 CIJKE 中的 charge debug 页、P70 长按触发、P33 输出、自动 OFF、热风险和电源风险均通过最小安全验证。
- 该结论不等于完成整车吸附性能验证，也不等于允许直接提高占空比或长时间运行。

收口建议：

- 暂停继续加大负压风扇测试强度。
- 保留 `5% / 100ms` 作为 CIJKE 当前安全默认值。
- 后续进入整车联动前，先完成第二阶段按键/菜单验收，避免负压测试入口和行车状态机互相干扰。
