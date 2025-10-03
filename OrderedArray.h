#pragma once
#include "Array.h"

template<class T>
class OrderedArray : public Array<T>
{
    using Base = Array<T>;
public:
    explicit OrderedArray(int size, bool allowDuplicates = false)
        : Base(size), m_allowDup(allowDuplicates) {
    }

  
    void push(T val) override
    {
        this->ensureOneMore();

        // lower_bound
        int first = 0, last = this->m_numElements;
        while (first < last) {
            int mid = first + ((last - first) >> 1);
            if (this->m_array[mid] < val) first = mid + 1;
            else last = mid;
        }
        int pos = first;

       
        if (!m_allowDup && pos < this->m_numElements) {
            const T& cur = this->m_array[pos];
            if (!(cur < val) && !(val < cur)) {
                return; 
            }
        }

    
        for (int i = this->m_numElements; i > pos; --i) {
            this->m_array[i] = this->m_array[i - 1];
        }
        this->m_array[pos] = val;
        ++this->m_numElements;
    }

    
    int search(T val) const override
    {
        if (this->m_numElements == 0) return -1;
        int l = 0, r = this->m_numElements - 1;
        while (l <= r) {
            int m = l + ((r - l) >> 1);
            if (this->m_array[m] < val) l = m + 1;
            else if (val < this->m_array[m]) r = m - 1;
            else return m;
        }
        return -1;
    }

private:
    bool m_allowDup;
};
