#include <iostream>
#include <queue> // Очередь для обхода дерева по уровням

// 60 30 90 29 31 89 91


template<typename T>
struct node {
    T value;
    node *left = nullptr;
    node *right = nullptr;
    node *parent = nullptr;
    node(const T &value) : value(value) {}
};

enum traverses {
    forwardLeft,
    forwardRight,
    backLeft,
    backRight,
    levelLeft,
    levelRight
};

template<typename T>
class binarySearchTree {
private:
    node<T> *head = nullptr;
    void inprint(node<T> *nd, std::string offset, bool last) {
        if (nd == nullptr) {
            return;
        }
        std::cout << offset;
        if (last) {
            std::cout << "└── ";
            offset += "    ";
        } else {
            std::cout << "├── ";
            offset += "│   ";
        }
        std::cout << nd->value << std::endl;
        if (nd->left != nullptr) {
            inprint(nd->left, offset, nd->right==nullptr);
        }
        if (nd->right != nullptr) {
            inprint(nd->right, offset, true);
        }
    }
    void rm(node<T>* current) {
        if (current == nullptr) return;

        rm(current->left);
        rm(current->right);

        delete current;
    }

    // Поиск ноды
    node<T>* forwardLeftSearch(node<T> *current, const T &value) {
        if (current == nullptr) return nullptr;
        if (current->value == value) return current;
        node<T> *left = forwardLeftSearch(current->left, value);
        node<T> *right = forwardLeftSearch(current->right, value);
        if (left != nullptr) return left;
        if (right != nullptr) return right;
        return nullptr;
    }


    //========================================================================

    void privateForwardLeft(node<T> *current) {
        if (current == nullptr) return;
        std::cout << current->value << " ";
        privateForwardLeft(current->left);
        privateForwardLeft(current->right);
    }

    void privateForwardRight(node<T> *current) {
        if (current == nullptr) return;
        std::cout << current->value << " ";
        privateForwardRight(current->right);
        privateForwardRight(current->left);
    }

    void privateReversedLeft(node<T> *current) {
        if (current == nullptr) return;
        privateReversedLeft(current->left);
        privateReversedLeft(current->right);
        std::cout << current->value << " ";
    }

    void privateReversedRight(node<T> *current) {
        if (current == nullptr) return;
        privateReversedRight(current->right);
        privateReversedRight(current->left);
        std::cout << current->value << " ";
    }

    // У обоих обходов меняется только порядок добавления детей в очередь.
    void privateLevel(traverses direction) {
        if (head == nullptr) return; // В пустом дереве нечего выводить

        std::queue<node<T>*> nodes; // Здесь узлы ждут своей очереди на вывод
        nodes.push(head);           // Начинаем с корня

        while (!nodes.empty()) { // Пока есть узлы для обработки
            node<T> *current = nodes.front();   // Берём первый узел
            nodes.pop();                        // Убираем его из очереди
            std::cout << current->value << " "; // Выводим значение узла

            // Дети встают в конец очереди, после всех оставшихся узлов этого уровня.
            if (direction == levelLeft) { // Слева направо
                if (current->left != nullptr) nodes.push(current->left);   // Сначала левый
                if (current->right != nullptr) nodes.push(current->right); // Затем правый
            } else { // Справа налево
                if (current->right != nullptr) nodes.push(current->right); // Сначала правый
                if (current->left != nullptr) nodes.push(current->left);   // Затем левый
            }
        }
    }

public:
    void add(const T &value) {
        if (head == nullptr) {
            head = new node<T>(value);
        } else {
            node<T> *current = head;
            while (true) {
                // Если значение меньше
                if (value < current->value) {
                    if (current->left != nullptr) {
                        current = current->left;
                    } else {
                        current->left = new node<T>(value);
                        current->left->parent = current;
                        return;
                    }
                } else
                // Если значение больше
                if (value > current->value) {
                    if (current->right != nullptr) {
                        current = current->right;
                    } else {
                        current->right = new node<T>(value);
                        current->right->parent = current;
                        return;
                    }
                } else {
                    std::cerr << "Existed value" << std::endl;
                    return;
                }
            }
        }
    }

    bool remove(const T &rmValue) {
        // Ищем значение
        node<T> *current = forwardLeftSearch(head, rmValue);
        if (current == nullptr) return false;

        // Два ребёнка
        if (current->left != nullptr && current->right != nullptr) {
            // Наследник
            node<T> *successor = current->right;

            // Идём к крайнему ближайшему к корню элементу
            while (successor->left != nullptr) {
                successor = successor->left;
            }
            // Меняем значение удаляемого и наследника
            current->value = successor->value;
            // Теперь работаем с бывшем наследником
            current = successor;
        }

        // Остался максимум один ребёнок
        node<T> *child = current->left != nullptr ? current->left : current->right;

        // Родитель
        node<T> *parent = current->parent;

        // Перепривязываем указатели
        if (parent == nullptr) {
            head = child;
        } else if (parent->left == current) {
            parent->left = child;
        } else {
            parent->right = child;
        }

        if (child != nullptr) {
            child->parent = parent;
        }

        delete current;
        return true;
    }

    bool find(const T &value) {
        return forwardLeftSearch(head, value) != nullptr ? true : false;
    }

    void print() {
        if (head == nullptr) {std::cout << "Tree empty\n"; return;}
        inprint(head, "", true);
    }

    // Тут эти обходы

    // Левый прямой
    void printForwardLeft() {
        privateForwardLeft(head);
        std::cout << std::endl;
    }

    // Правый прямой
    void printForwardRight() {
        privateForwardRight(head);
        std::cout << std::endl;
    }

    // Левый обратный
    void printReversedLeft() {
        privateReversedLeft(head);
        std::cout << std::endl;
    }

    // Правый обратный
    void printReversedRight() {
        privateReversedRight(head);
        std::cout << std::endl;
    }

    // Левый горизонтальный
    void printLevelLeft() {
        privateLevel(levelLeft); // На каждом уровне идём слева направо
        std::cout << std::endl;
    }

    // Правый горизонтальный
    void printLevelRight() {
        privateLevel(levelRight); // На каждом уровне идём справа налево
        std::cout << std::endl;
    }

    ~binarySearchTree() {
        rm(head);
    }

};

enum modes {
    add,
    del,
    srch
};

int main() {

    binarySearchTree<int> tree;

    modes curMode = add;

    std::string input;

    while (std::cin >> input) {
        std::cout << "=========\n";
        if (input == "add") {
            curMode = add;
            continue;
        }
        if (input == "del") {
            curMode = del;
            continue;
        }
        if (input == "srch") {
            curMode = srch;
            continue;
        }
        if (input == "end") {
            return 0;
        }
        if (input == "pFL") {
            tree.printForwardLeft();
            continue;
        }
        if (input == "pFR") {
            tree.printForwardRight();
            continue;
        }
        if (input == "pRL") {
            tree.printReversedLeft();
            continue;
        }
        if (input == "pRR") {
            tree.printReversedRight();
            continue;
        }
        if (input == "pLL") { // Левый горизонтальный
            tree.printLevelLeft();
            continue;
        }
        if (input == "pLR") { // Правый горизонтальный
            tree.printLevelRight();
            continue;
        }
        int tmp = std::stoi(input);
        switch (curMode) {
            case add: {
                tree.add(tmp);
                tree.print();
                break;
            }
            case del: {
                std::cout << (tree.remove(tmp) ? "Removed\n": "Non existed\n");
                tree.print();
                break;
            }
            case srch: {
                std::cout << (tree.find(tmp) ? "Finded\n" : "Non exist\n");
                tree.print();
                break;
            }
            default: return 1;

        }

    }
    return 0;
}
