#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <queue>

using namespace std;

// Структура узла дерева Хаффмана
struct Node {
    char symbol;
    int frequency; 
    Node* left;      
    Node* right;    

    // Конструктор для листового узла
    Node(char sym, int freq) {
        symbol = sym;
        frequency = freq;
        left = nullptr;
        right = nullptr;
    }

    // Конструктор для внутреннего узла
    Node(int freq, Node* leftChild, Node* rightChild) {
        symbol = ' ';    
        frequency = freq;
        left = leftChild;
        right = rightChild;
    }
};

// Компаратор для приоритетной очереди
// Приоритет тем выше, чем меньше частота узла

struct CompareNodes {
    bool operator()(Node* a, Node* b) {
        return (*a).frequency > (*b).frequency;
    }
};

// Подсчёт частот символов

map<char, int> countFrequencies(const string& text) {
    map<char, int> frequencies;
    for (int i = 0; i < (int)text.length(); ++i) {
        char symbol = text[i];
        frequencies[symbol]++;
    }
    return frequencies;
}

// Построение дерева Хаффмана

Node* buildHuffmanTree(const map<char, int>& frequencies) {
    // Все символы помещаются в приоритетную очередь
    priority_queue<Node*, vector<Node*>, CompareNodes> pq;

    // Для перебора map по индексу данные копируются в вектор
    vector<pair<char, int>> freqVec(frequencies.begin(), frequencies.end());
    for (int i = 0; i < (int)freqVec.size(); ++i) {
        char symbol = freqVec[i].first;
        int freq = freqVec[i].second;
        pq.push(new Node(symbol, freq));
    }

    // Если текст состоит из одного символа (или текст вида "аааа")
    if (pq.size() == 1) {
        Node* onlyNode = pq.top();
        pq.pop();
        return new Node((*onlyNode).frequency, onlyNode, nullptr);
    }

    // Объединяем два узла с наименьшими частотами, пока не останется один (корень)
    while (pq.size() > 1) {
        Node* leftChild  = pq.top(); pq.pop();
        Node* rightChild = pq.top(); pq.pop();

        int combinedFreq = (*leftChild).frequency + (*rightChild).frequency;
        Node* parent = new Node(combinedFreq, leftChild, rightChild);
        pq.push(parent);
    }

    return pq.top();
}

// Генерация кодов Хаффмана
// Рекурсивно обходим дерево: 
// влево добавляем "0"
// вправо добавляем "1"

void generateCodes(Node* node, const string& currentCode,
                   map<char, string>& codeTable) {
    if (node == nullptr) {
        return;
    }

    bool isLeaf = ((*node).left == nullptr && (*node).right == nullptr);
    if (isLeaf) {
        codeTable[(*node).symbol] = currentCode;
        return;
    }

    generateCodes((*node).left,  currentCode + "0", codeTable);
    generateCodes((*node).right, currentCode + "1", codeTable);
}

// Кодирование текста

string encodeText(const string& text, const map<char, string>& codeTable) {
    string encodedBits = "";
    for (int i = 0; i < (int)text.length(); ++i) {
        char symbol = text[i];
        encodedBits += codeTable.at(symbol);
    }
    return encodedBits;
}

// Декодирование битовой строки
// Шаг при встрече "0" влево, "1" вправо
// Дойдя до листа получаем символ и идем в начало

string decodeText(const string& encodedBits, Node* r) {
    string decodedText = "";
    Node* current = r;

    for (int i = 0; i < (int)encodedBits.length(); ++i) {
        char bit = encodedBits[i];
        if (bit == '0') {
            current = (*current).left;
        } else {
            current = (*current).right;
        }

        bool isLeaf = ((*current).left == nullptr && (*current).right == nullptr);
        if (isLeaf) {
            decodedText += (*current).symbol;
            current = r; // возвращаемся к корню
        }
    }

    return decodedText;
}

// Вывод таблицы кодов и статистики

void printCodeTable(const map<char, string>& codeTable,
                    const map<char, int>& frequencies) {
    cout << endl << "Huffman Code Table:" << endl;
    cout << "----------------------------" << endl;
    cout << "Symbol  | Frequency | Code" << endl;
    cout << "----------------------------" << endl;

    vector<pair<char, string>> tableVec(codeTable.begin(), codeTable.end());
    for (int i = 0; i < (int)tableVec.size(); ++i) {
        char sym  = tableVec[i].first;
        const string& code = tableVec[i].second;
        int freq = frequencies.at(sym);

        // Красиво отображаем управляющие символы
        if (sym == ' ') cout << "SPACE   | ";
        else if (sym == (char)10) cout << "NEWLINE | ";
        else cout << "'" << sym << "'     | ";

        cout << freq << "         | " << code << endl;
    }
    cout << "---------------------------------------------" << endl;
}

// Подсчёт эффективности сжатия

void printStats(const string& originalText,
                const string& encodedBits,
                const map<char, string>& codeTable,
                const map<char, int>& frequencies) {
    // Оригинальный размер. символ = 8 бит (ASCII)
    int originalBits = (int)originalText.size() * 8;

    // Сжатый размер. сумма (длина кода * частота) для каждого символа
    int compressedBits = (int)encodedBits.size();

    // Средняя длина
    double totalWeightedLength = 0;
    int totalChars = (int)originalText.size();
    
    vector<pair<char, string>> table(codeTable.begin(), codeTable.end());
    for (int i = 0; i < (int)table.size(); ++i) {
        char sym = table[i].first;
        int codeLen = (int)table[i].second.size();
        int freq = frequencies.at(sym);
        totalWeightedLength += (double)codeLen * freq;
    }
    double avgCodeLength = totalWeightedLength / totalChars;

    // Степень сжатия
    double compressionRatio = (double)originalBits / compressedBits;

    // Cохраненное место
    double spaceSaved = (1.0 - (double)compressedBits / originalBits) * 100.0;

    cout << endl << "Compression Statistics:" << endl;
    cout << "=============================================" << endl;
    cout << "Original size:       " << originalBits << " bits ("
         << originalText.size() << " bytes)" << endl;
    cout << "Compressed size:     " << compressedBits << " bits ("
         << (compressedBits + 7) / 8 << " bytes)" << endl;
    cout << "Avg code length:     " << avgCodeLength << " bits/symbol" << endl;
    cout << "Compression ratio:   " << compressionRatio << ":1" << endl;
    cout << "Space saved:         " << spaceSaved << "%" << endl;
    cout << "=============================================" << endl;
}


// Освобождение памяти дерева

void deleteTree(Node* node) {
    if (node == nullptr) return;
    deleteTree((*node).left);
    deleteTree((*node).right);
    delete node;
}


int main() {
    string example = 
        "This text was written by a 2nd year student of the IUSbd-03-24 group"
        "to check the operation of the code. I really tried, thank you";

    cout << "=== Huffman Algorithm Demonstration ===" << endl << endl;
    cout << "Input text (" << (int)example.size() << " characters):" << endl;
    cout << example << endl;

    // Подсчёт частот
    map<char, int> frequencies = countFrequencies(example);
    cout << endl << "Unique symbols: " << (int)frequencies.size() << endl;

    // Построение дерева
    Node* huffmanRoot = buildHuffmanTree(frequencies);

    // Генерация кодов
    map<char, string> codeTable;
    generateCodes(huffmanRoot, "", codeTable);
    printCodeTable(codeTable, frequencies);

    // Кодирование
    string encodedBits = encodeText(example, codeTable);

    // Статистика
    printStats(example, encodedBits, codeTable, frequencies);

    // Декодирование
    string decodedText = decodeText(encodedBits, huffmanRoot);

    // Проверка корректности
    cout << endl << "Decoding check:" << endl;
    if (decodedText == example) {
        cout << "Decoded text matches the original!" << endl;
    } else {
        cout << "ERROR: Decoded text does not match!" << endl;
    }

    // Освобождение памяти
    deleteTree(huffmanRoot);

    return 0;
}

