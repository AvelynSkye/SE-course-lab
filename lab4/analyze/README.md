# 实验四分析材料

CppCheck、ChatGPT、ESBMC 目录中的 true_positive.json 与 false_positive.json 是手册要求的直接提交记录，每工具合计 5 条。
fixtures/defect_lab 是故意植入缺陷的源码，JSON 中的 defect_lab/ 路径以 fixtures/ 为基准。它不参与正式项目的构建。
original_project 保存原项目补充抽样，raw_* 和 logs_* 保存工具原始输出。

original_project/CppCheck 的 TP/FP 按整个提交项目（包含 project/tests）核对。Cppcheck 虽将
infra/csv_util.cpp:86 的 ParseId 标为 unusedFunction，但 tests/csv_fuzz_target.cpp 在第 13、15
行调用它，因此该条记录归入 FP；service/activity_service.cpp:789 的 AllActivities 仍归入 TP。
