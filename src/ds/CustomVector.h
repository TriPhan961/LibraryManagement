#pragma once
template <class T>
class CustomVector
{
    T *values = nullptr;
    int length = 0, capacity = 0;

public:
    ~CustomVector() { delete[] values; }
    int size() const { return length; }
    void append(const T &v)
    {
        if (length == capacity)
        {
            int c = capacity ? capacity * 2 : 8;
            T *n = new T[c];
            for (int i = 0; i < length; ++i)
                n[i] = values[i];
            delete[] values;
            values = n;
            capacity = c;
        }
        values[length++] = v;
    }
    T &at(int i) { return values[i]; }
    const T &at(int i) const { return values[i]; }
};
