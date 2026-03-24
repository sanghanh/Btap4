#include <stdio.h>
#include <stdlib.h>

// Định nghĩa node
struct node {
    int data;
    struct node* next;
};

// (a) Hiển thị danh sách
void display(struct node* head) {
    struct node* temp = head;

    // Duyệt từ head đến cuối list
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// (b) Thêm vào cuối list
struct node* addback(struct node* head, int data) {
    // Cấp phát node mới
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = data;
    newnode->next = NULL;

    // Nếu list rỗng
    if (head == NULL) {
        return newnode;
    }

    // Tìm node cuối
    struct node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    // Gắn vào cuối
    temp->next = newnode;

    return head;
}

// (c) Tìm node theo data
struct node* find(struct node* head, int data) {
    struct node* temp = head;

    while (temp != NULL) {
        if (temp->data == data) {
            return temp; // tìm thấy
        }
        temp = temp->next;
    }

    return NULL; // không tìm thấy
}

// (d) Xóa node
struct node* delnode(struct node* head, struct node* pelement) {
    if (head == NULL || pelement == NULL) return head;

    // Nếu xóa head
    if (head == pelement) {
        struct node* temp = head;
        head = head->next;
        free(temp);
        return head;
    }

    // Tìm node trước nó
    struct node* prev = head;
    while (prev->next != pelement) {
        prev = prev->next;
    }

    // Bỏ qua node cần xóa
    prev->next = pelement->next;
    free(pelement);

    return head;
}

// (e) Giải phóng toàn bộ list
void freelist(struct node* head) {
    struct node* temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp); // giải phóng từng node
    }
}

// (f) Test
int main() {
    struct node* head = NULL;

    // Thêm phần tử
    head = addback(head, 1);
    head = addback(head, 2);
    head = addback(head, 3);

    printf("List: ");
    display(head);

    // Tìm
    struct node* found = find(head, 2);
    if (found != NULL)
        printf("Found: %d\n", found->data);

    // Xóa
    head = delnode(head, found);
    printf("After delete: ");
    display(head);

    // Giải phóng
    freelist(head);

    return 0;
}