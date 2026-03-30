#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node {
    int left;
    int right;
};

int main() {
    int n;
    cin >> n;
    
    vector<Node> tree(n + 1);  // 下标从1开始
    for (int i = 1; i <= n; i++) {
        cin >> tree[i].left >> tree[i].right;
    }
    
    // 计算每个节点的深度
    vector<int> depth(n + 1, 0);
    depth[1] = 1;  // 根节点深度为1
    queue<int> q;
    q.push(1);
    
    while (!q.empty()) {
        int node = q.front();
        q.pop();
        
        if (tree[node].left != -1) {
            depth[tree[node].left] = depth[node] + 1;
            q.push(tree[node].left);
        }
        if (tree[node].right != -1) {
            depth[tree[node].right] = depth[node] + 1;
            q.push(tree[node].right);
        }
    }
    
    int t;
    cin >> t;
    
    // 中序遍历函数
    auto inorder = [&](auto&& self, int node, vector<int>& result) -> void {
        if (node == -1) return;
        self(self, tree[node].left, result);
        result.push_back(node);
        self(self, tree[node].right, result);
    };
    
    for (int i = 0; i < t; i++) {
        int k;
        cin >> k;
        
        // 对所有深度是k的倍数的节点执行交换操作
        for (int node = 1; node <= n; node++) {
            if (depth[node] % k == 0) {
                swap(tree[node].left, tree[node].right);
            }
        }
        
        // 中序遍历
        vector<int> result;
        inorder(inorder, 1, result);
        
        // 输出结果
        for (int j = 0; j < result.size(); j++) {
            cout << result[j] << " ";
        }
        cout << endl;
    }
    
    return 0;
}