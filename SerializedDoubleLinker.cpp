#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <fstream>

// Узел двусвязного списка с произвольным указателем
struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* randomPointer = nullptr;
    std::string value;
};

class Serializer {
public:
    ListNode* loadFromFile(const std::string&);
    void saveToFile(ListNode*, const std::string&);
    ListNode* restoreFromFile(const std::string&);
    void clearList(ListNode*);
    void displayList(ListNode*);
};

// Загружает список из файла
ListNode* Serializer::loadFromFile(const std::string& inputFilename) {
    try {
        std::ifstream inputStream(inputFilename);
        if (!inputStream.is_open()) {
            throw std::runtime_error("Can't open the file.");
        }

        std::vector<ListNode*> nodes;
        std::vector<int> randomPointersIndexes;

        std::string currentLine;
        while (std::getline(inputStream, currentLine)) {
            if (currentLine.empty()) continue;

            auto separatorPosition = currentLine.find_last_of(';');
            if (separatorPosition != std::string::npos) {
                std::string value = currentLine.substr(0, separatorPosition);
                int pointerIndex = std::stoi(currentLine.substr(separatorPosition + 1));

                ListNode* node = new ListNode{ nullptr, nullptr, nullptr, value };
                nodes.push_back(node);
                randomPointersIndexes.push_back(pointerIndex);
            }
        }

        if (nodes.empty()) {
            return nullptr;
        }

        // Настройка связующих указателей
        for (size_t i = 0; i < nodes.size(); ++i) {
            if (i > 0) nodes[i]->prev = nodes[i - 1];
            if (i < nodes.size() - 1) nodes[i]->next = nodes[i + 1];
        }

        // Настройка случайных указателей
        for (size_t i = 0; i < nodes.size(); ++i) {
            if (randomPointersIndexes[i] >= 0 &&
                randomPointersIndexes[i] < static_cast<int>(nodes.size())) {
                nodes[i]->randomPointer = nodes[randomPointersIndexes[i]];
            }
        }

        return nodes.front();
    }
    catch (const std::exception& e) {
        std::cerr << "Error loading list: " << e.what() << std::endl;
        return nullptr;
    }
}

// Сохраняет структуру списка в файл
void Serializer::saveToFile(ListNode* firstNode, const std::string& outputFilename) {
    if (!firstNode) return;

    try {
        std::ofstream outputStream(outputFilename);
        if (!outputStream.is_open()) {
            throw std::runtime_error("Cannot open file for writing.");
        }

        std::unordered_map<ListNode*, int> nodeMap;
        std::vector<ListNode*> allNodes;

        ListNode* currentNode = firstNode;
        int index = 0;
        while (currentNode) {
            nodeMap[currentNode] = index++;
            allNodes.push_back(currentNode);
            currentNode = currentNode->next;
        }

        outputStream << allNodes.size() << '\n'; // Количество узлов

        for (auto node : allNodes) {
            int randomIndex = node->randomPointer ? nodeMap[node->randomPointer] : -1;
            outputStream << randomIndex << '\n'
                << node->value.length() << '\n'
                << node->value << '\n';
        }

        outputStream.close();
    }
    catch (const std::exception& e) {
        std::cerr << "Error saving list: " << e.what() << std::endl;
    }
}

// Восстанавливает структуру списка из файла
ListNode* Serializer::restoreFromFile(const std::string& inputFilename) {
    try {
        std::ifstream inputStream(inputFilename);
        if (!inputStream.is_open()) {
            throw std::runtime_error("Can't open file for reading.");
        }

        int totalNodes;
        inputStream >> totalNodes;
        inputStream.ignore(); // Игнорируем символ новой строки

        if (totalNodes <= 0) {
            inputStream.close();
            return nullptr;
        }

        std::vector<ListNode*> allNodes(totalNodes);
        std::vector<int> randomPointersIndexes(totalNodes);

        for (int i = 0; i < totalNodes; ++i) {
            allNodes[i] = new ListNode{};

            inputStream >> randomPointersIndexes[i];
            inputStream.ignore();

            int lengthOfValue;
            inputStream >> lengthOfValue;
            inputStream.ignore();

            std::getline(inputStream, allNodes[i]->value);
        }

        inputStream.close();

        // Настраиваем связующие указатели
        for (int i = 0; i < totalNodes; ++i) {
            if (i > 0) allNodes[i]->prev = allNodes[i - 1];
            if (i < totalNodes - 1) allNodes[i]->next = allNodes[i + 1];
        }

        // Настраиваем случайные указатели
        for (int i = 0; i < totalNodes; ++i) {
            if (randomPointersIndexes[i] >= 0 &&
                randomPointersIndexes[i] < totalNodes) {
                allNodes[i]->randomPointer = allNodes[randomPointersIndexes[i]];
            }
        }

        return allNodes.front();
    }
    catch (const std::exception& e) {
        std::cerr << "Error restoring list: " << e.what() << std::endl;
        return nullptr;
    }
}

// Очищает память, занятую списком
void Serializer::clearList(ListNode* firstNode) {
    while (firstNode) {
        ListNode* temp = firstNode;
        firstNode = firstNode->next;
        delete temp;
    }
}

// Показывает элементы списка
void Serializer::displayList(ListNode* firstNode) {
    std::unordered_map<ListNode*, int> nodeMapping;
    ListNode* currentNode = firstNode;
    int index = 0;

    while (currentNode) {
        nodeMapping[currentNode] = index++;
        currentNode = currentNode->next;
    }

    currentNode = firstNode;
    index = 0;

    while (currentNode) {
        int randomIndex = currentNode->randomPointer ?
            nodeMapping[currentNode->randomPointer] :
            -1;

        std::cout << "Node " << index << ": \""
            << currentNode->value << "\" -> Random Pointer Index "
            << randomIndex << std::endl;

        currentNode = currentNode->next;
        index++;
    }
}

int main() {
    Serializer ser;

    ListNode* originalList = ser.loadFromFile("inlet.in");
    if (!originalList) {
        std::cerr << "Loading list failed." << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "\nOriginal list:\n";
    ser.displayList(originalList);

    std::cout << "\nSaving list to outlet.out...\n";
    ser.saveToFile(originalList, "outlet.out");

    std::cout << "\nRestoring list from outlet.out...\n";
    ListNode* restoredList = ser.restoreFromFile("outlet.out");

    if (restoredList) {
        std::cout << "\nRestored list:\n";
        ser.displayList(restoredList);
    }

    ser.clearList(originalList);
    ser.clearList(restoredList);

    return 0;
}