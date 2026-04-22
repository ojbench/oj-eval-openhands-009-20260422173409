#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"


namespace sjtu
{
/**
 * a data container like std::vector
 * store data in a successive memory and support random access.
 */
template<typename T>
class vector
{
private:
        T *data_ = nullptr;
        size_t sz_ = 0;
        size_t cap_ = 0;

        void destroy_range(size_t l, size_t r) {
                for (size_t i = l; i < r; ++i) data_[i].~T();
        }
        void ensure_capacity(size_t new_cap) {
                if (new_cap <= cap_) return;
                size_t target = cap_ ? cap_ : 1;
                while (target < new_cap) target <<= 1;
                T *new_data = static_cast<T*>(::operator new(sizeof(T) * target));
                for (size_t i = 0; i < sz_; ++i) new (new_data + i) T(data_[i]);
                for (size_t i = 0; i < sz_; ++i) data_[i].~T();
                ::operator delete(static_cast<void*>(data_));
                data_ = new_data;
                cap_ = target;
        }
public:
        /**
         * TODO
         * a type for actions of the elements of a vector, and you should write
         *   a class named const_iterator with same interfaces.
         */
        /**
         * you can see RandomAccessIterator at CppReference for help.
         */
        class const_iterator;
        class iterator
        {
        // The following code is written for the C++ type_traits library.
        // Type traits is a C++ feature for describing certain properties of a type.
        // For instance, for an iterator, iterator::value_type is the type that the
        // iterator points to.
        // STL algorithms and containers may use these type_traits (e.g. the following
        // typedef) to work properly. In particular, without the following code,
        // @code{std::sort(iter, iter1);} would not compile.
        // See these websites for more information:
        // https://en.cppreference.com/w/cpp/header/type_traits
        // About value_type: https://blog.csdn.net/u014299153/article/details/72419713
        // About iterator_category: https://en.cppreference.com/w/cpp/iterator
        public:
                using difference_type = std::ptrdiff_t;
                using value_type = T;
                using pointer = T*;
                using reference = T&;
                using iterator_category = std::output_iterator_tag;

        private:
                const vector<T>* owner = nullptr;
                size_t idx = 0;
                friend class vector<T>;
        public:
                iterator() = default;
                iterator(const vector<T>* o, size_t i) : owner(o), idx(i) {}
                /**
                 * return a new iterator which pointer n-next elements
                 * as well as operator-
                 */
                iterator operator+(const int &n) const
                {
                        iterator it = *this;
                        if (n >= 0) it.idx += static_cast<size_t>(n);
                        else it.idx -= static_cast<size_t>(-n);
                        return it;
                }
                iterator operator-(const int &n) const
                {
                        iterator it = *this;
                        if (n >= 0) it.idx -= static_cast<size_t>(n);
                        else it.idx += static_cast<size_t>(-n);
                        return it;
                }
                // return the distance between two iterators,
                // if these two iterators point to different vectors, throw invaild_iterator.
                int operator-(const iterator &rhs) const
                {
                        if (owner != rhs.owner) throw invalid_iterator();
                        return static_cast<int>(idx) - static_cast<int>(rhs.idx);
                }
                iterator& operator+=(const int &n)
                {
                        if (n >= 0) idx += static_cast<size_t>(n);
                        else idx -= static_cast<size_t>(-n);
                        return *this;
                }
                iterator& operator-=(const int &n)
                {
                        if (n >= 0) idx -= static_cast<size_t>(n);
                        else idx += static_cast<size_t>(-n);
                        return *this;
                }
                /**
                 * TODO iter++
                 */
                iterator operator++(int) { iterator tmp = *this; ++(*this); return tmp; }
                /**
                 * TODO ++iter
                 */
                iterator& operator++() { ++idx; return *this; }
                /**
                 * TODO iter--
                 */
                iterator operator--(int) { iterator tmp = *this; --(*this); return tmp; }
                /**
                 * TODO --iter
                 */
                iterator& operator--() { --idx; return *this; }
                /**
                 * TODO *it
                 */
                T& operator*() const{ return const_cast<T&>(owner->at(idx)); }
                /**
                 * a operator to check whether two iterators are same (pointing to the same memory address).
                 */
                bool operator==(const iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
                bool operator==(const const_iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
                /**
                 * some other operator for iterator.
                 */
                bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
                bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
        };
        /**
         * TODO
         * has same function as iterator, just for a const object.
         */
        class const_iterator
        {
        public:
                using difference_type = std::ptrdiff_t;
                using value_type = T;
                using pointer = T*;
                using reference = T&;
                using iterator_category = std::output_iterator_tag;

        private:
                const vector<T>* owner = nullptr;
                size_t idx = 0;
        public:
                const_iterator() = default;
                const_iterator(const vector<T>* o, size_t i) : owner(o), idx(i) {}
                const T& operator*() const { return owner->at(idx); }
                const_iterator operator+(const int &n) const {
                        const_iterator it = *this;
                        if (n >= 0) it.idx += static_cast<size_t>(n);
                        else it.idx -= static_cast<size_t>(-n);
                        return it;
                }
                const_iterator operator-(const int &n) const {
                        const_iterator it = *this;
                        if (n >= 0) it.idx -= static_cast<size_t>(n);
                        else it.idx += static_cast<size_t>(-n);
                        return it;
                }
                int operator-(const const_iterator &rhs) const {
                        if (owner != rhs.owner) throw invalid_iterator();
                        return static_cast<int>(idx) - static_cast<int>(rhs.idx);
                }
                const_iterator& operator+=(const int &n) {
                        if (n >= 0) idx += static_cast<size_t>(n);
                        else idx -= static_cast<size_t>(-n);
                        return *this;
                }
                const_iterator& operator-=(const int &n) {
                        if (n >= 0) idx -= static_cast<size_t>(n);
                        else idx += static_cast<size_t>(-n);
                        return *this;
                }
                const_iterator operator++(int) { const_iterator tmp = *this; ++(*this); return tmp; }
                const_iterator& operator++() { ++idx; return *this; }
                const_iterator operator--(int) { const_iterator tmp = *this; --(*this); return tmp; }
                const_iterator& operator--() { --idx; return *this; }
                bool operator==(const const_iterator &rhs) const { return owner == rhs.owner && idx == rhs.idx; }
                bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
                friend class iterator;
        };


        /**
         * TODO Constructs
         * At least two: default constructor, copy constructor
         */
        vector() {}
        vector(const vector &other) {
                sz_ = other.sz_;
                cap_ = other.sz_;
                data_ = cap_ ? static_cast<T*>(::operator new(sizeof(T) * cap_)) : nullptr;
                for (size_t i = 0; i < sz_; ++i) new (data_ + i) T(other.data_[i]);
        }
        /**
         * TODO Destructor
         */
        ~vector() {
                clear();
                ::operator delete(static_cast<void*>(data_));
                data_ = nullptr; cap_ = 0;
        }
        /**
         * TODO Assignment operator
         */
        vector &operator=(const vector &other) {
                if (this == &other) return *this;
                // destroy current
                clear();
                ::operator delete(static_cast<void*>(data_));
                data_ = nullptr; cap_ = 0;
                sz_ = other.sz_;
                cap_ = other.sz_;
                data_ = cap_ ? static_cast<T*>(::operator new(sizeof(T) * cap_)) : nullptr;
                for (size_t i = 0; i < sz_; ++i) new (data_ + i) T(other.data_[i]);
                return *this;
        }
        /**
         * assigns specified element with bounds checking
         * throw index_out_of_bound if pos is not in [0, size)
         */
        T & at(const size_t &pos) {
                if (pos >= sz_) throw index_out_of_bound();
                return data_[pos];
        }
        const T & at(const size_t &pos) const {
                if (pos >= sz_) throw index_out_of_bound();
                return data_[pos];
        }
        /**
         * assigns specified element with bounds checking
         * throw index_out_of_bound if pos is not in [0, size)
         * !!! Pay attentions
         *   In STL this operator does not check the boundary but I want you to do.
         */
        T & operator[](const size_t &pos) { return at(pos); }
        const T & operator[](const size_t &pos) const { return at(pos); }
        /**
         * access the first element.
         * throw container_is_empty if size == 0
         */
        const T & front() const { if (sz_ == 0) throw container_is_empty(); return data_[0]; }
        /**
         * access the last element.
         * throw container_is_empty if size == 0
         */
        const T & back() const { if (sz_ == 0) throw container_is_empty(); return data_[sz_ - 1]; }
        /**
         * returns an iterator to the beginning.
         */
        iterator begin() { return iterator(this, 0); }
        const_iterator begin() const { return const_iterator(this, 0); }
        const_iterator cbegin() const { return const_iterator(this, 0); }
        /**
         * returns an iterator to the end.
         */
        iterator end() { return iterator(this, sz_); }
        const_iterator end() const { return const_iterator(this, sz_); }
        const_iterator cend() const { return const_iterator(this, sz_); }
        /**
         * checks whether the container is empty
         */
        bool empty() const { return sz_ == 0; }
        /**
         * returns the number of elements
         */
        size_t size() const { return sz_; }
        /**
         * clears the contents
         */
        void clear() { destroy_range(0, sz_); sz_ = 0; }
        /**
         * inserts value before pos
         * returns an iterator pointing to the inserted value.
         */
        iterator insert(iterator pos, const T &value) {
                if (pos.owner != this) throw invalid_iterator();
                size_t ind = pos.idx;
                if (ind > sz_) throw index_out_of_bound();
                ensure_capacity(sz_ + 1);
                // shift elements to the right
                for (size_t i = sz_; i > ind; --i) {
                        new (data_ + i) T(data_[i - 1]);
                        data_[i - 1].~T();
                }
                new (data_ + ind) T(value);
                ++sz_;
                return iterator(this, ind);
        }
        /**
         * inserts value at index ind.
         * after inserting, this->at(ind) == value
         * returns an iterator pointing to the inserted value.
         * throw index_out_of_bound if ind > size (in this situation ind can be size because after inserting the size will increase 1.)
         */
        iterator insert(const size_t &ind, const T &value) {
                if (ind > sz_) throw index_out_of_bound();
                ensure_capacity(sz_ + 1);
                for (size_t i = sz_; i > ind; --i) {
                        new (data_ + i) T(data_[i - 1]);
                        data_[i - 1].~T();
                }
                new (data_ + ind) T(value);
                ++sz_;
                return iterator(this, ind);
        }
        /**
         * removes the element at pos.
         * return an iterator pointing to the following element.
         * If the iterator pos refers the last element, the end() iterator is returned.
         */
        iterator erase(iterator pos) {
                if (pos.owner != this) throw invalid_iterator();
                size_t ind = pos.idx;
                if (ind >= sz_) throw index_out_of_bound();
                for (size_t i = ind; i + 1 < sz_; ++i) data_[i] = data_[i + 1];
                data_[sz_ - 1].~T();
                --sz_;
                return iterator(this, ind);
        }
        /**
         * removes the element with index ind.
         * return an iterator pointing to the following element.
         * throw index_out_of_bound if ind >= size
         */
        iterator erase(const size_t &ind) {
                if (ind >= sz_) throw index_out_of_bound();
                for (size_t i = ind; i + 1 < sz_; ++i) data_[i] = data_[i + 1];
                data_[sz_ - 1].~T();
                --sz_;
                return iterator(this, ind);
        }
        /**
         * adds an element to the end.
         */
        void push_back(const T &value) {
                ensure_capacity(sz_ + 1);
                new (data_ + sz_) T(value);
                ++sz_;
        }
        /**
         * remove the last element from the end.
         * throw container_is_empty if size() == 0
         */
        void pop_back() {
                if (sz_ == 0) throw container_is_empty();
                data_[sz_ - 1].~T();
                --sz_;
        }
};


}

#endif
