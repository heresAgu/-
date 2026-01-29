/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
 https://leetcode.cn/problems/binary-tree-level-order-traversal/   层层遍历
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> ans;
        queue<TreeNode*> que;
        que.push(root);
        if (root == nullptr) return ans;
        int level = 0 ;
        while(!que.empty())
        {
            
            int levelsize = que.size();
            vector<int> current;
            for(int i = 0 ; i< levelsize ;i++)
            {
                TreeNode* temp = que.front();
                que.pop();
                current.push_back(temp->val);
                if(temp->left != nullptr)
                que.push(temp->left);
                if(temp->right != nullptr)
                que.push(temp->right);
            }
            ans.push_back(current);
        }   
        return ans ;
    }
};





https://leetcode.cn/problems/maximum-width-of-binary-tree/    最大宽度
class Solution {
public:
using ull = unsigned long long ;
    int widthOfBinaryTree(TreeNode* root) {

        ull ans = 0 ;   
        queue<pair<TreeNode*, ull>> que;
        que.push({root ,1});
        if(root == nullptr) return 0 ;
        while(!que.empty())
        {
   
            ull levelsize = que.size();
            ull n1 =  que.front().second;
            ull n2 ;
            for(ull j = 0 ;j < levelsize ; j++)
            {

                auto [cur , idx] = que.front();

                if(j == levelsize -1 ) n2 = idx;
                que.pop();
                if(cur->left!= nullptr) {
                    que.push({cur->left, 2*idx});
                }

                if(cur->right!= nullptr) {
                    que.push({cur->right ,2*idx + 1});
                }
                
            }
            ans = max(ans , n2 - n1 + 1);

        }
        return ans ;
    }
};




https://leetcode.cn/problems/maximum-depth-of-binary-tree/    //递归 求树的最大深度
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if(root == nullptr) return 0;
        else return max(maxDepth(root->left) , maxDepth(root->right)) + 1;
    }
};


https://leetcode.cn/problems/minimum-depth-of-binary-tree/    //求最小深度
class Solution {
public:
    int minDepth(TreeNode* root) {
        if(root == nullptr) return 0 ;
        if(root->left == nullptr && root->right == nullptr ) return 1;
        else {
            int mindeep = 1e9;
            if(root->left != nullptr) mindeep = min(minDepth(root->left) , mindeep);
            if(root->right != nullptr) mindeep = min(minDepth(root->right),mindeep) ;
            return mindeep + 1;
        }
    }
};





/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
 https://leetcode.cn/problems/serialize-and-deserialize-binary-tree/   二叉树的序列化和反序列化
class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string ans ;
        f(root , ans);
        return ans;
    }
    void f(TreeNode* root ,string& ans)
    {
        if(root == NULL) ans += "#,";
        else{
            ans+= to_string(root->val) +",";
            f(root->left , ans);
            f(root->right , ans);
        }
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        stringstream ss(data);
        vector<string> tokens;
        string token;
        while(getline(ss , token , ','))
        {
            tokens.push_back(token);
        }
        int cnt = 0 ;
        return g(tokens , cnt);

    }
TreeNode* g(vector<string> &a , int &cnt)
    {
        
        string cur = a[cnt++];
        if(cur == "#") return NULL;
        
            TreeNode* head=  new TreeNode(stoi(cur));
            head->left = g(a , cnt);
            head->right = g(a , cnt);
        
        return head;
    }
};

// Your Codec object will be instantiated and called as such:
// Codec ser, deser;
// TreeNode* ans = deser.deserialize(ser.serialize(root));







https://leetcode.cn/problems/construct-binary-tree-from-preorder-and-inorder-traversal/   从中序遍历和先序遍历构造二叉树
class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        if(preorder.empty() || inorder.empty() || preorder.size() != inorder.size() ) return nullptr;
        unordered_map<int , int > mp;
        int n = preorder.size();
        for(int i = 0 ; i < n ; i++)
        {
            mp.insert({inorder[i] , i});
        }
        return f(preorder ,0 , n - 1 , inorder , 0 , n - 1 , mp );
    }

    TreeNode* f(vector<int> &pre , int a , int b , vector<int> &in , int c , int d , unordered_map<int , int > &mp)    //不要用值传递 每一次数组复制 效率低下 用引用传递
    {
        if(a>b) return nullptr;
        TreeNode *head = new TreeNode(pre[a]);
        if(a == b) return head;
        auto it = mp.find(pre[a]);
        int temp = it-> second;
        head->left = f(pre , a + 1 ,a + temp - c , in , c , temp -1 , mp);
        head->right = f(pre , b + temp + 1 - d , b , in , temp + 1 , d , mp);
        return head;
    }
};




https://leetcode.cn/problems/check-completeness-of-a-binary-tree/    判断是否为完全二叉树
class Solution {
public:
queue<TreeNode*> que;

    bool isCompleteTree(TreeNode* root) {
        que.push(root);
        bool leaf = false ;
        while(!que.empty())
        {
            TreeNode* cur = que.front();
            que.pop();
            if((cur->left == nullptr && cur->right != nullptr)||(leaf && (cur->left != nullptr || cur->right != nullptr)))
            {
                return false ;   
            }
            if((cur->left == nullptr && cur->right == nullptr )|| cur-> left != nullptr && cur->right == nullptr  ) leaf = true;
            if(cur->left != nullptr)  //空指针不能进队列
            que.push(cur->left) ;
            if(cur->right != nullptr)
            que.push(cur->right);
            }
        return true;
    }   
};



