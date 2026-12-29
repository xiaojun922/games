# 数据结构课程设计 · 综合应用2：轩辕剑3-天之痕-模拟

按课程提供的框架，完成 10 个模块共 18 道题的 C 语言实现（含两道选做）。

## 目录与题目对应

| 模块 | 题号 | 内容 |
| --- | --- | --- |
| `linked_list/` | 01 02 03 10 14 | 封面选章、初得宝物、行囊用药、保存进度、并肩作战 |
| `queue/` | 05 | 如影随形（循环队列） |
| `stack/` | 06 07 11 | 客栈十二级（递归）、山路四十级（循环）、未了的心愿 |
| `tree/` | 04 17 | 昆仑镜·镜纹解封、神农鼎·照方炼药（含选做自动配药） |
| `graph/` | 09 | 赶往祭场（BFS 最短路） |
| `sort/` | 08 13 | 听天由命（Fisher-Yates）、谁在前面（插入排序） |
| `search/` | 12 | 公山梦的游戏（猜数字） |
| `intel/` | 15 | 斥候密报（散列表） |
| `memo/` | 16 | 往事如烟（行记对白检索） |
| `road/` | 18 | 来时路（含选做 90 秒剪辑） |

各模块中 `*.c` 为实现，`*.h` 为接口，`test_*.c` 为课程提供的测试；`check.c`、`test.h` 为公共测试入口。

## 编译与测试

```sh
gcc -std=c11 -O2 check.c \
  linked_list/linked_list.c linked_list/test_linked_list.c \
  queue/queue.c queue/test_queue.c \
  stack/stack.c stack/test_stack.c \
  tree/tree.c tree/test_tree.c \
  graph/graph.c graph/test_graph.c \
  sort/sort.c sort/test_sort.c \
  search/search.c search/test_search.c \
  intel/intel.c intel/test_intel.c \
  memo/memo.c memo/test_memo.c \
  road/road.c road/test_road.c \
  -lm -o check_all
./check_all
```

选做题：

```sh
./check_all 17 --auto   # 自动配药
./check_all 18 --cut    # 90 秒剪辑
```
