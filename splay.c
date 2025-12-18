#include "splay.h"

/*内部结构定义*/
//树节点结构
typedef struct SplayNode{
    void* data;                   //存储的数据指针
    int cnt;                      //重复个数
    int size;                     //子树大小（包括重复）
    struct SplayNode* left;
    struct SplayNode* right;
    struct SplayNode* parent;
} SplayNode;
//树结构
struct SplayTree{
    SplayNode* root;              //根节点
    CompareFunc compare;          //比较函数
    FreeDataFunc free_data;       //数据释放函数
    PrintFunc print;              //打印数据
    int node_count;               //节点总数（不重复）
    SplayNode* min_sentinel;      //最小哨兵
    SplayNode* max_sentinel;      //最大哨兵
    void* min_value;              //最小哨兵值
    void* max_value;              //最大哨兵值
};
static void splay_clear_helper(SplayNode* node, FreeDataFunc free_func);
void splay_clear(SplayTree* tree);
/*内部辅助函数*/
//创建新节点
static SplayNode* splay_node_create(void* data){
    SplayNode* node=(SplayNode*)malloc(sizeof(SplayNode));
    if(!node){
        return NULL;
    }
    node->data=data;
    node->cnt=1;
    node->size=1;
    node->left=NULL;
    node->right=NULL;
    node->parent=NULL;
    return node;
}
//释放节点
static void splay_node_free(SplayNode* node,FreeDataFunc free_func){
    if(!node) return;
    if(free_func && node->data){
        free_func(node->data);
    }
    free(node);
}
//检查节点是否为左孩子
static bool is_left_child(SplayNode* node){
    return node->parent&&node->parent->left==node;
}
//检查节点是否为右孩子
static bool is_right_child(SplayNode* node){
    return node->parent&&node->parent->right==node;
}
//更新节点
static void splay_pushup(SplayNode* node){
    if(!node){
        return;
    }
    node->size=node->cnt;
    if(node->left){
        node->size += node->left->size;
    }
    if(node->right){
        node->size += node->right->size;
    }
}
//左旋
static void splay_rotate_left(SplayTree* tree,SplayNode* x){
    if(!x||!x->right){
        return;
    }
    SplayNode* y=x->right;
    x->right=y->left;
    if(y->left){
        y->left->parent=x;
    }
    y->parent=x->parent;
    if(!x->parent){
        tree->root=y;
    }
    else if(x==x->parent->left){
        x->parent->left=y;
    }
    else{
        x->parent->right=y;
    }
    y->left=x;
    x->parent=y;
    splay_pushup(x);
    splay_pushup(y);
}
//右旋
static void splay_rotate_right(SplayTree* tree,SplayNode* x){
    if(!x||!x->left){
        return;
    }
    SplayNode* y=x->left;
    x->left=y->right;
    if(y->right){
        y->right->parent=x;
    }
    y->parent=x->parent;
    if(!x->parent){
        tree->root=y;
    }
    else if(x==x->parent->left){
        x->parent->left=y;
    }
    else{
        x->parent->right=y;
    }
    y->right=x;
    x->parent=y;
    splay_pushup(x);
    splay_pushup(y);
}
//Splay操作（将节点伸展到根或指定位置）
static void splay_splay(SplayTree* tree,SplayNode* node){
    if(!node){
        return;
    }
    while(node->parent){
        SplayNode* parent=node->parent;
        SplayNode* grandparent=parent->parent;
        if(!grandparent){
            //只有父节点
            if(is_left_child(node)){
                splay_rotate_right(tree,parent);
            }
            else{
                splay_rotate_left(tree,parent);
            }
        }
        else{
            if(is_left_child(node)&&is_left_child(parent)){
                //zig-zig
                splay_rotate_right(tree,grandparent);
                splay_rotate_right(tree,parent);
            }
            else if(is_right_child(node)&&is_right_child(parent)){
                //zag-zag
                splay_rotate_left(tree,grandparent);
                splay_rotate_left(tree,parent);
            }
            else if(is_left_child(node)&&is_right_child(parent)){
                //zig-zag
                splay_rotate_right(tree,parent);
                splay_rotate_left(tree,grandparent);
            }
            else{
                //zag-zig
                splay_rotate_left(tree,parent);
                splay_rotate_right(tree,grandparent);
            }
        }
    }
}
//查找节点（不splay）
static SplayNode* splay_find_node(SplayTree* tree,void* key){
    SplayNode* current=tree->root;
    while(current){
        int cmp=tree->compare(key,current->data);
        if(cmp==0){
            return current;
        }
        else if(cmp<0){
            if(!current->left){
                break;
            }
            current=current->left;
        }
        else{
            if(!current->right){
                break;
            }
            current=current->right;
        }
    }
    return current;
}
//查找最小节点
static SplayNode* splay_find_min(SplayNode* node){
    if(!node){
        return NULL;
    }
    while(node->left){
        node=node->left;
    }
    return node;
}
//查找最大节点
static SplayNode* splay_find_max(SplayNode* node){
    if(!node){
        return NULL;
    }
    while(node->right){
        node=node->right;
    }
    return node;
}
//递归释放所有节点
static void splay_clear_helper(SplayNode* node,FreeDataFunc free_func){
    if(!node){
        return;
    }
    splay_clear_helper(node->left,free_func);
    splay_clear_helper(node->right,free_func);
    splay_node_free(node,free_func);
}

/*公共API实现*/
//创建Splay树
SplayTree* splay_create(CompareFunc compare_func,FreeDataFunc free_func,PrintFunc print_func){
    if(!compare_func||!print_func){
        return NULL;
    }
    SplayTree* tree=(SplayTree*)malloc(sizeof(SplayTree));
    if(!tree){
        return NULL;
    }
    tree->compare=compare_func;
    tree->free_data=free_func;
    tree->print=print_func;
    tree->root=NULL;
    tree->node_count=0;
    tree->min_sentinel=NULL;
    tree->max_sentinel=NULL;
    tree->min_value=NULL;
    tree->max_value=NULL;
    return tree;
}
//销毁Splay树
void splay_destroy(SplayTree* tree){
    if(!tree){
        return;
    }
    splay_clear(tree);
    //释放哨兵节点（如果存在）
    if(tree->min_sentinel){
        splay_node_free(tree->min_sentinel,tree->free_data);
    }
    if(tree->max_sentinel){
        splay_node_free(tree->max_sentinel,tree->free_data);
    }
    free(tree);
}
//插入数据
bool splay_insert(SplayTree* tree,void* data){
    if(!tree || !data){
        return false;
    }
    //如果树为空，直接创建根节点
    if(!tree->root){
        tree->root=splay_node_create(data);
        if(!tree->root){
            return false;
        }
        tree->node_count=1;
        return true;
    }
    //查找插入位置
    SplayNode* current=tree->root;
    SplayNode* parent=NULL;
    while(current){
        parent=current;
        int cmp=tree->compare(data,current->data);
        if(cmp==0){
            //数据已存在，增加计数
            current->cnt++;
            splay_pushup(current);
            splay_splay(tree,current);
            return true;
        }
        else if(cmp<0){
            current=current->left;
        }
        else{
            current=current->right;
        }
    }
    //创建新节点
    SplayNode* new_node=splay_node_create(data);
    if(!new_node){
        return false;
    }
    //连接到父节点
    new_node->parent=parent;
    int cmp=tree->compare(data,parent->data);
    if(cmp<0){
        parent->left=new_node;
    }
    else{
        parent->right=new_node;
    }
    //伸展新节点到根
    splay_splay(tree,new_node);
    tree->node_count++;
    return true;
}
//删除数据
bool splay_delete(SplayTree* tree,void* key){
    if(!tree||!key||!tree->root){
        return false;
    }
    //查找要删除的节点
    SplayNode* node=splay_find_node(tree,key);
    if(!node || tree->compare(node->data,key) != 0){
        return false; //节点不存在
    }
    //伸展要删除的节点到根
    splay_splay(tree,node);
    //如果有多个副本，减少计数
    if(node->cnt > 1){
        node->cnt--;
        splay_pushup(node);
        return true;
    }
    //合并左右子树
    if(!node->left){
        //没有左子树，右子树成为新根
        tree->root=node->right;
        if(tree->root){
            tree->root->parent=NULL;
        }
    }
    else if(!node->right){
        //没有右子树，左子树成为新根
        tree->root=node->left;
        if(tree->root){
            tree->root->parent=NULL;
        }
    }
    else{
        //左右子树都存在
        SplayNode* new_root=splay_find_max(node->left);
        splay_splay(tree,new_root);
        //连接右子树
        new_root->right=node->right;
        if(node->right){
            node->right->parent=new_root;
        }
        tree->root=new_root;
        tree->root->parent=NULL;
        splay_pushup(tree->root);
    }
    //释放节点
    //splay_node_free(node,tree->free_data);
    tree->node_count--;
    return true;
}
//查找数据
void* splay_find(SplayTree* tree,void* key){
    if(!tree||!key||!tree->root){
        return NULL;
    }
    SplayNode* node=splay_find_node(tree,key);
    if(node&&tree->compare(node->data,key)==0){
        splay_splay(tree,node);
        return node->data;
    }
    return NULL;
}
//查找第k小的数据（1-based）
void* splay_kth(SplayTree* tree,int k){
    if(!tree||!tree->root||k<1||k>tree->root->size){
        return NULL;
    }
    SplayNode* current=tree->root;
    while(current){
        int left_size=current->left?current->left->size:0;
        if(k<=left_size){
            current=current->left;
        }
        else if(k<=left_size+current->cnt){
            splay_splay(tree,current);
            return current->data;
        }
        else{
            k-=left_size+current->cnt;
            current=current->right;
        }
    }
    return NULL;
}
//获取数据的排名（1-based）
int splay_rank(SplayTree* tree,void* key){
    if(!tree||!key||!tree->root){
        return 0;
    }
    //查找节点并伸展到根
    SplayNode* node=splay_find_node(tree,key);
    if(!node){
        return 0;
    }
    splay_splay(tree,node);
    //计算排名
    int left_size=node->left?node->left->size:0;
    if(tree->compare(node->data,key)==0){
        return left_size+1;
    }
    else if(tree->compare(node->data,key)<0){
        return left_size+node->cnt+1;
    }
    else{
        return left_size+1;
    }
}
void dfs(SplayNode* now,PrintFunc print){
    if(now->left){
        dfs(now->left,print);
    }
    print(now->data);
    if(now->right){
        dfs(now->right,print);
    }
    return;
}
bool middle_order_dfs(SplayTree* tree){
    if(!tree||!tree->root){
        return false;
    }
    dfs(tree->root,tree->print);
    return true;
}
//清空树
void splay_clear(SplayTree* tree){
    if(!tree){
        return;
    }
    splay_clear_helper(tree->root,tree->free_data);
    tree->root=NULL;
    tree->node_count=0;
}