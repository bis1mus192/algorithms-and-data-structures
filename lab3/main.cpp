#ifdef NDEBUG
#undef NDEBUG
#endif
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

// Учебная реализация: резервные ячейки также содержат объекты T.
// T должен поддерживать конструктор по умолчанию и копирование.
template<class T> class Vector {
    std::unique_ptr<T[]> data_;
    int size_ = 0, capacity_ = 0;
    static int checked(int n) {
        if (n < 0) throw std::invalid_argument("Negative size");
        return n;
    }
public:
    Vector() = default;
    explicit Vector(int n) : data_(new T[checked(n)]{}), size_(n), capacity_(n) {}
    Vector(int n, const T& value) : Vector(n) {
        for (int i=0; i<n; ++i) data_[i]=value;
    }
    Vector(const Vector& other) : Vector(other.size_) {
        for (int i=0; i<size_; ++i) data_[i]=other.data_[i];
    }
    Vector(Vector&& other) noexcept { swap(other); }
    ~Vector() = default; // unique_ptr вызывает delete[].
    Vector& operator=(const Vector& other) {
        if (this != &other) { Vector copy(other); swap(copy); }
        return *this;
    }
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) { Vector moved(std::move(other)); swap(moved); }
        return *this;
    }
    void swap(Vector& other) noexcept {
        data_.swap(other.data_);
        std::swap(size_,other.size_); std::swap(capacity_,other.capacity_);
    }
    int size() const noexcept { return size_; }
    int capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
    T& operator[](int i) {
        if (i<0 || i>=size_) throw std::out_of_range("Index out of range");
        return data_[i];
    }
    const T& operator[](int i) const {
        if (i<0 || i>=size_) throw std::out_of_range("Index out of range");
        return data_[i];
    }
    void reserve(int n) {
        checked(n);
        if (n<=capacity_) return;
        std::unique_ptr<T[]> fresh(new T[n]{});
        for (int i=0; i<size_; ++i) fresh[i]=data_[i];
        data_.swap(fresh); capacity_=n;
    }
    void push_back(const T& value) {
        // Сохраняем значение до перераспределения: допустим v.push_back(v[0]).
        T saved(value);
        if (size_==capacity_) {
            if (capacity_>std::numeric_limits<int>::max()/2)
                throw std::length_error("Capacity overflow");
            reserve(capacity_ ? capacity_*2 : 1);
        }
        data_[size_]=saved; ++size_;
    }
    void pop_back() {
        if (empty()) throw std::underflow_error("Empty vector");
        --size_;
    }
    void clear() noexcept { size_=0; }
    void resize(int n, const T& value=T()) {
        checked(n);
        if (n<=size_) { size_=n; return; }
        T saved(value); reserve(n);
        for (int i=size_; i<n; ++i) data_[i]=saved;
        size_=n;
    }
    // concat возвращает новый вектор, исходные контейнеры не меняются.
    Vector concat(const Vector& other) const {
        if (other.size_>std::numeric_limits<int>::max()-size_)
            throw std::length_error("Size overflow");
        Vector result; result.reserve(size_+other.size_);
        for (const auto& x:*this) result.push_back(x);
        for (const auto& x:other) result.push_back(x);
        return result;
    }
    T* begin() noexcept { return data_.get(); }
    T* end() noexcept { return size_ ? data_.get()+size_ : data_.get(); }
    const T* begin() const noexcept { return data_.get(); }
    const T* end() const noexcept { return size_ ? data_.get()+size_ : data_.get(); }
};

template<class T> void print(const char* title,const Vector<T>& v) {
    std::cout<<title<<": [ "; for(const auto& x:v) std::cout<<x<<' ';
    std::cout<<"] size="<<v.size()<<" capacity="<<v.capacity()<<'\n';
}
template<class E,class F> void throws(F f) {
    bool caught=false; try { f(); } catch(const E&) { caught=true; }
    assert(caught);
}
int main() {
    Vector<int> a; assert(a.empty() && a.begin()==a.end());
    for(int x:{3,1,2}) a.push_back(x);
    print("a",a);
    Vector<int> b(a); b[0]=9; assert(a[0]==3);
    print("deep copy b",b);
    auto joined=a.concat(b); print("concat(a,b)",joined);
    assert(joined.size()==6 && joined[3]==9);
    auto self=a.concat(a); assert(self.size()==6 && a.size()==3);
    Vector<int> empty; assert(a.concat(empty).size()==3);
    assert(empty.concat(a).size()==3 && empty.concat(empty).empty());
    Vector<int> assigned; assigned=a; auto* same=&assigned; assigned=*same;
    assert(assigned[0]==3);
    Vector<int> moved(std::move(assigned)); assert(assigned.empty());
    assigned.push_back(42); assert(assigned[0]==42);
    Vector<int> target; target=std::move(moved); assert(moved.empty());
    auto* sameTarget=&target; target=std::move(*sameTarget); assert(target.size()==3);
    Vector<int> alias; alias.push_back(7); alias.push_back(alias[0]);
    assert(alias[1]==7);
    a.reserve(20); a.resize(5,8); a.pop_back(); print("resize/pop",a);
    const Vector<int>& ca=a; assert(ca[0]==3);
    std::sort(a.begin(),a.end()); print("sorted",a);
    const int cap=a.capacity(); a.clear(); assert(a.empty() && a.capacity()==cap);
    Vector<std::string> words(2,"hello");
    print("strings concat",words.concat(words));
    throws<std::out_of_range>([&]{ (void)a[0]; });
    throws<std::out_of_range>([&]{ (void)ca[-1]; });
    throws<std::underflow_error>([&]{ a.pop_back(); });
    throws<std::invalid_argument>([]{ Vector<int> bad(-1); });
    throws<std::invalid_argument>([&]{ a.resize(-1); });
    throws<std::invalid_argument>([&]{ a.reserve(-1); });
    Vector<int> zero(3); assert(zero[2]==0);
    std::cout<<"Tests: PASS\n";
    std::cout<<"Growth: "; Vector<int> growth;
    for(int i=0;i<10;++i) { growth.push_back(i); std::cout<<growth.capacity()<<' '; }
    std::cout<<'\n';
}
