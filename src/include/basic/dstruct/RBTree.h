#pragma once
#include <include/ESKernelDef.h>

typedef struct _RBTreeNode{
    Short info;
    ULong key;
    VoidPtr data;
    struct _RBTreeNode* left,*right,*parent;
}_es_RBTreeNode,*RBTreeNode;

typedef Void(*RBTreeTraverseCallback)(ULong key,VoidPtr data);//Traverse callback
typedef Void(*RBTreeDestoryCallback)(RBTreeNode node);//Destory callback

#define ISRED(node) ((node)->info&1)
#define ISBLACK(node) (node==0||!((node)->info&1))
#define ISROOT(node) (((node)->info)&2)

#define SET_NO_ROOT(node) ((node)->info&=~2)
#define SET_ROOT(node) ((node)->info|=2)
#define SET_RED(node) ((node)->info|=1)
#define SET_BLACK(node) ((node)->info&=~1)
#define SET_COLOR(node,color) ((node)->info = ((node)->info & ~1) | (color))



/*Function Define*/
ExeState RBTreeInsert(RBTreeNode *root,ULong key,VoidPtr data,RBTreeNode argNode);//Insert a node
ExeState RBTreeDelete(RBTreeNode *root,ULong key);//Delete a node
ExeState RBTreeFind(RBTreeNode root,ULong key,VoidPtr *data);//Find a node
ExeState __RBTreeDestroy(RBTreeNode root,RBTreeDestoryCallback callback);//Destroy a RBTree
ExeState __RBTreeTraverse(RBTreeNode root,RBTreeDestoryCallback callback);//Traverse a RBTree
ExeState RBTreeDestroy(RBTreeNode *root,RBTreeDestoryCallback callback,VoidPtr anotherStack);//Destroy a RBTree
ExeState RBTreeTraverse(RBTreeNode root,RBTreeDestoryCallback callback,VoidPtr anotherStack);//Traverse a RBTree
ExeState RBTreeFindPredecessor(RBTreeNode sourceNode,RBTreeNode *pre);//Find a node's predecessor
static ExeState RBTreeFindNode(RBTreeNode root,ULong key,RBTreeNode *node);

/*Function Implement*/
static inline void RBTreeRotateLeft(RBTreeNode *root,RBTreeNode node){
    RBTreeNode right = node->right;
    node->right = right->left;
    if(right->left)right->left->parent = node;
    right->parent = node->parent;
    if(node->parent){
        if(node==node->parent->left)node->parent->left = right;
        else node->parent->right = right;
    }
    right->left = node;
    node->parent = right;
    if(ISROOT(node)){ 
        SET_NO_ROOT(*root);
        *root = right;
        SET_ROOT(*root);
    }
}

static inline void RBTreeRotateRight(RBTreeNode *root,RBTreeNode node){
    RBTreeNode left = node->left;
    node->left = left->right;
    if(left->right)left->right->parent = node;
    left->parent = node->parent;
    if(node->parent){
        if(node==node->parent->left)node->parent->left = left;
        else node->parent->right = left;
    }
    left->right = node;
    node->parent = left;
    if(ISROOT(node)){
        SET_NO_ROOT(*root);
        *root = left;
        SET_ROOT(*root);
    }
}

static inline void RBTreeInsertFixup(RBTreeNode *root,RBTreeNode node){
    while(node->parent&&ISRED(node->parent)){
        if(node->parent->parent==NULL){
            break;
        }
        if(node->parent==node->parent->parent->left){
            RBTreeNode uncle = node->parent->parent->right;
            if(ISRED(uncle)){
                SET_BLACK(node->parent);
                SET_BLACK(uncle);
                SET_RED(node->parent->parent);
                node = node->parent->parent;
            }else{
                if(node==node->parent->right){
                    node = node->parent;
                    RBTreeRotateLeft(root,node);
                }
                SET_BLACK(node->parent);
                SET_RED(node->parent->parent);
                RBTreeRotateRight(root,node->parent->parent);
            }
        }else{
            RBTreeNode uncle = node->parent->parent->left;
            if(ISRED(uncle)){
                SET_BLACK(node->parent);
                SET_BLACK(uncle);
                SET_RED(node->parent->parent);
                node = node->parent->parent;
            }else{
                if(node==node->parent->left){
                    node = node->parent;
                    RBTreeRotateRight(root,node);
                }
                SET_BLACK(node->parent);
                SET_RED(node->parent->parent);
                RBTreeRotateLeft(root,node->parent->parent);
            }
        }
    }
    SET_BLACK(*root);
}
static inline void RBTreeDeleteFixup(RBTreeNode *root,RBTreeNode node,RBTreeNode parent){
    if(node==NULL)node=parent;
    while(node!=*root&&ISBLACK(node)){
        if(node==node->parent->left){
            RBTreeNode brother = node->parent->right;
            if(ISRED(brother)){
                SET_BLACK(brother);
                SET_RED(node->parent);
                RBTreeRotateLeft(root,node->parent);
                brother = node->parent->right;
            }
            if(ISBLACK(brother->left)&&ISBLACK(brother->right)){
                SET_RED(brother);
                node = node->parent;
            }
            else{
                if(ISBLACK(brother->right)){
                    SET_BLACK(brother->left);
                    SET_RED(brother);
                    RBTreeRotateRight(root,brother);
                    brother = node->parent->right;
                }
                SET_COLOR(brother,node->parent->info);
                SET_BLACK(node->parent);
                SET_BLACK(brother->right);
            }
        }else{
            RBTreeNode brother = node->parent->left;
            if(ISRED(brother)){
                SET_BLACK(brother);
                SET_RED(node->parent);
                RBTreeRotateRight(root,node->parent);
                brother = node->parent->left;
            }
            if(ISBLACK(brother->left)&&ISBLACK(brother->right)){
                SET_RED(brother);
                node = node->parent;
            }
            else{
                if(ISBLACK(brother->left)){
                    SET_BLACK(brother->right);
                    SET_RED(brother);
                    RBTreeRotateLeft(root,brother);
                    brother = node->parent->left;
                }
                SET_COLOR(brother,node->parent->info);
                SET_BLACK(node->parent);
                SET_BLACK(brother->left);
            }
        }
    }
    SET_BLACK(node);
}

ExeState RBTreeInsert(RBTreeNode *root,ULong key,VoidPtr data,RBTreeNode argNode){
    if(argNode==NULL)return ExecuteFailed;
    if(*root==NULL){
        *root = argNode;
        (*root)->key = key;
        (*root)->data = data;
        (*root)->left = (*root)->right = NULL;
        (*root)->parent = NULL;
        (*root)->info = 0;
        SET_BLACK(*root);
        SET_ROOT(*root);
        return ExecuteSuccess;
    }
    if(StateSuccess(RBTreeFindNode(*root,key,NULL)))return ExecuteFailed;
    RBTreeNode node = *root;
    RBTreeNode parent = NULL;
    while(node){
        parent = node;
        if(key<node->key)node = node->left;
        else node = node->right;
    }
    node = argNode;
    node->key = key;
    node->info=0;
    node->data = data;
    node->left = node->right = NULL;
    node->parent = parent;
    if(parent){
        if(key<parent->key)parent->left = node;
        else parent->right = node;
    }
    SET_RED(node);
    RBTreeInsertFixup(root,node);
    return ExecuteSuccess;
}
ExeState RBTreeDelete(RBTreeNode *root,ULong key){
    if(!root||*root==NULL)return ExecuteFailed;
    RBTreeNode node = *root;
    RBTreeNode obj= NULL;
    if(StateSuccess(RBTreeFindNode(node,key,&obj))){
        if(obj->left==NULL||obj->right==NULL){
            RBTreeNode child = obj->left?obj->left:obj->right;
            if(child)child->parent = obj->parent;
            if(obj->parent){
                if(obj==obj->parent->left)obj->parent->left = child;
                else obj->parent->right = child;
            }else{
                *root = child;
                SET_ROOT(*root);
            }
            if(ISBLACK(obj))RBTreeDeleteFixup(root,child,child->parent);
            return ExecuteSuccess;
        }
        RBTreeNode pre = NULL;
        if(!StateSuccess(RBTreeFindPredecessor(root,obj,&pre)))return ExecuteFailed;
        if(pre){
            obj->key = pre->key;
            obj->data = pre->data;
            RBTreeNode child = pre->left?pre->left:pre->right;
            if(child)child->parent = pre->parent;
            if(pre->parent){
                if(pre==pre->parent->left)pre->parent->left = child;
                else pre->parent->right = child;
            }else{
                *root = child;
                SET_ROOT(*root);
            }
            RBTreeDeleteFixup(root,child,pre->parent);
        }else{
            RBTreeNode child = obj->right?obj->right:obj->left;
            if(child)child->parent=obj->parent;
            if(obj->parent){
                if(obj==obj->parent->left)obj->parent->left = child;
                else obj->parent->right = child;
            }else{
                *root = child;
                SET_ROOT(*root);
            }
            if(ISBLACK(obj))RBTreeDeleteFixup(root,obj->parent,0);
        }
    }
    return ExecuteSuccess;
}
static ExeState RBTreeFindNode(RBTreeNode root,ULong key,RBTreeNode *node){
    if(!root)return ExecuteFailed;
    while(root){
        if(key==root->key){
            if(node)*node = root;
            return ExecuteSuccess;
        }else if(key<root->key)root = root->left;
        else root = root->right;
    }
    return ExecuteFailed;
}
ExeState RBTreeFindPredecessor(RBTreeNode node,RBTreeNode *pre){  
    if(!node||!pre)return ExecuteFailed;
    if(node->left){
        node = node->left;
        while(node->right)
            node = node->right;
        *pre=node;
    }else {
        node = node->parent;
        while(node&&node->left==*pre){
            *pre = node;
            node = node->parent;

        }
        *pre = node;
    }
    return ExecuteSuccess;
}
ExeState RBTreeFind(RBTreeNode root,ULong key,VoidPtr *data){
    if(!root)return ExecuteFailed;
    RBTreeNode node = NULL;
    if(StateSuccess(RBTreeFindNode(root,key,&node))){
        if(data)*data = node->data;
        return ExecuteSuccess;
    }
    return ExecuteFailed;
}

ExeState __RBTreeDestroy(RBTreeNode root,RBTreeDestoryCallback callback){
    if(!root)return ExecuteFailed;
    __RBTreeDestroy(root->left,callback);
    __RBTreeDestroy(root->right,callback);
    callback(root);
    return ExecuteSuccess;
}
ExeState __RBTreeTraverse(RBTreeNode root,RBTreeTraverseCallback callback){
    if(!root)return ExecuteFailed;
    __RBTreeTraverse(root->left,callback);
    callback(root->key,root->data);
    __RBTreeTraverse(root->right,callback);
    return ExecuteSuccess;
}
ExeState RBTreeDestroy(RBTreeNode *root,RBTreeDestoryCallback callback,VoidPtr anotherStack){
    if(!root||!anotherStack)return ExecuteFailed;
    RBTreeNode *stack=(RBTreeNode*)anotherStack;
    ULong top=0;
    RBTreeNode current=*root;
    while(current||top){
        while(current){
            stack[top++]=current;
            current=current->left;
        }
        current=stack[--top];
        RBTreeNode tmp = current->right;
        callback(current);
        current=tmp;
    }
    return ExecuteSuccess;
}
ExeState RBTreeTraverse(RBTreeNode root,RBTreeTraverseCallback callback,VoidPtr anotherStack){
    if(!root||!anotherStack)return ExecuteFailed;
    RBTreeNode *stack=(RBTreeNode*)anotherStack;
    ULong top=0;
    RBTreeNode current=root;
    while(current||top){
        while(current){
            stack[top++]=current;
            current=current->left;
        }
        current=stack[--top];
        callback(current->key,current->data);
        current=current->right;
    }
    return ExecuteSuccess;
}