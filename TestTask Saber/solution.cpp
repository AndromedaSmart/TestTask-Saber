/*
 * Saber Interactive C++ Programmer Test
 * 
 * Last name, first name, patronymic: Sorokin Andrey
 * Date of completion: 08.11.2025
 * Approximate time spent: 1 hour
 */

#include <cstdio>
#include <cstring>
#include <string>
#include <map>
#include <vector>

// ============================================================================
// TASK 1: Remove Duplicate Characters
// ============================================================================
// Remove duplicate characters from a string in-place.
// Example: "AAA BBB AAA" -> "ABA"
// Restrictions: Cannot use library functions/classes that solve this problem
//               (e.g., std::bitset)

void RemoveDups(char* str) {
    if (str == nullptr || *str == '\0') {
        return;
    }
    char* write = str;
    char* read = str;
    
    while (*read != '\0') {
        if (write == str || *read != *(write - 1)) {
            *write = *read;
            ++write;
        }
        ++read;
    }
    *write = '\0';
    
    write = str;
    read = str;
    
    while (*read != '\0') {
        if (*read != ' ') {
            *write = *read;
            ++write;
        }
        ++read;
    }
    *write = '\0';
}

// ============================================================================
// TASK 2: Print Binary Representation
// ============================================================================
// Write a function that takes a signed integer and prints its binary
// representation as it appears in memory (byte by byte)

void PrintBinary(int value) {

    unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
    int size = sizeof(int);
    
    for (int i = 0; i < size; ++i) {
        unsigned char byte = bytes[i];
        
        for (int bit = 7; bit >= 0; --bit) {
            printf("%d", (byte >> bit) & 1);
        }
        
        if (i < size - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

// ============================================================================
// TASK 3: Serialize and Deserialize Doubly Linked List
// ============================================================================
// Implement serialization and deserialization functions for a doubly linked list.
// Data must be written in binary format.
// Expected algorithmic complexity - less than quadratic.
// Note: ListNode structure cannot be modified
// STL can be used for this task

struct ListNode {
    ListNode* prev = nullptr; // указатель на предыдущий элемент списка, либо `nullptr` в случае начала списка
    ListNode* next = nullptr;
    ListNode* rand = nullptr; // указатель на произвольный элемент данного списка, либо `nullptr`
    std::string data; // произвольные пользовательские данные
};

class List {
public:
    void Serialize(FILE* file); // сохранение списка в файл, файл открыт с помощью `fopen(path, "wb")`
    void Deserialize(FILE* file); // восстановление списка из файла, файл открыт с помощью `fopen(path, "rb")`
    
    // Методы для заполнения списка
    void PushBack(const std::string& data) {
        ListNode* newNode = new ListNode();
        newNode->data = data;
        newNode->prev = tail;
        newNode->next = nullptr;
        
        if (tail != nullptr) {
            tail->next = newNode;
        } else {
            head = newNode;
        }
        tail = newNode;
        ++count;
    }
    
    void SetRand(ListNode* node, ListNode* randNode) {
        if (node != nullptr) {
            node->rand = randNode;
        }
    }
    
    ListNode* GetHead() const { return head; }
    ListNode* GetTail() const { return tail; }
    int GetCount() const { return count; }
    
    ~List() {
        Clear();
    }
    
    void Clear() {
        ListNode* current = head;
        while (current != nullptr) {
            ListNode* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }
    
private:
    ListNode* head = nullptr;
    ListNode* tail = nullptr;
    int count = 0;
};

void List::Serialize(FILE* file) {
    if (file == nullptr) {
        return;
    }
    
    // Создаем маппинг указателей на индексы для O(n) сложности
    std::map<ListNode*, int> nodeToIndex;
    ListNode* current = head;
    int index = 0;
    
    // Первый проход: создаем маппинг указателей на индексы
    while (current != nullptr) {
        nodeToIndex[current] = index++;
        current = current->next;
    }
    
    // Сохраняем количество элементов
    fwrite(&count, sizeof(int), 1, file);
    
    // Второй проход: сохраняем данные каждого элемента
    current = head;
    while (current != nullptr) {
        // Сохраняем длину строки
        int dataLength = static_cast<int>(current->data.length());
        fwrite(&dataLength, sizeof(int), 1, file);
        
        // Сохраняем саму строку
        if (dataLength > 0) {
            fwrite(current->data.c_str(), sizeof(char), dataLength, file);
        }
        
        // Сохраняем индекс элемента, на который указывает rand (или -1 если nullptr)
        int randIndex = -1;
        if (current->rand != nullptr) {
            randIndex = nodeToIndex[current->rand];
        }
        fwrite(&randIndex, sizeof(int), 1, file);
        
        current = current->next;
    }
}

void List::Deserialize(FILE* file) {
    if (file == nullptr) {
        return;
    }
    
    // Очищаем существующий список
    Clear();
    
    // Читаем количество элементов
    int elementCount = 0;
    if (fread(&elementCount, sizeof(int), 1, file) != 1) {
        return;
    }
    
    if (elementCount == 0) {
        return;
    }
    
    // Вектор для хранения указателей на созданные узлы
    std::vector<ListNode*> nodes(elementCount);
    std::vector<int> randIndices(elementCount);
    
    // Первый проход: создаем все узлы и читаем данные
    for (int i = 0; i < elementCount; ++i) {
        ListNode* newNode = new ListNode();
        
        // Читаем длину строки
        int dataLength = 0;
        if (fread(&dataLength, sizeof(int), 1, file) != 1) {
            // Очистка в случае ошибки
            for (int j = 0; j <= i; ++j) {
                delete nodes[j];
            }
            return;
        }
        
        // Читаем саму строку
        if (dataLength > 0) {
            std::vector<char> buffer(dataLength);
            if (fread(buffer.data(), sizeof(char), dataLength, file) != static_cast<size_t>(dataLength)) {
                // Очистка в случае ошибки
                for (int j = 0; j <= i; ++j) {
                    delete nodes[j];
                }
                return;
            }
            newNode->data = std::string(buffer.data(), dataLength);
        }
        
        // Читаем индекс rand
        int randIndex = -1;
        if (fread(&randIndex, sizeof(int), 1, file) != 1) {
            // Очистка в случае ошибки
            for (int j = 0; j <= i; ++j) {
                delete nodes[j];
            }
            return;
        }
        randIndices[i] = randIndex;
        
        // Устанавливаем связи prev и next
        if (i > 0) {
            newNode->prev = nodes[i - 1];
            nodes[i - 1]->next = newNode;
        } else {
            head = newNode;
        }
        
        nodes[i] = newNode;
    }
    
    tail = nodes[elementCount - 1];
    count = elementCount;
    
    // Второй проход: восстанавливаем связи rand
    for (int i = 0; i < elementCount; ++i) {
        if (randIndices[i] >= 0 && randIndices[i] < elementCount) {
            nodes[i]->rand = nodes[randIndices[i]];
        }
    }
}

// ============================================================================
// Test Cases
// ============================================================================

int main() {
    // Test Task 1
    printf("=== Task 1: RemoveDups ===\n");
    
    char test1[] = "AAA BBB AAA";
    printf("Before: \"%s\"\n", test1);
    RemoveDups(test1);
    printf("After:  \"%s\"\n", test1);
    printf("Expected: \"ABA\"\n\n");
    
    char test2[] = "Hello World";
    printf("Before: \"%s\"\n", test2);
    RemoveDups(test2);
    printf("After:  \"%s\"\n", test2);
    printf("Expected: \"HeloWorld\" (consecutive duplicates removed, spaces removed)\n\n");
    
    char test3[] = "";
    printf("Before: \"%s\"\n", test3);
    RemoveDups(test3);
    printf("After:  \"%s\"\n", test3);
    printf("Expected: \"\"\n\n");
    
    char test4[] = "aaaa";
    printf("Before: \"%s\"\n", test4);
    RemoveDups(test4);
    printf("After:  \"%s\"\n", test4);
    printf("Expected: \"a\"\n\n");
    
    // Test Task 2
    printf("=== Task 2: PrintBinary ===\n");
    
    int test5 = 42;
    printf("Value: %d\n", test5);
    printf("Binary: ");
    PrintBinary(test5);
    printf("\n");
    
    int test6 = -1;
    printf("Value: %d\n", test6);
    printf("Binary: ");
    PrintBinary(test6);
    printf("\n");
    
    int test7 = 0;
    printf("Value: %d\n", test7);
    printf("Binary: ");
    PrintBinary(test7);
    printf("\n");
    
    int test8 = 255;
    printf("Value: %d\n", test8);
    printf("Binary: ");
    PrintBinary(test8);
    printf("\n");
    
    // Test Task 3
    printf("=== Task 3: List Serialize/Deserialize ===\n");
    
    // Создаем список
    List originalList;
    originalList.PushBack("First");
    originalList.PushBack("Second");
    originalList.PushBack("Third");
    originalList.PushBack("Fourth");
    
    // Устанавливаем случайные связи
    ListNode* head = originalList.GetHead();
    if (head != nullptr) {
        originalList.SetRand(head, head->next->next); // First -> Third
        if (head->next != nullptr) {
            originalList.SetRand(head->next, head); // Second -> First
            if (head->next->next != nullptr) {
                originalList.SetRand(head->next->next, head->next->next); // Third -> Third
                if (head->next->next->next != nullptr) {
                    originalList.SetRand(head->next->next->next, nullptr); // Fourth -> nullptr
                }
            }
        }
    }
    
    printf("Original list count: %d\n", originalList.GetCount());
    
    // Сериализуем список
    FILE* file = fopen("test_list.bin", "wb");
    if (file != nullptr) {
        originalList.Serialize(file);
        fclose(file);
        printf("List serialized successfully\n");
    } else {
        printf("Error: Could not open file for writing\n");
        return 1;
    }
    
    // Десериализуем список
    List deserializedList;
    file = fopen("test_list.bin", "rb");
    if (file != nullptr) {
        deserializedList.Deserialize(file);
        fclose(file);
        printf("List deserialized successfully\n");
    } else {
        printf("Error: Could not open file for reading\n");
        return 1;
    }
    
    printf("Deserialized list count: %d\n", deserializedList.GetCount());
    
    // Проверяем корректность десериализации
    bool isCorrect = true;
    ListNode* orig = originalList.GetHead();
    ListNode* deser = deserializedList.GetHead();
    int index = 0;
    
    while (orig != nullptr && deser != nullptr) {
        if (orig->data != deser->data) {
            printf("Error: Data mismatch at index %d: '%s' != '%s'\n", 
                   index, orig->data.c_str(), deser->data.c_str());
            isCorrect = false;
        }
        
        // Проверяем связи rand
        if (orig->rand != nullptr && deser->rand != nullptr) {
            // Находим соответствующие узлы в десериализованном списке
            ListNode* origRandData = orig->rand;
            ListNode* deserRandData = deser->rand;
            if (origRandData->data != deserRandData->data) {
                printf("Error: Rand link mismatch at index %d\n", index);
                isCorrect = false;
            }
        } else if (orig->rand != nullptr || deser->rand != nullptr) {
            printf("Error: Rand link null mismatch at index %d\n", index);
            isCorrect = false;
        }
        
        orig = orig->next;
        deser = deser->next;
        ++index;
    }
    
    if (orig != nullptr || deser != nullptr) {
        printf("Error: List length mismatch\n");
        isCorrect = false;
    }
    
    if (isCorrect) {
        printf("Serialization/Deserialization test PASSED\n");
    } else {
        printf("Serialization/Deserialization test FAILED\n");
    }
    
    // Удаляем тестовый файл
    remove("test_list.bin");
    
    return 0;
}

