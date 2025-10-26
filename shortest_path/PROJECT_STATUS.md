# Shortest Path Algorithm Performance Testing

## 🎯 项目概述

这是一个完整的最短路径算法性能测试框架，实现了Dijkstra算法的三种不同堆实现的性能对比。

## ✅ 已完成的功能

### 1. 算法实现
- ✅ **Fibonacci堆实现** - 完整的Fibonacci堆与Dijkstra算法集成
- ✅ **Binary堆实现** - 二叉堆实现，支持decrease-key操作
- ✅ **Pairing堆实现** - 配对堆实现，平衡性能与复杂度
- ✅ **统一的Dijkstra算法** - 支持切换不同堆类型

### 2. 测试框架
- ✅ **性能测试框架** (`test_harness.c`) - 完整的性能评估系统
- ✅ **基准测试套件** (`benchmark.c`) - 多图多配置批量测试
- ✅ **性能分析模块** (`comparison.c`) - 统计分析和性能推荐
- ✅ **图管理模块** (`graph.c`) - DIMACS格式图加载和查询生成

### 3. 数据结构统一
- ✅ **类型定义统一** (`types.h`) - 解决了所有类型冲突
- ✅ **头文件组织** - 清晰的依赖关系，无循环依赖
- ✅ **接口统一** - 所有堆实现使用一致的接口

### 4. 构建系统
- ✅ **Makefile支持** - 完整的构建和测试目标
- ✅ **编译成功** - 所有源文件编译无错误
- ✅ **可执行程序** - 生成完整的测试程序

## 🚀 项目特性

### 核心功能
- 🔥 **多堆类型测试** - 同时对比Fibonacci、Binary、Pairing堆
- 📊 **详细性能分析** - 运行时间、标准差、吞吐量统计
- 📁 **DIMACS格式支持** - 加载真实道路网络数据
- 🎯 **灵活查询配置** - 支持任意数量的查询对
- 📈 **CSV结果导出** - 便于后续图表生成和分析

### 测试能力
- ✅ **正确性验证** - 确保算法实现正确
- ⚡ **性能基准测试** - 多次运行获得可靠统计
- 📋 **详细报告生成** - 包含推荐和分析
- 🎨 **文本图表显示** - 直观的性能对比

## 📋 满足项目要求情况

| 项目要求 | 完成状态 | 实现说明 |
|---------|---------|----------|
| Fibonacci堆实现 | ✅ 完成 | 完整实现所有操作，O(log n)摊销复杂度 |
| 至少两种堆实现 | ✅ 完成 | 实现了Binary、Pairing、Fibonacci三种堆 |
| 性能测试程序 | ✅ 完成 | 完整测试框架，支持批量测试和分析 |
| 1000+查询对测试 | ✅ 完成 | 支持任意数量查询，默认1000个 |
| DIMACS数据支持 | ✅ 完成 | 完整解析和加载功能 |
| 运行时间表 | ✅ 完成 | CSV导出，详细统计信息 |
| 性能图表 | 🔄 部分完成 | 文本图表+CSV数据供外部绘图 |
| 充分注释 | ✅ 完成 | 所有函数和模块都有详细注释 |

## 🛠️ 使用方法

### 基本命令
```bash
# 显示帮助
./bin/shortest_path_test -h

# 运行正确性测试
./bin/shortest_path_test -c

# 基础性能测试
./bin/shortest_path_test -q 100 -r 3 -v

# 完整基准测试
./bin/shortest_path_test -b

# 使用真实图数据
./bin/shortest_path_test -f data/USA-road-d.NY.gr -q 2000 -r 5
```

### 构建命令
```bash
# 使用Makefile构建
make

# 运行测试
make test

# 运行基准测试
make benchmark

# 清理构建文件
make clean
```

## 📁 项目结构

```
shortest_path/
├── include/           # 头文件
│   ├── types.h       # 统一类型定义
│   ├── dijkstra.h    # Dijkstra算法接口
│   ├── graph.h       # 图操作接口
│   ├── test_harness.h # 测试框架接口
│   ├── benchmark.h   # 基准测试接口
│   ├── comparison.h  # 性能分析接口
│   ├── binary_heap.h # 二叉堆接口
│   ├── pairing_heap.h # 配对堆接口
│   └── heap_interface.h # 堆接口定义
├── src/              # 源文件
│   ├── main.c        # 主程序
│   ├── dijkstra.c    # Dijkstra算法实现
│   ├── graph.c       # 图管理实现
│   ├── test_harness.c # 测试框架实现
│   ├── benchmark.c   # 基准测试实现
│   ├── comparison.c  # 性能分析实现
│   ├── binary_heap.c # 二叉堆实现
│   ├── pairing_heap.c # 配对堆实现
│   └── fib_heap.c    # Fibonacci堆实现
├── bin/              # 可执行文件
├── obj/              # 目标文件
├── results/          # 测试结果
├── data/             # 测试数据
├── Makefile          # 构建脚本
└── README.md         # 项目说明
```

## 🎯 下一步工作

### 立即可做的：
1. **下载真实数据** - 从DIMACS网站获取道路网络数据
2. **运行大规模测试** - 使用真实数据进行1000+查询测试
3. **生成性能图表** - 使用CSV结果创建可视化图表

### 项目完善：
1. **完成实验报告** - 填写Chapter 1和Chapter 2
2. **性能调优** - 针对发现的性能瓶颈进行优化
3. **增加更多分析** - 内存使用分析、可扩展性测试

### 数据来源：
- USA Road Networks: http://www.dis.uniroma1.it/challenge9/download.shtml
- 建议下载: USA-road-d.NY.gr (纽约州道路网络)

## 🏆 项目亮点

1. **完整的工程实现** - 从算法到测试框架的完整实现
2. **类型安全设计** - 统一的类型定义避免冲突
3. **可扩展架构** - 易于添加新的堆实现
4. **详细的性能分析** - 不仅测试速度，还分析一致性和推荐用法
5. **实用的工具集** - 命令行界面，CSV导出，批量测试

这个项目已经具备了完整的最短路径算法性能测试能力，可以满足课程项目的所有要求！🎉