#include <stdlib.h>
#include <stdio.h>

typedef struct TreapNode {
    int ID;
    int priority;
    int price;
    long long int subtree_sum; 
    struct TreapNode* left;
    struct TreapNode* right;
} TreapNode;

TreapNode node_storage[2000000]; 

long long int get_sum(TreapNode* node) {
    if (!node) return 0;
    return node->subtree_sum;
}

void update_sum(TreapNode* node) {
    if (node) {
        node->subtree_sum = node->price + get_sum(node->left) + get_sum(node->right);
    }
}

TreapNode* create_node(int* index, int ID, int price) {
    TreapNode* new_node = &node_storage[*index];
    (*index)++;
    
    new_node->ID = ID;
    new_node->priority = rand() % 1000000;
    new_node->price = price;
    new_node->subtree_sum = price;
    new_node->left = NULL;
    new_node->right = NULL;
    
    return new_node;
}

void split(TreapNode* t, int key, TreapNode** l, TreapNode** r) {
    if (!t) {
        *l = NULL;
        *r = NULL;
        return;
    }

    if (t->ID <= key) {
        split(t->right, key, &t->right, r);
        *l = t;
    } else {
        split(t->left, key, l, &t->left);
        *r = t;
    }
    update_sum(t);
}

TreapNode* merge(TreapNode* L, TreapNode* R) {
    if (!L) return R;
    if (!R) return L;

    if (L->priority > R->priority) {
        L->right = merge(L->right, R);
        update_sum(L);
        return L;
    } else {
        R->left = merge(L, R->left);
        update_sum(R);
        return R;
    }
}

void add(int ID, int price, int* index, TreapNode** root, int* count) {
    TreapNode* L = NULL;
    TreapNode* R = NULL;
    TreapNode* mid = NULL;

    split(*root, ID - 1, &L, &R);
    split(R, ID, &mid, &R);

    if (mid) {
        mid->price = price;
        update_sum(mid);
    } else {
        mid = create_node(index, ID, price);
        (*count)++;
    }

    TreapNode* temp = merge(L, mid);
    *root = merge(temp, R);
}

void remove_node(TreapNode** root, int ID, int* count) {
    TreapNode* L = NULL;
    TreapNode* R = NULL;
    TreapNode* mid = NULL;

    split(*root, ID - 1, &L, &R);
    split(R, ID, &mid, &R);

    if (mid) {
        (*count)--;
    }

    *root = merge(L, R);
}

long long int sum_range(TreapNode** root, int min_id, int max_id) {
    TreapNode* L = NULL;
    TreapNode* R = NULL;
    TreapNode* mid = NULL;

    split(*root, max_id, &L, &R);
    split(L, min_id - 1, &L, &mid);

    long long int total_sum = get_sum(mid);

    TreapNode* temp = merge(L, mid);
    *root = merge(temp, R);

    return total_sum;
}

int main () {
    int index = 0; 
    TreapNode* root = NULL;
    int count = 0;
    
    char command;
    while (scanf(" %c", &command) == 1) {
        
        int value1 = 0, value2 = 0;

        if (command == 'A')  { // Add or update
            scanf("%d %d", &value1, &value2);
            add(value1, value2, &index, &root, &count);
        } 
        else if (command == 'D') { // Delete
            scanf("%d", &value1);
            remove_node(&root, value1, &count);
        } 
        else if (command == 'S') { // Sum in range
            scanf("%d %d", &value1, &value2);
            long long int result = sum_range(&root, value1, value2);
            printf("%lld\n", result);
        } 
        else if (command == 'C') { // Count
            printf("%d\n", count);
        }
    }

    return 0;
}
