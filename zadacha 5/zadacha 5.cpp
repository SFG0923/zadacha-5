#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <queue>
#include <climits>
using namespace std;
class BinaryTree {
private:
    struct Node {
        int data;
         unique_ptr<Node> left;
         unique_ptr<Node> right;

        Node(int value) : data(value), left(nullptr), right(nullptr) {}
    };

     unique_ptr<Node> root;

    // Вспомогательный метод для рекурсивного вывода (слева направо)
    void inorderPrint( ostream& os, Node* node) const {
        if (!node) return;
        inorderPrint(os, node->left.get());
        os << node->data << " ";
        inorderPrint(os, node->right.get());
    }

    // Вспомогательный метод для подсчета четных чисел
    int countEven(Node* node) const {
        if (!node) return 0;
        int count = (node->data % 2 == 0) ? 1 : 0;
        count += countEven(node->left.get());
        count += countEven(node->right.get());
        return count;
    }

    // Вспомогательный метод для проверки положительности
    bool allPositive(Node* node) const {
        if (!node) return true;
        if (node->data <= 0) return false;
        return allPositive(node->left.get()) && allPositive(node->right.get());
    }

    // Вспомогательный метод для удаления листьев (работает с unique_ptr)
    bool removeLeaves( unique_ptr<Node>& node) {
        if (!node) return false;

        // Если это лист
        if (!node->left && !node->right) {
            node.reset();
            return true;
        }

        // Рекурсивно удаляем листья в поддеревьях
        removeLeaves(node->left);
        removeLeaves(node->right);
        return false;
    }

    // Вспомогательный метод для подсчета суммы
    int sum(Node* node) const {
        if (!node) return 0;
        return node->data + sum(node->left.get()) + sum(node->right.get());
    }

    // Вспомогательный метод для подсчета количества узлов
    int countNodes(Node* node) const {
        if (!node) return 0;
        return 1 + countNodes(node->left.get()) + countNodes(node->right.get());
    }

    // Вспомогательный метод для поиска пути
    bool findPath(Node* node, int x,  vector<int>& path) const {
        if (!node) return false;

        if (node->data == x) return true;

        // Поиск в левом поддереве
        path.push_back(0);
        if (findPath(node->left.get(), x, path)) return true;
        path.pop_back();

        // Поиск в правом поддереве
        path.push_back(1);
        if (findPath(node->right.get(), x, path)) return true;
        path.pop_back();

        return false;
    }

    // Вспомогательный метод для проверки BST
    bool isBST(Node* node, int min, int max) const {
        if (!node) return true;

        if (node->data < min || node->data > max) return false;

        return isBST(node->left.get(), min, node->data - 1) &&
            isBST(node->right.get(), node->data + 1, max);
    }

    // Вспомогательный метод для вывода по уровням
    void levelOrderPrint( ostream& os, Node* node) const {
        if (!node) return;

         queue<Node*> q;
        q.push(node);

        while (!q.empty()) {
            Node* current = q.front();
            q.pop();

            os << current->data <<  endl;

            if (current->left) q.push(current->left.get());
            if (current->right) q.push(current->right.get());
        }
    }

public:
    // Конструкторы
    BinaryTree() : root(nullptr) {}

    // Конструктор копирования
    BinaryTree(const BinaryTree& other) {
        if (other.root) {
            root = copyNode(other.root.get());
        }
    }

    // Оператор присваивания
    BinaryTree& operator=(const BinaryTree& other) {
        if (this != &other) {
            root.reset();
            if (other.root) {
                root = copyNode(other.root.get());
            }
        }
        return *this;
    }

    // Деструктор (unique_ptr автоматически удалит все узлы)
    ~BinaryTree() = default;

    // Вспомогательный метод для копирования узлов
     unique_ptr<Node> copyNode(Node* node) {
        if (!node) return nullptr;
        auto newNode =  make_unique<Node>(node->data);
        newNode->left = copyNode(node->left.get());
        newNode->right = copyNode(node->right.get());
        return newNode;
    }

    // Вставка элемента с указанием пути
    bool insert(int x, const  vector<int>& path) {
        if (!root && path.empty()) {
            root =  make_unique<Node>(x);
            return true;
        }

        if (!root) return false;

        Node* current = root.get();

        // Идем по пути, кроме последнего шага
        for (size_t i = 0; i < path.size(); i++) {
            if (path[i] == 0) {
                if (!current->left) {
                    // Если путь ведет в несуществующий узел и это не последний шаг - ошибка
                    if (i < path.size() - 1) return false;
                    // Последний шаг - создаем новый узел
                    current->left =  make_unique<Node>(x);
                    return true;
                }
                current = current->left.get();
            }
            else if (path[i] == 1) {
                if (!current->right) {
                    if (i < path.size() - 1) return false;
                    current->right =  make_unique<Node>(x);
                    return true;
                }
                current = current->right.get();
            }
            else {
                return false; // Некорректный путь
            }
        }

        // Если дошли до существующего узла - заменяем значение
        current->data = x;
        return true;
    }

    // Оператор вывода (слева направо)
    friend  ostream& operator<<( ostream& os, const BinaryTree& tree) {
        tree.inorderPrint(os, tree.root.get());
        return os;
    }

    // Количество четных чисел
    int countEvenNumbers() const {
        return countEven(root.get());
    }

    // Проверка, что все числа положительные
    bool allPositiveNumbers() const {
        return allPositive(root.get());
    }

    // Удаление всех листьев
    void removeAllLeaves() {
        removeLeaves(root);
    }

    // Среднее арифметическое
    double average() const {
        int totalSum = sum(root.get());
        int totalCount = countNodes(root.get());
        if (totalCount == 0) return 0.0;
        return static_cast<double>(totalSum) / totalCount;
    }

    // Поиск элемента и возврат пути
     vector<int> findPath(int x) const {
         vector<int> path;
        findPath(root.get(), x, path);
        return path;
    }

    // Проверка, является ли дерево BST
    bool isBinarySearchTree() const {
        return isBST(root.get(), INT_MIN, INT_MAX);
    }

    // Вывод по уровням (каждый узел на новой строке)
    void printLevelOrder( ostream& os) const {
        levelOrderPrint(os, root.get());
    }
};

int main() {
    setlocale(LC_ALL, "RU");
     cout << "=== Демонстрация работы класса BinaryTree ===\n\n";

    BinaryTree tree;

    // 1. Тестирование вставки элементов
     cout << "1. Вставка элементов:\n";
     cout << "   Вставляем 50 в корень (пустой путь)\n";
    tree.insert(50, {});

     cout << "   Вставляем 20 с путем [0] (левый потомок корня)\n";
    tree.insert(20, { 0 });

     cout << "   Вставляем 70 с путем [1] (правый потомок корня)\n";
    tree.insert(70, { 1 });

     cout << "   Вставляем 10 с путем [0,0] (левый-левый)\n";
    tree.insert(10, { 0, 0 });

     cout << "   Вставляем 33 с путем [0,1] (левый-правый)\n";
    tree.insert(33, { 0, 1 });

     cout << "   Вставляем 60 с путем [1,0] (правый-левый)\n";
    tree.insert(60, { 1, 0 });

     cout << "   Вставляем 100 с путем [1,1] (правый-правый)\n";
    tree.insert(100, { 1, 1 });

     cout << "\n   Текущее дерево (слева направо): " << tree << "\n\n";

    // 2. Демонстрация замены значения
     cout << "2. Замена значения существующего узла:\n";
     cout << "   Заменяем 33 на 35 по пути [0,1]\n";
    tree.insert(35, { 0, 1 });
     cout << "   Дерево после замены: " << tree << "\n\n";

    // 3. Количество четных чисел
     cout << "3. Количество четных чисел: " << tree.countEvenNumbers() << "\n\n";

    // 4. Проверка положительности
     cout << "4. Все ли числа положительные? "
        << (tree.allPositiveNumbers() ? "Да" : "Нет") << "\n\n";

    // 5. Среднее арифметическое
     cout << "5. Среднее арифметическое: " << tree.average() << "\n\n";

    // 6. Поиск элемента
     cout << "6. Поиск элемента:\n";
    int searchValue = 60;
     vector<int> path = tree.findPath(searchValue);
    if (!path.empty()) {
         cout << "   Путь к элементу " << searchValue << ": [";
        for (size_t i = 0; i < path.size(); i++) {
             cout << path[i];
            if (i < path.size() - 1)  cout << ",";
        }
         cout << "]\n";
    }
    else {
         cout << "   Элемент " << searchValue << " не найден\n";
    }
     cout << "\n";

    // 7. Проверка на BST
     cout << "7. Является ли дерево BST? "
        << (tree.isBinarySearchTree() ? "Да" : "Нет") << "\n\n";

    // 8. Вывод по уровням
     cout << "8. Вывод дерева по уровням (каждый узел на новой строке):\n";
    tree.printLevelOrder( cout);
     cout << "\n";

    // 9. Удаление листьев
     cout << "9. Удаление всех листьев:\n";
     cout << "   До удаления: " << tree << "\n";
    tree.removeAllLeaves();
     cout << "   После удаления: " << tree << "\n\n";

    // 10. Дополнительные тесты
     cout << "10. Дополнительные тесты:\n";
     cout << "    Новое среднее арифметическое после удаления листьев: "
        << tree.average() << "\n";
     cout << "    Количество четных чисел после удаления: "
        << tree.countEvenNumbers() << "\n";

    // Тест вставки в пустое дерево с непустым путем (должно быть ошибкой)
     cout << "\n11. Тест ошибочной вставки:\n";
    BinaryTree emptyTree;
    bool success = emptyTree.insert(10, { 0, 1 });
     cout << "    Вставка 10 в пустое дерево с путем [0,1]: "
        << (success ? "Успешно" : "Ошибка") << "\n";

    // Тест копирования
     cout << "\n12. Тест копирования:\n";
    BinaryTree treeCopy = tree;
     cout << "    Копия дерева: " << treeCopy << "\n";

    return 0;
}