#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

// -------------------- List1D --------------------
template <typename T>
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D();
    List1D<T> &operator=(const List1D<T> &other);
    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    void removeAt(int index); // Topping

    //! thêm hàm này
    string toString() const;
    template <typename U> //! thêm vào  để chạy test
    friend ostream &operator<<(ostream &os, const List1D<T> &list);
};

template <typename T>
class List2D
{
private:
    IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D();
    List2D<T> &operator=(const List2D<T> &other);
    int rows() const;
    //! thêm hàm này

    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    void removeAt(int index); // Topping
    string toString() const;
    template <typename U> //! thêm vào  để chạy test
    friend ostream &operator<<(ostream &os, const List2D<T> &matrix);
};
struct InventoryAttribute
{
    string name;
    double value;
    //! thêm
    InventoryAttribute() : name(""), value(0.0) {} // Constructor mặc định
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
    //! thêm
    // Định nghĩa toán tử so sánh ==
    bool operator==(const InventoryAttribute &other) const
    {
        return name == other.name && value == other.value;
    }
    // Toán tử in ra ostream
    friend std::ostream &operator<<(std::ostream &os, const InventoryAttribute &attr)
    {
        return os << attr.toString();
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;

public:
    InventoryManager();

    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);

    InventoryManager(const InventoryManager &other);

    int size() const;

    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix() const;
    List1D<string> getProductNames() const;
    List1D<int> getQuantities() const;
    string toString() const;
};

// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D()
{
    // TODO
    this->pList = new XArrayList<T>();
    // Sử dụng XArrayList làm danh sách nội bộ
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    // TODO
    this->pList = new XArrayList<T>();

    for (int i = 0; i < num_elements; i++)
        this->pList->add(T());
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    // TODO
    this->pList = new XArrayList<T>();

    for (int i = 0; i < num_elements; i++)
    {
        this->pList->add(array[i]);
    }
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    // TODO
    this->pList = new XArrayList<T>();
    for (int i = 0; i < other.size(); i++)
    {
        pList->add(other.get(i));
    }
}

template <typename T>
List1D<T>::~List1D()
{
    // TODO
    for (int i = this->size(); i > 0; i--)
    {
        this->removeAt(0);
    }
    delete this->pList;
}

template <typename T>
List1D<T> &List1D<T>::operator=(const List1D<T> &other)
{
    if (this != &other)
    {
        // RemoveInternalData
        for (int i = this->size(); i > 0; i--)
            this->removeAt(0);
        // Add data
        for (int i = 0; i < other.size(); i++)
            pList->add(other.get(i));
    }

    return *this;
}

template <typename T>
int List1D<T>::size() const
{
    // TODO
    return this->pList->size();
}

template <typename T>
T List1D<T>::get(int index) const
{
    // TODO
    return this->pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    // TODO
    if (index == this->size())
    {
        pList->add(value); // Append value
    }
    else
    {
        pList->get(index) = value; // Change value
    }
}

template <typename T>
void List1D<T>::add(const T &value)
{
    // TODO
    this->pList->add(value);
}

template <typename T>
void List1D<T>::removeAt(int index)
{
    pList->removeAt(index);
}

template <typename T>
string List1D<T>::toString() const
{
    // TODO
    return this->pList->toString();
}

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list)
{
    os << list.toString();
    return os;
}

// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D()
{
    // TODO
    this->pMatrix = new XArrayList<IList<T> *>();
}

template <typename T>
List2D<T> &List2D<T>::operator=(const List2D<T> &other)
{
    if (this != &other)
    {
        while (this->rows() != 0)
            this->removeAt(0);
        for (int i = 0; i < other.rows(); i++)
        {
            this->setRow(i, other.getRow(i));
        }
    }
    return *this;
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows)
{
    // Create new XArrayList hold Ilist* as elements
    this->pMatrix = new XArrayList<IList<T> *>();

    for (int i = 0; i < num_rows; i++)
    {
        // Thêm dữ liệu cho từng row
        IList<T> *new_Row = new XArrayList<T>();

        List1D<T> temp = array[i];

        for (int j = 0; j < temp.size(); j++)
        {
            new_Row->add(temp.get(j)); // HERE
        }

        // Thêm row mới vào ma trận
        this->pMatrix->add(new_Row);
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    // TODO
    this->pMatrix = new XArrayList<IList<T> *>();

    for (int i = 0; i < other.rows(); i++)
    {
        // Lấy giá trị từ other
        List1D<T> new_Row = other.getRow(i); // Trả ra copy dạng 1d của row trong pMatrix

        // Thêm giá trị vào pMatrix
        this->setRow(this->rows(), new_Row);
    }
}

template <typename T>
List2D<T>::~List2D()
{
    // TODO
    for (int i = this->rows() - 1; i >= 0; i--)
    {
        IList<T> *row = this->pMatrix->get(i);
        row->clear(); // Clear internalData
        this->removeAt(i);
    }
    delete pMatrix;
}

template <typename T>
int List2D<T>::rows() const
{
    return this->pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row)
{
    // TODO
    if (rowIndex < 0 || rowIndex > this->rows())
    {
        throw std::out_of_range("Index is out of range!");
    }

    if (rowIndex == this->rows())
    {
        this->pMatrix->add(new XArrayList<T>());
    }

    IList<T> *current_row = this->pMatrix->get(rowIndex);
    if (!current_row->empty())
    {
        current_row->clear();
    }

    for (int i = 0; i < row.size(); i++)
    {
        current_row->add(row.get(i));
    }
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    // TODO
    List1D<T> current_row = getRow(rowIndex);
    if (colIndex < 0 || colIndex >= current_row.size())
    {
        throw std::out_of_range("Index is out of range!");
    }

    return current_row.get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const
{
    // TODO
    if (rowIndex < 0 || rowIndex >= this->rows())
    {
        throw std::out_of_range("Index is out of range!");
    }

    IList<T> *current_row = this->pMatrix->get(rowIndex);
    List1D<T> row_copy;
    for (int i = 0; i < current_row->size(); i++)
    {
        row_copy.add(current_row->get(i));
    }
    return row_copy;
}

template <typename T>
void List2D<T>::removeAt(int index)
{
    if (index < 0 || index >= this->rows())
    {
        throw std::out_of_range("Index is out of range!");
    }
    delete this->pMatrix->get(index);
    this->pMatrix->removeAt(index);
}

template <typename T>
string List2D<T>::toString() const
{
    // TODO
    stringstream result;
    result << "[";

    for (int i = 0; i < this->rows(); i++)
    {
        List1D<T> current_row = this->getRow(i);
        result << current_row.toString();
        if (i < this->rows() - 1)
        {
            result << ", ";
        }
    }
    result << "]";
    return result.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix)
{
    // TODO
    os << matrix.toString();
    return os;
}

// -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager()
{
    // TODO
    this->attributesMatrix = List2D<InventoryAttribute>();
    this->productNames = List1D<string>();
    this->quantities = List1D<int>();
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities)
{
    // TODO
    this->attributesMatrix = matrix;
    this->productNames = names;
    this->quantities = quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    this->attributesMatrix = other.getAttributesMatrix();
    this->productNames = other.getProductNames();
    this->quantities = other.getQuantities();
}

int InventoryManager::size() const
{
    // TODO
    return this->productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
    if (index < 0 || index > this->size() - 1)
    {
        throw out_of_range("Index is invalid!");
    }

    return getAttributesMatrix().getRow(index);
}

string InventoryManager::getProductName(int index) const
{
    // TODO
    if (index < 0 || index > this->size() - 1)
    {
        throw out_of_range("Index is invalid!");
    }

    return this->productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    if (index < 0 || index > this->size() - 1)
    {
        throw out_of_range("Index is invalid!");
    }

    return this->quantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity)
{
    // TODO
    if (index < 0 || index >= this->size())
    {
        throw out_of_range("Index is invalid!");
    }
    this->quantities.set(index, newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
    this->attributesMatrix.setRow(this->size(), attributes);
    this->productNames.add(name);
    this->quantities.add(quantity);
}

void InventoryManager::removeProduct(int index)
{
    // TODO
    if (index < 0 || index >= this->size())
    {
        throw out_of_range("Index is invalid!");
    }
    this->attributesMatrix.removeAt(index);
    this->productNames.removeAt(index);
    this->quantities.removeAt(index);
}

//! tăng dần của cái gì
List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                       const double &maxValue, int minQuantity, bool ascending) const
{
    // // TODO
    // // Lọc tên thuộc tính

    List1D<double> require_atr_val;
    List1D<string> require_name;
    List1D<int> require_quantity;

    for (int i = 0; i < this->size(); i++)
    {
        if (this->getProductQuantity(i) < minQuantity)
            continue;

        List1D<InventoryAttribute> temp = this->getProductAttributes(i);
        for (int j = 0; j < temp.size(); j++)
        {
            if (temp.get(j).name == attributeName && temp.get(j).value >= minValue && temp.get(j).value <= maxValue)
            {
                require_atr_val.add(temp.get(j).value);
                require_name.add(this->getProductName(i));
                require_quantity.add(this->getProductQuantity(i));
                break;
            }
        }
    }

    // Sort
    int current = 0;
    bool should_swap = false;
    while (current < require_name.size() && should_swap == false)
    {
        int walker = require_name.size() - 1;
        should_swap = true;
        while (walker > current)
        {
            if (ascending)
            {
                if (require_atr_val.get(walker) < require_atr_val.get(walker - 1) ||
                    (require_quantity.get(walker) < require_quantity.get(walker - 1) && require_atr_val.get(walker - 1) == require_atr_val.get(walker)))
                {
                    // Change Attribute
                    double temp_value = require_atr_val.get(walker);              // temp = small
                    require_atr_val.set(walker, require_atr_val.get(walker - 1)); // small = big
                    require_atr_val.set(walker - 1, temp_value);                  // big = temp = small

                    // Change quantity
                    int temp_quantites = require_quantity.get(walker);
                    require_quantity.set(walker, require_quantity.get(walker - 1));
                    require_quantity.set(walker - 1, temp_quantites);

                    // Change Name
                    string temp_name = require_name.get(walker);
                    require_name.set(walker, require_name.get(walker - 1));
                    require_name.set(walker - 1, temp_name);

                    should_swap = false;
                }
            }
            else
            {
                if (require_atr_val.get(walker) > require_atr_val.get(walker - 1) ||
                    (require_quantity.get(walker) >= require_quantity.get(walker - 1) && require_atr_val.get(walker) == require_atr_val.get(walker - 1)))
                {
                    // Change Attribute
                    double temp_value = require_atr_val.get(walker);              // temp = small
                    require_atr_val.set(walker, require_atr_val.get(walker - 1)); // small = big
                    require_atr_val.set(walker - 1, temp_value);                  // big = temp = small

                    // Change quantity
                    int temp_quantites = require_quantity.get(walker);
                    require_quantity.set(walker, require_quantity.get(walker - 1));
                    require_quantity.set(walker - 1, temp_quantites);

                    // Change Name
                    string temp_name = require_name.get(walker);
                    require_name.set(walker, require_name.get(walker - 1));
                    require_name.set(walker - 1, temp_name);
                    should_swap = false;
                }
            }
            walker = walker - 1;
        }
        current = current + 1;
    }

    return require_name;
}

void InventoryManager::removeDuplicates()
{
    // TODO
    for (int i = 0; i < this->size(); i++)
    {
        int j = i + 1;
        while (j < this->size())
        {

            if (this->getProductName(i) == this->getProductName(j) && attributesMatrix.getRow(i).toString() == attributesMatrix.getRow(j).toString())
            {
                // Cộng dồn số lượng
                this->quantities.set(i, quantities.get(i) + quantities.get(j));

                // Xoá copy
                this->quantities.removeAt(j);
                this->attributesMatrix.removeAt(j);
                this->productNames.removeAt(j);
            }
            else
            {
                j++;
            }
        }
    }
}

//! Hàm này có gọi removeDuplicates hay không
InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                         const InventoryManager &inv2)
{
    // TODO
    InventoryManager result = InventoryManager(inv1);
    for (int i = 0; i < inv2.size(); i++)
    {
        int size = result.size();
        result.attributesMatrix.setRow(size, inv2.attributesMatrix.getRow(i));
        result.productNames.add(inv2.productNames.get(i));
        result.quantities.add(inv2.quantities.get(i));
    }

    return result;
}

void InventoryManager::split(InventoryManager &section1,
                             InventoryManager &section2,
                             double ratio) const
{
    // TODO
    // if (ratio < 0 || ratio > 1)
    // {
    //     throw out_of_range("Index is invalid!");
    // }
    int size1 = section1.size();
    for (int i = 0; i < size1; i++)
    {
        section1.removeProduct(0);
    }
    int size2 = section2.size();
    for (int i = 0; i < size2; i++)
    {
        section2.removeProduct(0);
    }

    double split = this->size() * ratio;

    size1 = (split - (int)split <= 1e-9) ? (int)split : (int)split + 1;
    size2 = this->size() - size1;

    // Add vào section1
    for (int i = 0; i < size1; i++)
    {
        section1.addProduct(this->getProductAttributes(i), this->getProductName(i), this->getProductQuantity(i));
        cout << i << ", " << endl;
    }
    cout << "1 done" << endl;
    // Add vào section2
    for (int i = size1; i < this->size(); i++)
    {
        section2.addProduct(this->getProductAttributes(i), this->getProductName(i), this->getProductQuantity(i));
        cout << i << ", " << endl;
    }
    cout << "2 done" << endl;
}

List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const
{
    // TODO
    return this->attributesMatrix;
}

List1D<string> InventoryManager::getProductNames() const
{
    // TODO
    return this->productNames;
}

List1D<int> InventoryManager::getQuantities() const
{
    // TODO
    return this->quantities;
}

string InventoryManager::toString() const
{
    // TODO
    stringstream result;
    result << "InventoryManager[" << '\n';

    result << "  AttributesMatrix: " << this->attributesMatrix.toString() << ",\n";
    result << "  ProductNames: " << this->productNames.toString() << ",\n";
    result << "  Quantities: " << this->quantities.toString();

    result << "\n]";
    return result.str();
}

#endif /* INVENTORY_MANAGER_H */
