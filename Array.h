#pragma once
#include <cassert>
#include <new>  // std::nothrow

template<class T>
class Array
{
public:
    
    explicit Array(int size)
        : m_array(nullptr), m_maxSize(0), m_numElements(0)
    {
        if (size > 0) {
            m_maxSize = size;
            m_array = new (std::nothrow) T[m_maxSize];
            assert(m_array != nullptr);
           
            for (int i = 0; i < m_maxSize; ++i) m_array[i] = T();
        }
    }

  
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    virtual ~Array() {
        delete[] m_array;
        m_array = nullptr;
        m_maxSize = 0;
        m_numElements = 0;
    }

   
    inline int GetSize()     const { return m_numElements; }
    inline int GetMaxSize()  const { return m_maxSize; }
    inline bool IsEmpty()    const { return m_numElements == 0; }
 

    T& operator[](int index) {
        assert(index >= 0 && index < m_numElements);
        return m_array[index];
    }
    const T& operator[](int index) const {
        assert(index >= 0 && index < m_numElements);
        return m_array[index];
    }

   
    virtual void push(T val) = 0;   
    virtual int  search(T val) const = 0; 

   
    void pop() {
        if (m_numElements > 0) {
           
            --m_numElements;
        }
    }

    
    void remove(int index) {
        assert(m_array != nullptr);
        assert(index >= 0 && index < m_numElements);
        for (int i = index; i < m_numElements - 1; ++i) {
            m_array[i] = m_array[i + 1];
        }
        --m_numElements;
    }

protected:
    T* m_array = nullptr; 
    int m_maxSize = 0;       
    int m_numElements = 0;       
    
    void ensureOneMore() {
        if (m_numElements + 1 > m_maxSize) {
            Expand();
        }
    }

    
    bool Expand() {
        int newCap = (m_maxSize < 2) ? 2 : 1;
        while (newCap <= m_maxSize) newCap <<= 1;

        T* temp = new (std::nothrow) T[newCap];
        assert(temp != nullptr);

  
        for (int i = 0; i < newCap; ++i) temp[i] = T();

        for (int i = 0; i < m_numElements; ++i) temp[i] = m_array[i];

        delete[] m_array;
        m_array = temp;
        m_maxSize = newCap;
        return true;
    }
};
