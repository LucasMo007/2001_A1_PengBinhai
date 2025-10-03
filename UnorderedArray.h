#pragma once
#include "Array.h"

template<class T>
class UnorderedArray : public Array<T>
{
    using Base = Array<T>;
public:
    explicit UnorderedArray(int size) : Base(size) {}

   
    void push(T val) override
    {
        this->ensureOneMore();
        this->m_array[this->m_numElements++] = val;
    }

    
    int search(T val) const override
    {
        for (int i = 0; i < this->m_numElements; ++i) {
            if (this->m_array[i] == val) return i;
        }
        return -1;
    }
};
