#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Структура узла
typedef struct Node {
    int32_t data;
    struct Node *left;
    struct Node *right;
} Node;

// Создание узла
Node* create_node(int32_t value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Добавление
Node* insert(Node* root, int32_t value) {
    if (root == NULL)
        return create_node(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else
        root->right = insert(root->right, value);

    return root;
}

// Вывод дерева
void print_tree(Node* root, int level) {
    if (root == NULL) return;

    print_tree(root->right, level + 1);

    for (int i = 0; i < level; i++)
        printf("   ");

    printf("%d\n", root->data);

    print_tree(root->left, level + 1);
}

// Поиск минимального узла
Node* find_min(Node* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Удаление узла
Node* delete_node(Node* root, int32_t value) {
    if (root == NULL) return NULL;

    if (value < root->data) {
        root->left = delete_node(root->left, value);
    } else if (value > root->data) {
        root->right = delete_node(root->right, value);
    } else {
        // Нашли узел

        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }

        Node* temp = find_min(root->right);
        root->data = temp->data;
        root->right = delete_node(root->right, temp->data);
    }

    return root;
}

// Подсчет количества листьев
int count_leaves(Node* root) {
    if (root == NULL) return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return count_leaves(root->left) + count_leaves(root->right);
}

// Освобождение памяти
void free_tree(Node* root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

// Меню
void menu() {
    printf("\n1 - Добавить элемент\n");
    printf("2 - Вывести дерево\n");
    printf("3 - Удалить элемент\n");
    printf("4 - Число листьев\n");
    printf("0 - Выход\n");
}

int main() {
    Node* root = NULL;
    int choice;
    int32_t value;

    while (1) {
        menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Введите значение: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            case 2:
            print_tree(root, 0);
                printf("\n");
                break;

            case 3:
                printf("Введите значение: ");
                scanf("%d", &value);
                root = delete_node(root, value);
                break;

            case 4:
                printf("Число листьев: %d\n", count_leaves(root));
                break;
                
            case 0:
                free_tree(root);
                return 0;

            default:
                printf("Ошибка\n");
        }
    }
}