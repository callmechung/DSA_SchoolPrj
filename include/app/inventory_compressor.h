#ifndef INVENTORY_COMPRESSOR_H
#define INVENTORY_COMPRESSOR_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
#include "inventory.h"
#include "hash/xMap.h"
#include "heap/Heap.h"
#include "list/XArrayList.h"

template <int treeOrder>
class HuffmanTree
{
public:
    struct HuffmanNode
    {
        char symbol;
        int freq;
        XArrayList<HuffmanNode *> children;

        HuffmanNode(char s, int f) : symbol(s), freq(f) {} // Leaf node
        HuffmanNode(int f, const XArrayList<HuffmanNode *> &childs)
            : symbol('\0'), freq(f), children(childs) {} // Internal node
    };

    HuffmanTree();
    ~HuffmanTree();

    void build(XArrayList<pair<char, int>> &symbolsFreqs);
    void generateCodes(xMap<char, std::string> &table);
    std::string decode(const std::string &huffmanCode);

    // Thêm operator<< làm hàm friend
    friend std::ostream &operator<<(std::ostream &os, const std::pair<HuffmanNode *, int> &p)
    {
        if (p.first->children.empty())
        {
            os << "(" << p.first->symbol << ", " << p.first->freq << ", " << p.second << ")";
        }
        else
        {
            os << "(internal, " << p.first->freq << ", " << p.second << ")";
        }
        return os;
    }

private:
    HuffmanNode *root;

    // Convert from decimal to hexa
    char indexToChar(int index) const
    {
        if (index < 10)
            return '0' + index;
        return 'a' + (index - 10); // 10-15: a-f
    }

    // Convert from hexa to dec
    int charToIndex(char c) const
    {
        if (c >= '0' && c <= '9')
            return c - '0';
        if (c >= 'a' && c <= 'f')
            return 10 + (c - 'a');
        return -1;
    }

    // Duyệt cây tạo mã
    void traverse(HuffmanNode *node, string code, xMap<char, std::string> &table) const
    {
        if (node->children.empty()) // leaf
        {
            table.put(node->symbol, code); // Included dummy
            return;
        }

        // Duyệt node con
        for (int i = 0; i < node->children.size(); i++)
            traverse(node->children.get(i), code + indexToChar(i), table);
    }

    // Hỗ trợ xoá node -> destructor
    void clear(HuffmanNode *node)
    {
        if (node == nullptr)
            return;
        for (int i = 0; i < node->children.size(); i++)
            clear(node->children.get(i));
        delete node;
    }
};

template <int treeOrder>
class InventoryCompressor
{
public:
    InventoryCompressor(InventoryManager *manager);
    ~InventoryCompressor();

    void buildHuffman();
    void printHuffmanTable();
    std::string productToString(const List1D<InventoryAttribute> &attributes, const std::string &name);
    std::string encodeHuffman(const List1D<InventoryAttribute> &attributes, const std::string &name);
    std::string decodeHuffman(const std::string &huffmanCode, List1D<InventoryAttribute> &attributesOutput, std::string &nameOutput);

private:
    xMap<char, std::string> *huffmanTable;
    InventoryManager *invManager;
    HuffmanTree<treeOrder> *tree;

    static int charHashFunc(char &key, int tableSize)
    {
        return static_cast<int>(key) % tableSize;
    }
};

#endif // INVENTORY_COMPRESSOR_H

template <int treeOrder>
HuffmanTree<treeOrder>::HuffmanTree()
{
    this->root = nullptr;
}

template <int treeOrder>
HuffmanTree<treeOrder>::~HuffmanTree()
{
    //  Delete travel duyet cay
    this->clear(root);
}

template <int treeOrder>
void HuffmanTree<treeOrder>::build(XArrayList<pair<char, int>> &symbolsFreqs)
{
    if (symbolsFreqs.size() == 0)
    {
        this->root = nullptr;
        return;
    }

    // Calculate dummy_nodes needed
    int L = symbolsFreqs.size();
    int dummyCount;
    if (L < treeOrder)
        dummyCount = treeOrder - L;
    else
    {
        int mod = treeOrder - 1;
        dummyCount = (mod - ((L - 1) % mod)) % mod;
    }

    // Create Min Heap <HuffmanNode, order>
    Heap<pair<HuffmanNode *, int>>
    heap([](pair<HuffmanNode *, int> &a, pair<HuffmanNode *, int> &b) -> int
         {
        if (a.first->freq < b.first->freq) return -1; // Compare freq
        if (a.first->freq > b.first->freq) return 1;
        if (a.first->freq == b.first->freq)
            return a.second < b.second ? -1 : 1;      // Compare order
        return 0; });

    int order = 0; // Order of node in heap

    // Add orginal value & order
    for (int i = 0; i < L; i++)
    {
        HuffmanNode *node = new HuffmanNode(symbolsFreqs.get(i).first,
                                            symbolsFreqs.get(i).second);
        heap.push(make_pair(node, order++));
    }

    // Add dummynote & order
    for (int i = 0; i < dummyCount; i++)
    {
        HuffmanNode *node = new HuffmanNode('\0', 0);
        heap.push(make_pair(node, order++));
    }

    // Build Tree
    while (heap.size() > 1)
    {
        XArrayList<HuffmanNode *> children;
        int totalFreq = 0;
        int nodes_taked = min(treeOrder, heap.size());
        for (int i = 0; i < nodes_taked; i++)
        {
            pair<HuffmanNode *, int> p = heap.pop();
            HuffmanNode *node = p.first;
            totalFreq += node->freq;
            children.add(node);
        }

        HuffmanNode *internal_node = new HuffmanNode(totalFreq, children);
        heap.push(make_pair(internal_node, order++));
    }

    pair<HuffmanNode *, int> p = heap.pop();
    root = p.first;
}

template <int treeOrder>
void HuffmanTree<treeOrder>::generateCodes(xMap<char, std::string> &table)
{
    if (!root)
        return;
    string code = "";
    traverse(root, code, table);
}

template <int treeOrder>
std::string HuffmanTree<treeOrder>::decode(const std::string &huffmanCode)
{
    if (root == nullptr || huffmanCode.empty())
        return "\\x00";

    std::string result;
    HuffmanNode *current = root;

    for (char c : huffmanCode)
    {
        int index = charToIndex(c);
        if (index < 0 || index >= treeOrder)
            return "\\x00";
        current = current->children.get(index);
        if (current->children.empty()) // Leaf
        {
            (current->symbol != '\0') ? result += current->symbol : result += "\\x00";
            current = root; // Backk to root
        }
    }

    return result;
}

template <int treeOrder>
InventoryCompressor<treeOrder>::InventoryCompressor(InventoryManager *manager)
{
    // TODO
    this->invManager = manager;
    this->tree = new HuffmanTree<treeOrder>();                       // Tạo cây
    this->huffmanTable = new xMap<char, std::string>(&charHashFunc); // Tạo bảng
}

template <int treeOrder>
InventoryCompressor<treeOrder>::~InventoryCompressor()
{
    delete tree;
    delete huffmanTable;
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::buildHuffman()
{
    // Tạo bảng tần số cho từng ký tự
    xMap<char, int> freqMap(&charHashFunc);
    for (int i = 0; i < this->invManager->size(); i++)
    {
        string product = this->productToString(this->invManager->getProductAttributes(i),
                                               this->invManager->getProductName(i));
        for (char c : product)
        {
            if (freqMap.containsKey(c))
                freqMap.put(c, freqMap.get(c) + 1); // Tăng tần số
            else
                freqMap.put(c, 1); // Thêm ký tự mới
        }
    }

    // Convert thành symbolsFreq <ký tự, tần số>
    XArrayList<pair<char, int>> symbolsFreqs;
    DLinkedList<char> keys = freqMap.keys();
    for (char ch : keys)
        symbolsFreqs.add(make_pair(ch, freqMap.get(ch)));

    // Sort symbolsFreq: ascending order of character
    for (int i = 0; i < symbolsFreqs.size() - 1; i++)
    {
        for (int j = i + 1; j < symbolsFreqs.size(); j++)
        {
            if (symbolsFreqs.get(i).first > symbolsFreqs.get(j).first)
            {
                auto temp = symbolsFreqs.get(i);
                symbolsFreqs.get(i) = symbolsFreqs.get(j);
                symbolsFreqs.get(j) = temp;
            }
        }
    }
    // Build Huffman tree
    tree->build(symbolsFreqs);

    // Generates huffmancode
    tree->generateCodes(*huffmanTable);
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::printHuffmanTable()
{
    DLinkedList<char> keys = huffmanTable->keys();
    for (char ch : keys)
    {
        std::cout << "'" << ch << "' : " << huffmanTable->get(ch) << std::endl;
    }
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::productToString(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    // name:(atrb1: val1), (atr2: val2), ...
    std::stringstream ss;
    ss << name << ":"; // name:
    for (int i = 0; i < attributes.size(); i++)
    {
        if (i > 0)
            ss << ", ";
        ss << "(" << attributes.get(i).name << ": " << std::fixed << std::setprecision(6) << attributes.get(i).value << ")";
    }
    return ss.str();
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::encodeHuffman(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    // Convert dữ liệu -> string
    std::string product = productToString(attributes, name);

    std::string encoded;
    for (char c : product)
        encoded += huffmanTable->get(c);
    return encoded;
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::decodeHuffman(const std::string &huffmanCode, List1D<InventoryAttribute> &attributesOutput, std::string &nameOutput)
{
    // Convert huffmancode về chuỗi gốc
    std::string decoded = tree->decode(huffmanCode);

    attributesOutput = List1D<InventoryAttribute>();
    nameOutput = "";

    if (decoded == "\\x00")
        return decoded;
    // Tìm vị trí dấu :
    size_t colonPos = decoded.find(':');
    if (colonPos == std::string::npos)
        return "\\x00";

    nameOutput = decoded.substr(0, colonPos); // Lấy tên sản phẩm
    std::string attribute = decoded.substr(colonPos + 1);

    size_t start = 0;
    while (start < attribute.size())
    {
        size_t leftParen = attribute.find('(', start);  // find (
        size_t colon = attribute.find(':', leftParen);  // find : in (:)
        size_t rightParen = attribute.find(')', colon); // find )
        // out if npos
        if (leftParen == std::string::npos || rightParen == std::string::npos || rightParen == std::string::npos)
            break;
        // Lấy tên thuộc tính
        std::string attrName = attribute.substr(leftParen + 1, colon - leftParen - 1);
        // Lấy giá trị
        std::string attrValueStr = attribute.substr(colon + 1, rightParen - colon - 1);
        // Add output
        double attrValue = std::stod(attrValueStr); // Convert to number
        attributesOutput.add(InventoryAttribute(attrName, attrValue));

        start = rightParen + 1; // next unit
    }

    return decoded;
}