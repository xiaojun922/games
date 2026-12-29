#include "tree.h"
#include <string.h>

/* 04 昆仑镜 · 镜纹解封。判断结构与符文值是否同时对称。 */
static bool mirror(TreeNode *a, TreeNode *b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    if (a->value != b->value) return false;
    return mirror(a->left, b->right) && mirror(a->right, b->left);
}

bool is_symmetric(TreeNode *root) {
    if (!root) return true;
    return mirror(root->left, root->right);
}

/* ---------------- 17 神农鼎 · 照方炼药 ---------------- */
enum { ID_MAX = 256 };

/* 公共参数校验。 */
static int valid_args(const Recipe *recipes, int recipe_count,
                      const Item *inventory, int item_count,
                      int target, int quantity) {
    if (recipe_count < 0 || recipe_count > MAX_ITEMS) return 0;
    if (recipe_count > 0 && !recipes) return 0;
    if (item_count < 0 || item_count > MAX_ITEMS) return 0;
    if (item_count > 0 && !inventory) return 0;
    if (target < 1 || target > ID_MAX || quantity <= 0) return 0;
    for (int i = 0; i < recipe_count; ++i) {
        if (recipes[i].product < 1 || recipes[i].product > ID_MAX ||
            recipes[i].material < 1 || recipes[i].material > ID_MAX ||
            recipes[i].quantity <= 0) return 0;
    }
    for (int i = 0; i < item_count; ++i) {
        if (inventory[i].id < 1 || inventory[i].id > ID_MAX ||
            inventory[i].quantity <= 0) return 0;
    }
    return 1;
}

/* 后序 DFS：材料排在成品之前，得到合成顺序。 */
static void dfs_topo(int u, const Recipe *recipes, const int *mat_head,
                     const int *mat_next, int color[], int order[], int *len) {
    color[u] = 1;
    for (int e = mat_head[u]; e != -1; e = mat_next[e]) {
        int m = recipes[e].material;
        if (!color[m]) dfs_topo(m, recipes, mat_head, mat_next, color, order, len);
    }
    color[u] = 2;
    order[(*len)++] = u;
}

/* 核心需求展开：按 product 先于 material 的拓扑序计算 take/produce/missing。
   返回 1 可炼，0 缺料，-1 中间计算溢出。 */
static int core_expand(const Recipe *recipes, int recipe_count,
                       const Item *inventory, int item_count,
                       int target, int quantity,
                       const int *has_recipe, const int *mat_head, const int *mat_next,
                       int stock[], int demand[], int take[], int produce[], int missing[],
                       int order[], int *len) {
    (void)recipe_count;
    memset(demand, 0, (ID_MAX + 1) * sizeof(int));
    memset(take, 0, (ID_MAX + 1) * sizeof(int));
    memset(produce, 0, (ID_MAX + 1) * sizeof(int));
    memset(missing, 0, (ID_MAX + 1) * sizeof(int));
    memset(stock, 0, (ID_MAX + 1) * sizeof(int));
    for (int i = 0; i < item_count; ++i) stock[inventory[i].id] += inventory[i].quantity;

    int color[ID_MAX + 1] = {0};
    *len = 0;
    dfs_topo(target, recipes, mat_head, mat_next, color, order, len);

    /* 反转后为 product 先于 material 的拓扑序，用于累加需求。 */
    int topo[ID_MAX + 1];
    for (int i = 0; i < *len; ++i) topo[i] = order[*len - 1 - i];

    demand[target] = quantity;
    for (int i = 0; i < *len; ++i) {
        int id = topo[i];
        take[id] = (id == target) ? 0 : (demand[id] < stock[id] ? demand[id] : stock[id]);
        int need = demand[id] - take[id];
        produce[id] = need;
        if (need > 0) {
            if (has_recipe[id]) {
                for (int e = mat_head[id]; e != -1; e = mat_next[e]) {
                    long long add = (long long)recipes[e].quantity * need;
                    if (add > 2147483647LL || (long long)demand[recipes[e].material] + add > 2147483647LL)
                        return -1;
                    demand[recipes[e].material] += (int)add;
                }
            } else {
                missing[id] = need;
            }
        }
    }

    int lacks = 0;
    for (int id = 1; id <= ID_MAX; ++id) if (missing[id] > 0) lacks = 1;
    return lacks ? 0 : 1;
}

/* 建立每个成品的配方材料索引。 */
static void build_index(const Recipe *recipes, int recipe_count,
                        int has_recipe[], int mat_head[], int mat_next[]) {
    for (int id = 1; id <= ID_MAX; ++id) mat_head[id] = -1;
    for (int i = 0; i < recipe_count; ++i) {
        int p = recipes[i].product;
        has_recipe[p] = 1;
        mat_next[i] = mat_head[p];
        mat_head[p] = i;
    }
}

int make_plan(const Recipe recipes[], int recipe_count,
              const Item inventory[], int item_count,
              int target, int quantity, CraftPlan *plan) {
    if (!plan || !valid_args(recipes, recipe_count, inventory, item_count, target, quantity))
        return -1;

    int has_recipe[ID_MAX + 1] = {0}, mat_head[ID_MAX + 1], mat_next[MAX_ITEMS];
    build_index(recipes, recipe_count, has_recipe, mat_head, mat_next);
    if (!has_recipe[target]) return -1;

    int stock[ID_MAX + 1], demand[ID_MAX + 1], take[ID_MAX + 1];
    int produce[ID_MAX + 1], missing[ID_MAX + 1], order[ID_MAX + 1], len;
    int ok = core_expand(recipes, recipe_count, inventory, item_count, target, quantity,
                         has_recipe, mat_head, mat_next,
                         stock, demand, take, produce, missing, order, &len);
    if (ok < 0) return -1;

    plan->consume_count = 0;
    plan->missing_count = 0;
    plan->step_count = 0;
    if (ok == 0) {
        for (int id = 1; id <= ID_MAX; ++id) {
            if (missing[id] > 0) {
                plan->missing[plan->missing_count++] = (Item){id, missing[id]};
            }
        }
        return 0;
    }

    for (int id = 1; id <= ID_MAX; ++id) {
        if (take[id] > 0) plan->consume[plan->consume_count++] = (Item){id, take[id]};
    }
    /* order 为材料先于成品的合成顺序。 */
    for (int i = 0; i < len; ++i) {
        int id = order[i];
        if (produce[id] > 0 && has_recipe[id])
            plan->steps[plan->step_count++] = (Item){id, produce[id]};
    }
    return 1;
}

int max_batch(const Recipe recipes[], int recipe_count,
              const Item inventory[], int item_count, int target, int limit) {
    if (limit < 1 || limit > 1000000000) return -1;
    if (!valid_args(recipes, recipe_count, inventory, item_count, target, 1)) return -1;

    int has_recipe[ID_MAX + 1] = {0}, mat_head[ID_MAX + 1], mat_next[MAX_ITEMS];
    build_index(recipes, recipe_count, has_recipe, mat_head, mat_next);
    if (!has_recipe[target]) return -1;

    int stock[ID_MAX + 1], demand[ID_MAX + 1], take[ID_MAX + 1];
    int produce[ID_MAX + 1], missing[ID_MAX + 1], order[ID_MAX + 1], len;

    /* 二分：能炼 k 份就能炼更少份。 */
    int lo = 0, hi = limit;
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        int ok = core_expand(recipes, recipe_count, inventory, item_count, target, mid,
                             has_recipe, mat_head, mat_next,
                             stock, demand, take, produce, missing, order, &len);
        if (ok == 1) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

/* 17 · 自动配药（选做）。缺口驱动的回溯搜索：仅当某物品需求超过库存时才开炉炼它。 */
static int auto_dfs(const Formula *recipes, int recipe_count,
                    int gap[], int depth, int out[AUTO_STEPS]) {
    int id = -1;
    for (int i = 1; i <= ID_MAX; ++i) {
        if (gap[i] > 0) { id = i; break; }
    }
    if (id == -1) return depth; /* 所有需求都能由库存满足 */
    if (depth >= AUTO_STEPS) return -1;

    for (int r = 0; r < recipe_count; ++r) {
        if (recipes[r].product != id) continue;
        gap[id] -= 1; /* 本炉产出一份 id */
        for (int j = 0; j < 3 && recipes[r].material[j]; ++j)
            gap[recipes[r].material[j]] += 1; /* 每种材料各消耗一份 */
        out[depth] = r;
        int res = auto_dfs(recipes, recipe_count, gap, depth + 1, out);
        if (res >= 0) return res;
        gap[id] += 1;
        for (int j = 0; j < 3 && recipes[r].material[j]; ++j)
            gap[recipes[r].material[j]] -= 1;
    }
    return -1;
}

int auto_plan(const Formula recipes[], int recipe_count,
              const Item inventory[], int item_count, int target, int out[AUTO_STEPS]) {
    if (!recipes || recipe_count < 1 || recipe_count > AUTO_RECIPES || !out ||
        target < 1 || target > ID_MAX || item_count < 0 || (item_count > 0 && !inventory))
        return 0;

    int gap[ID_MAX + 1] = {0};
    for (int i = 0; i < item_count; ++i) {
        if (inventory[i].id < 1 || inventory[i].id > ID_MAX || inventory[i].quantity <= 0)
            return 0;
        gap[inventory[i].id] -= inventory[i].quantity;
    }
    gap[target] = 1; /* 新炼一份目标 */

    int rev[AUTO_STEPS];
    int n = auto_dfs(recipes, recipe_count, gap, 0, rev);
    if (n < 0) return 0;
    /* 回溯得到的是从目标向材料的逆序，反转为实际开炉顺序。 */
    for (int i = 0; i < n; ++i) out[i] = rev[n - 1 - i];
    return n;
}
