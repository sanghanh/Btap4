#include <stdio.h>
#include <stdlib.h>

// Định nghĩa node cây
struct tnode {
    int data;
    struct tnode* left;
    struct tnode* right;
};

// (a) Tạo node mới
struct tnode* talloc(int data) {
    struct tnode* node = (struct tnode*)malloc(sizeof(struct tnode));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// (b) Thêm node (BST)
struct tnode* addnode(struct tnode* root, int data) {
    if (root == NULL) {
        return talloc(data);
    }

    if (data < root->data) {
        root->left = addnode(root->left, data);
    } else {
        root->right = addnode(root->right, data);
    }

    return root;
}

// (c) Preorder (N-L-R)
void preorder(struct tnode* root) {
    if (root == NULL) return;

    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

// (d) Inorder (L-N-R)
void inorder(struct tnode* root) {
    if (root == NULL) return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

// (e) Xóa toàn bộ cây (post-order)
int deltree(struct tnode* root) {
    if (root == NULL) return 0;

    int count = 0;

    count += deltree(root->left);
    count += deltree(root->right);

    free(root); // xóa node sau khi xử lý con

    return count + 1;
}

// (f) Test
int main() {
    struct tnode* root = NULL;

    int arr[] = {3,1,0,2,8,6,5,9};

    // Insert
    for (int i = 0; i < 8; i++) {
        root = addnode(root, arr[i]);
    }

    printf("Preorder: ");
    preorder(root);
    printf("\n");

    printf("Inorder (sorted): ");
    inorder(root);
    printf("\n");

    // Delete tree
    int deleted = deltree(root);
    printf("Deleted nodes: %d\n", deleted);

    return 0;
}