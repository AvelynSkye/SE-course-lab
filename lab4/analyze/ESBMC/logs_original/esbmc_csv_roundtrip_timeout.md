# CSV 往返性质验证尝试记录

## 命令

```powershell
& 'C:\Users\zzzzz\.local\share\esbmc-8.8\release\bin\esbmc.exe' `
  'C:\Users\zzzzz\AppData\Local\Temp\esbmc_proj\harness\harness_csv_single.cpp' `
  -I 'C:\Users\zzzzz\AppData\Local\Temp\esbmc_proj' `
  --std=c++17 --unwind 10 --z3
```

另用单对具体输入 `("\"", "\n")` 的最小 harness 重复尝试。

## 结果

- 两次运行均在 180 秒内未返回，手动终止；
- 未得到 PASS/FAIL 结论，记为 **UNKNOWN（超时）**；
- 不是项目断言失败，也不构成缺陷证据。

## 原因分析

1. `SplitCsv`/`JoinCsv` 基于 `std::string`、`std::vector<std::string>`，ESBMC 8.8 的字符串模型会生成大量数组/字符串约束；
2. 即使输入为具体值，字符串库内部的复制、查找、下标检查仍产生数万条验证条件；
3. 当前 ESBMC 发行版仅内置 Z3，缺少更适合位向量/数组求解的 Boolector/Bitwuzla 后端；
4. 使用 `--no-unwinding-assertions` 可避免库循环告警，但不能降低求解规模。

## 处理方式

- 报告中明确标记为 UNKNOWN，不据此判定项目通过或失败；
- `Trim`、`ParseBoolValue` 等标量函数已单独验证通过；
- CSV 编解码的正确性建议用属性测试/单元测试补充，或改用对字符串支持更好的验证工具。

## 复现

```powershell
& 'C:\Users\zzzzz\.local\share\esbmc-8.8\release\bin\esbmc.exe' `
  '<project>\analysis\formal_verification\harness\harness_csv_single.cpp' `
  -I '<project>' --std=c++17 --unwind 10 --z3
```
