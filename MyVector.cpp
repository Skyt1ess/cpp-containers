#include <iostream>
#include <memory>
#include <utility>


template<typename T>
class MyVector {
public:
    MyVector();
    MyVector(size_t n);
    MyVector(size_t n, const T &val);
    MyVector(const MyVector<T> &nv);
    ~MyVector();

    size_t size() const;
    T &get(size_t ind);
    const T &get(size_t ind) const;
    bool empty() const;

    T &operator[](size_t ind);
    const T &operator[](size_t ind) const;
    MyVector<T> &operator=(MyVector<T> nv);

    void push_back(const T &val);
    bool pop_back();
    void insert(const T &val, size_t ind);
    bool remove(size_t ind);
    void resize(size_t n);
    void resize(size_t n, const T &val);
    void ensure_cap(size_t n);

    void print() const;
private:
    using Alloc = std::allocator<T>;
    using AT = std::allocator_traits<Alloc>;

    T *v;
    size_t sz;
    size_t cap;
    Alloc al;
};


template<typename T>
MyVector<T>::MyVector() {
    sz = 0;
    cap = 1;
    v = AT::allocate(al, cap);
}

template<typename T>
MyVector<T>::MyVector(size_t n) : MyVector() {
    resize(n);
}

template<typename T>
MyVector<T>::MyVector(size_t n, const T &val) : MyVector() {
    resize(n, val);
}

template<typename T>
MyVector<T>::MyVector(const MyVector<T> &nv) : MyVector(){
    ensure_cap(nv.sz);
    sz = nv.sz;
    for (size_t i = 0; i < sz; ++i) {
        AT::construct(al, v + i, nv.v[i]);
    }
}

template<typename T>
MyVector<T>::~MyVector(){
    for (size_t i = 0; i < sz; ++i) {
        AT::destroy(al, v + i);
    }
    if (v) AT::deallocate(al, v, cap);
}

template<typename T>
size_t MyVector<T>::size() const {
    return sz;
}

template<typename T>
T &MyVector<T>::get(size_t ind) {
    return v[ind];
}

template<typename T>
const T &MyVector<T>::get(size_t ind) const {
    return v[ind];
}

template<typename T>
bool MyVector<T>::empty() const {
    return sz == 0;
}

template<typename T>
T &MyVector<T>::operator[](size_t ind) {
    return v[ind];
}

template<typename T>
const T &MyVector<T>::operator[](size_t ind) const {
    return v[ind];
}

template<typename T>
MyVector<T> &MyVector<T>::operator=(MyVector<T> nv) {
    std::swap(v, nv.v);
    std::swap(sz, nv.sz);
    std::swap(cap, nv.cap);
    return *this;
}

template<typename T>
void MyVector<T>::ensure_cap(size_t n) {
    if (n <= cap) return;
    size_t ncap = cap;
    while (ncap < n) ncap <<= 1;
    T *nv = AT::allocate(al, ncap);
    for (size_t i = 0; i < sz; ++i) {
        AT::construct(al, nv + i, std::move(v[i]));
        AT::destroy(al, v + i);
    }
    if (v) AT::deallocate(al, v, cap);

    v = nv;
    cap = ncap;
}

template<typename T>
void MyVector<T>::push_back(const T &val) {
    ensure_cap(sz + 1);
    AT::construct(al, v + sz, val);
    ++sz;
}

template<typename T>
bool MyVector<T>::pop_back() {
    if (sz == 0) return 0;
    AT::destroy(al, v + sz - 1);
    --sz;
    return 1;
}

template<typename T>
void MyVector<T>::insert(const T &val, size_t ind) {
    ensure_cap(sz + 1);
    if (ind >= sz) {
        AT::construct(al, v + sz, val);
        ++sz;
        return;
    }
    AT::construct(al, v + sz);
    ++sz;
    for (size_t i = sz - 1; i > ind; --i) {
        v[i] = std::move(v[i - 1]);
    }
    v[ind] = val;

}

template <typename T>
bool MyVector<T>::remove(size_t ind) {
    if (ind >= sz) return 0;

    for (size_t i = ind; i < sz - 1; ++i) {
        v[i] = std::move(v[i + 1]);
    }
    AT::destroy(al, v + sz - 1);
    --sz;
    return 1;
}

template <typename T>
void MyVector<T>::resize(size_t n) {
    if (n < sz) {
        for (size_t i = n; i < sz; ++i) {
            AT::destroy(al, v + i);
        }
        sz = n;
        return;
    }
    ensure_cap(n);
    for (size_t i = sz; i < n; ++i) {
        AT::construct(al, v + i);
    }
    sz = n;
}

template <typename T>
void MyVector<T>::resize(size_t n, const T &val) {
    if (n < sz) {
        for (size_t i = n; i < sz; ++i) {
            AT::destroy(al, v + i);
        }
        sz = n;
        return;
    }
    ensure_cap(n);
    for (size_t i = sz; i < n; ++i) {
        AT::construct(al, v + i, val);
    }
    sz = n;
}

template <typename T>
void MyVector<T>::print() const {
    std::cout << "Size: " << sz << "\n";
    std::cout << "Vector: ";
    for (size_t i = 0; i < sz; ++i) {
        std::cout << v[i] << " ";
    }
    std::cout << "\n";
}



int main() {
    int n;
    std::cin >> n;

    MyVector<int> v(n);
    for (int i = 0; i < v.size(); ++i) {
        std::cin >> v[i];
    }

    v.print();
    v.resize(5, 2);
    v.print();
    v.pop_back();
    v.push_back(3);
    v.print();

    MyVector<int> b;
    b = v;
    b.print();

}
