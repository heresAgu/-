https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-tree/   查询最小公共祖先
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if(root == NULL || root == p || root == q) return root;
        TreeNode *l = lowestCommonAncestor(root->left , p , q);
        TreeNode *r = lowestCommonAncestor(root->right , p , q);
        if(l == NULL && r == NULL) return NULL;
        if(l != NULL && r != NULL) return root;
        return l ==NULL? r: l ;
    }
};
https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-search-tree/    二叉搜索树的最近公共祖先
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        int np = p->val , nq = q->val;
        int nr = root->val;
        if(nr == np|| nr== nq) return root;
        if(nr < max(np,nq) && nr> min(nq,np))
        return root;
        return nr<min(np,nq)? lowestCommonAncestor(root->right , p , q) : lowestCommonAncestor(root->left , p , q);
    }
};

https://leetcode.cn/problems/path-sum-ii/     路经总和，dfs
class Solution {
public:
    vector<vector<int>> ans ;
    vector<int> path;
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        if(root != nullptr)
        dfs(root , targetSum , 0 );
        return ans ;
    }
    void dfs(TreeNode *cur , int aim , int sum )
    {
        if(cur == nullptr) return ;
        path.push_back(cur->val);
      
        if(cur->left == nullptr && cur->right == nullptr) 
        {
            if(sum + cur->val == aim) {
                
                ans.push_back(path);
                path.pop_back();
                return;
            }
            
        }
        else 
        {
            if(cur->left != nullptr) 
            dfs(cur->left , aim , sum + cur->val);
            if(cur->right!= nullptr) 
            dfs(cur->right ,aim , sum + cur->val );
            
        }
        path.pop_back();   //在子叶点不符合sum条件的 也要pop 所以将pop放在最后
    }
};