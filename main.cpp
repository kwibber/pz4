#include <iostream>
#include <stdexcept>
#include <algorithm>

class DynamicArray {
private:
    int* data;
    size_t size;

    bool isValidValue(int value) const {
        return value >= -100 && value <= 100;
    }

    bool isValidIndex(size_t index) const {
        return index < size;
    }

public:
    DynamicArray(size_t size) : size(size) {
        data = new int[size]();
    }

    ~DynamicArray() {
        delete[] data;
    }

    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new int[size];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    void print() const {
        std::cout << "[";
        for (size_t i = 0; i < size; ++i) {
            std::cout << data[i];
            if (i < size - 1) std::cout << ", ";
        }
        std::cout << "]\n";
    }

    void setValue(size_t index, int value) {
        if (!isValidIndex(index)) {
            throw std::out_of_range("Index out of bounds");
        }
        if (!isValidValue(value)) {
            throw std::invalid_argument("Value must be between -100 and 100");
        }
        data[index] = value;
    }

    int getValue(size_t index) const {
        if (!isValidIndex(index)) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }

    void pushBack(int value) {
        if (!isValidValue(value)) {
            throw std::invalid_argument("Value must be between -100 and 100");
        }
        
        int* newData = new int[size + 1];
        for (size_t i = 0; i < size; ++i) {
            newData[i] = data[i];
        }
        newData[size] = value;
        
        delete[] data;
        data = newData;
        ++size;
    }

    DynamicArray add(const DynamicArray& other) const {
        size_t maxSize = std::max(size, other.size);
        DynamicArray result(maxSize);
        
        for (size_t i = 0; i < maxSize; ++i) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 + val2;
        }
        return result;
    }

    DynamicArray diff(const DynamicArray& other) const {
        size_t maxSize = std::max(size, other.size);
        DynamicArray result(maxSize);
        
        for (size_t i = 0; i < maxSize; ++i) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 - val2;
        }
        return result;
    }

    size_t getSize() const { return size; }
    int* getData() const { return data; } 
};

class ExtendedDynamicArray : public DynamicArray {
public:
    ExtendedDynamicArray(size_t size) : DynamicArray(size) {}
    

    ExtendedDynamicArray(const DynamicArray& other) : DynamicArray(other) {}

    double average() const {
        if (getSize() == 0) {
            throw std::logic_error("Array is empty");
        }
        double sum = 0;
        for (size_t i = 0; i < getSize(); ++i) {
            sum += getValue(i);
        }
        return sum / getSize();
    }
    double median() {
        if (getSize() == 0) {
            throw std::logic_error("Array is empty");
        }
        int* sortedData = new int[getSize()];
        for (size_t i = 0; i < getSize(); ++i) {
            sortedData[i] = getValue(i);
        }
        
        std::sort(sortedData, sortedData + getSize());
        
        double result;
        if (getSize() % 2 == 0) {
            size_t mid = getSize() / 2;
            result = (sortedData[mid - 1] + sortedData[mid]) / 2.0;
        } else {
            result = sortedData[getSize() / 2];
        }
        
        delete[] sortedData;
        return result;
    }

    
    int min() const {
        if (getSize() == 0) {
            throw std::logic_error("Array is empty");
        }
        
        int minVal = getValue(0);
        for (size_t i = 1; i < getSize(); ++i) {
            if (getValue(i) < minVal) {
                minVal = getValue(i);
            }
        }
        return minVal;
    }

    
    int max() const {
        if (getSize() == 0) {
            throw std::logic_error("Array is empty");
        }
        
        int maxVal = getValue(0);
        for (size_t i = 1; i < getSize(); ++i) {
            if (getValue(i) > maxVal) {
                maxVal = getValue(i);
            }
        }
        return maxVal;
    }
};

int main() {
    ExtendedDynamicArray arr(5);
    arr.setValue(0, 3);
    arr.setValue(1, 1);
    arr.setValue(2, 4);
    arr.setValue(3, 2);
    arr.setValue(4, 5);
    
    std::cout << "Array: ";
    arr.print();
    
    std::cout << "Average: " << arr.average() << std::endl;
    std::cout << "Median: " << arr.median() << std::endl;
    std::cout << "Min: " << arr.min() << std::endl;
    std::cout << "Max: " << arr.max() << std::endl;
    
    
    ExtendedDynamicArray emptyArr(0);
    try {
        emptyArr.average();
    } catch (const std::logic_error& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}