#ifndef DEQUE_H
#define DEQUE_H

#include <memory>
#include <algorithm>
#include <iterator>
#include <stdexcept>

template <typename T, typename Alloc = std::allocator<T>>
class deque {
public:
    using value_type = T;
    using allocator_type = Alloc;
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;

    static const size_type MAP_SIZE = 8;
    static const size_type BLOCK_SIZE = 512;

private:
    using map_allocator = typename Alloc::template rebind<pointer>::other;
    using block_allocator = Alloc;

public:
    class iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = ptrdiff_t;
        using pointer = T*;
        using reference = T&;

    private:
        pointer* cur_node;
        pointer first;
        pointer last;
        pointer cur;

        void set_node(pointer* new_node) {
            cur_node = new_node;
            first = *new_node;
            last = first + deque::BLOCK_SIZE;
        }

    public:
        iterator() : cur_node(nullptr), first(nullptr), last(nullptr), cur(nullptr) {}

        iterator(pointer* node, pointer pos) {
            set_node(node);
            cur = pos;
        }

        reference operator*() const { return *cur; }
        pointer operator->() const { return cur; }

        iterator& operator++() {
            ++cur;
            if (cur == last) {
                set_node(cur_node + 1);
                cur = first;
            }
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            ++*this;
            return tmp;
        }

        iterator& operator--() {
            if (cur == first) {
                set_node(cur_node - 1);
                cur = last;
            }
            --cur;
            return *this;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            --*this;
            return tmp;
        }

        iterator& operator+=(difference_type n) {
            difference_type offset = n + (cur - first);
            if (offset >= 0 && offset < static_cast<difference_type>(deque::BLOCK_SIZE)) {
                cur += n;
            } else {
                difference_type node_offset = offset > 0 ?
                    offset / deque::BLOCK_SIZE : -((-offset - 1) / deque::BLOCK_SIZE) - 1;
                set_node(cur_node + node_offset);
                cur = first + (offset - node_offset * deque::BLOCK_SIZE);
            }
            return *this;
        }

        iterator operator+(difference_type n) const {
            iterator tmp = *this;
            return tmp += n;
        }

        iterator& operator-=(difference_type n) {
            return *this += -n;
        }

        iterator operator-(difference_type n) const {
            iterator tmp = *this;
            return tmp -= n;
        }

        difference_type operator-(const iterator& other) const {
            return (cur_node - other.cur_node) * deque::BLOCK_SIZE + (cur - first) - (other.cur - other.first);
        }

        reference operator[](difference_type n) const { return *(*this + n); }

        bool operator==(const iterator& other) const { return cur == other.cur; }
        bool operator!=(const iterator& other) const { return cur != other.cur; }
        bool operator<(const iterator& other) const {
            return (cur_node == other.cur_node) ? (cur < other.cur) : (cur_node < other.cur_node);
        }
        bool operator<=(const iterator& other) const {
            return !(other < *this);
        }
        bool operator>(const iterator& other) const {
            return other < *this;
        }
        bool operator>=(const iterator& other) const {
            return !(*this < other);
        }

        friend class deque;
    };

    class const_iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

    private:
        pointer* cur_node;
        pointer first;
        pointer last;
        pointer cur;

        void set_node(pointer* new_node) {
            cur_node = new_node;
            first = *new_node;
            last = first + deque::BLOCK_SIZE;
        }

    public:
        const_iterator() : cur_node(nullptr), first(nullptr), last(nullptr), cur(nullptr) {}

        const_iterator(pointer* node, pointer pos) {
            set_node(node);
            cur = pos;
        }

        const_iterator(const iterator& it)
            : cur_node(it.cur_node), first(it.first), last(it.last), cur(it.cur) {}

        reference operator*() const { return *cur; }
        pointer operator->() const { return cur; }

        const_iterator& operator++() {
            ++cur;
            if (cur == last) {
                set_node(cur_node + 1);
                cur = first;
            }
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++*this;
            return tmp;
        }

        const_iterator& operator--() {
            if (cur == first) {
                set_node(cur_node - 1);
                cur = last;
            }
            --cur;
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator tmp = *this;
            --*this;
            return tmp;
        }

        const_iterator& operator+=(difference_type n) {
            difference_type offset = n + (cur - first);
            if (offset >= 0 && offset < static_cast<difference_type>(deque::BLOCK_SIZE)) {
                cur += n;
            } else {
                difference_type node_offset = offset > 0 ?
                    offset / deque::BLOCK_SIZE : -((-offset - 1) / deque::BLOCK_SIZE) - 1;
                set_node(cur_node + node_offset);
                cur = first + (offset - node_offset * deque::BLOCK_SIZE);
            }
            return *this;
        }

        const_iterator operator+(difference_type n) const {
            const_iterator tmp = *this;
            return tmp += n;
        }

        const_iterator& operator-=(difference_type n) {
            return *this += -n;
        }

        const_iterator operator-(difference_type n) const {
            const_iterator tmp = *this;
            return tmp -= n;
        }

        difference_type operator-(const const_iterator& other) const {
            return (cur_node - other.cur_node) * deque::BLOCK_SIZE + (cur - first) - (other.cur - other.first);
        }

        reference operator[](difference_type n) const { return *(*this + n); }

        bool operator==(const const_iterator& other) const { return cur == other.cur; }
        bool operator!=(const const_iterator& other) const { return cur != other.cur; }
        bool operator<(const const_iterator& other) const {
            return (cur_node == other.cur_node) ? (cur < other.cur) : (cur_node < other.cur_node);
        }
        bool operator<=(const const_iterator& other) const {
            return !(other < *this);
        }
        bool operator>(const const_iterator& other) const {
            return other < *this;
        }
        bool operator>=(const const_iterator& other) const {
            return !(*this < other);
        }

        friend class deque;
    };

    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

private:
    pointer* map;
    size_type map_size;
    iterator start;
    iterator finish;
    allocator_type alloc;
    map_allocator map_alloc;

    void initialize_map(size_type num_elements) {
        // Always allocate at least MAP_SIZE blocks
        size_type nodes_needed = MAP_SIZE;
        if (num_elements > 0) {
            size_type min_nodes = num_elements / BLOCK_SIZE + 1;
            if (min_nodes > nodes_needed) {
                nodes_needed = min_nodes;
            }
        }

        map_size = nodes_needed;
        map = map_alloc.allocate(map_size);

        pointer* nstart = map + (map_size - nodes_needed) / 2;
        for (pointer* cur = nstart; cur < nstart + nodes_needed; ++cur) {
            *cur = alloc.allocate(BLOCK_SIZE);
        }

        // Set up iterators pointing to start of deque
        start.set_node(nstart);
        start.cur = start.first;
        finish = start;
    }

    void destroy_map_and_nodes() {
        for (pointer* node = start.cur_node; node <= finish.cur_node; ++node) {
            for (pointer p = *node; p < *node + BLOCK_SIZE; ++p) {
                alloc.destroy(p);
            }
            alloc.deallocate(*node, BLOCK_SIZE);
        }
        map_alloc.deallocate(map, map_size);
    }

    void reallocate_map(size_type nodes_to_add, bool add_at_front) {
        size_type old_num_nodes = finish.cur_node - start.cur_node + 1;
        size_type new_num_nodes = old_num_nodes + nodes_to_add;

        pointer* new_map = map_alloc.allocate(new_num_nodes);
        pointer* new_nstart = new_map + (new_num_nodes - old_num_nodes) / 2;

        if (add_at_front) {
            new_nstart += nodes_to_add;
        }

        std::copy(start.cur_node, finish.cur_node + 1, new_nstart);

        for (pointer* node = map; node < map + map_size; ++node) {
            if (node < start.cur_node || node > finish.cur_node) {
                alloc.deallocate(*node, BLOCK_SIZE);
            }
        }
        map_alloc.deallocate(map, map_size);

        map = new_map;
        map_size = new_num_nodes;
        start.set_node(new_nstart);
        finish.set_node(new_nstart + old_num_nodes - 1);
    }

    void push_back_aux(const value_type& value) {
        value_type value_copy = value;
        if (finish.cur_node == map + map_size - 1) {
            reallocate_map(1, false);
        }

        *(finish.cur_node + 1) = alloc.allocate(BLOCK_SIZE);
        try {
            alloc.construct(finish.cur, value_copy);
            finish.set_node(finish.cur_node + 1);
            finish.cur = finish.first;
        } catch (...) {
            alloc.deallocate(*(finish.cur_node + 1), BLOCK_SIZE);
            throw;
        }
    }

    void push_front_aux(const value_type& value) {
        value_type value_copy = value;
        if (start.cur_node == map) {
            reallocate_map(1, true);
        }

        *(start.cur_node - 1) = alloc.allocate(BLOCK_SIZE);
        try {
            start.set_node(start.cur_node - 1);
            start.cur = start.last - 1;
            alloc.construct(start.cur, value_copy);
        } catch (...) {
            start.set_node(start.cur_node + 1);
            start.cur = start.first;
            alloc.deallocate(*(start.cur_node - 1), BLOCK_SIZE);
            throw;
        }
    }

    void pop_back_aux() {
        alloc.deallocate(*finish.cur_node, BLOCK_SIZE);
        finish.set_node(finish.cur_node - 1);
        finish.cur = finish.last - 1;
        alloc.destroy(finish.cur);
    }

    void pop_front_aux() {
        alloc.deallocate(*start.cur_node, BLOCK_SIZE);
        start.set_node(start.cur_node + 1);
        start.cur = start.first;
    }

public:
    deque() : map(nullptr), map_size(0) {
        initialize_map(0);
    }

    explicit deque(const allocator_type& alloc)
        : map(nullptr), map_size(0), alloc(alloc) {
        initialize_map(0);
    }

    explicit deque(size_type n, const value_type& value = value_type(),
                   const allocator_type& alloc = allocator_type())
        : map(nullptr), map_size(0), alloc(alloc) {
        if (n == 0) {
            initialize_map(0);
        } else {
            initialize_map(0);
            for (size_type i = 0; i < n; ++i) {
                push_back(value);
            }
        }
    }

    template <typename InputIterator>
    deque(InputIterator first, InputIterator last,
          const allocator_type& alloc = allocator_type())
        : map(nullptr), map_size(0), alloc(alloc) {
        initialize_map(0);
        while (first != last) {
            push_back(*first++);
        }
    }

    deque(const deque& other)
        : map(nullptr), map_size(0), alloc(other.alloc) {
        initialize_map(other.size());
        for (const_iterator it = other.begin(); it != other.end(); ++it) {
            push_back(*it);
        }
    }

    ~deque() {
        if (map) {
            destroy_map_and_nodes();
        }
    }

    deque& operator=(const deque& other) {
        if (this != &other) {
            clear();
            for (const_iterator it = other.begin(); it != other.end(); ++it) {
                push_back(*it);
            }
        }
        return *this;
    }

    iterator begin() { return start; }
    iterator end() { return finish; }
    const_iterator begin() const { return start; }
    const_iterator end() const { return finish; }
    const_iterator cbegin() const { return start; }
    const_iterator cend() const { return finish; }

    reverse_iterator rbegin() { return reverse_iterator(finish); }
    reverse_iterator rend() { return reverse_iterator(start); }
    const_reverse_iterator rbegin() const {
        return const_reverse_iterator(finish);
    }
    const_reverse_iterator rend() const {
        return const_reverse_iterator(start);
    }
    const_reverse_iterator crbegin() const {
        return const_reverse_iterator(finish);
    }
    const_reverse_iterator crend() const {
        return const_reverse_iterator(start);
    }

    reference operator[](size_type n) { return start[n]; }
    const_reference operator[](size_type n) const { return start[n]; }

    reference at(size_type n) {
        if (n >= size()) {
            throw std::out_of_range("deque::at");
        }
        return (*this)[n];
    }

    const_reference at(size_type n) const {
        if (n >= size()) {
            throw std::out_of_range("deque::at");
        }
        return (*this)[n];
    }

    reference front() { return *start; }
    const_reference front() const { return *start; }
    reference back() {
        iterator tmp = finish;
        --tmp;
        return *tmp;
    }
    const_reference back() const {
        const_iterator tmp = finish;
        --tmp;
        return *tmp;
    }

    size_type size() const { return finish - start; }
    bool empty() const { return finish == start; }

    void push_back(const value_type& value) {
        if (finish.cur != finish.last - 1) {
            alloc.construct(finish.cur, value);
            ++finish.cur;
        } else {
            push_back_aux(value);
        }
    }

    void push_front(const value_type& value) {
        if (start.cur != start.first) {
            --start.cur;
            alloc.construct(start.cur, value);
        } else {
            push_front_aux(value);
        }
    }

    void pop_back() {
        if (finish.cur != finish.first) {
            --finish.cur;
            alloc.destroy(finish.cur);
        } else {
            pop_back_aux();
        }
    }

    void pop_front() {
        if (start.cur != start.last - 1) {
            alloc.destroy(start.cur);
            ++start.cur;
        } else {
            pop_front_aux();
        }
    }

    iterator insert(iterator position, const value_type& value) {
        difference_type index = position - start;
        if (index < size() / 2) {
            push_front(front());
            iterator pos1 = start + 1;
            iterator pos2 = pos1;
            while (pos1 != position) {
                *pos2++ = *pos1++;
            }
            *position = value;
        } else {
            push_back(back());
            iterator pos1 = finish - 1;
            iterator pos2 = pos1;
            while (pos2 != position) {
                *pos1-- = *pos2--;
            }
            *position = value;
        }
        return start + index;
    }

    iterator erase(iterator position) {
        difference_type index = position - start;
        iterator next = position + 1;
        if (index < size() / 2) {
            iterator prev = position - 1;
            while (position != start) {
                *position-- = *prev--;
            }
            pop_front();
        } else {
            while (next != finish) {
                *position++ = *next++;
            }
            pop_back();
        }
        return start + index;
    }

    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    void resize(size_type new_size, const value_type& value = value_type()) {
        size_type current_size = size();
        if (new_size < current_size) {
            for (size_type i = new_size; i < current_size; ++i) {
                pop_back();
            }
        } else if (new_size > current_size) {
            size_type to_add = new_size - current_size;
            while (to_add > 0) {
                push_back(value);
                --to_add;
            }
        }
    }

    void swap(deque& other) {
        std::swap(map, other.map);
        std::swap(map_size, other.map_size);
        std::swap(start, other.start);
        std::swap(finish, other.finish);
        std::swap(alloc, other.alloc);
        std::swap(map_alloc, other.map_alloc);
    }
};

template <typename T, typename Alloc>
const typename deque<T, Alloc>::size_type deque<T, Alloc>::MAP_SIZE;

template <typename T, typename Alloc>
const typename deque<T, Alloc>::size_type deque<T, Alloc>::BLOCK_SIZE;

template <typename T, typename Alloc>
bool operator==(const deque<T, Alloc>& lhs, const deque<T, Alloc>& rhs) {
    if (lhs.size() != rhs.size()) {
        return false;
    }
    auto it1 = lhs.begin();
    auto it2 = rhs.begin();
    while (it1 != lhs.end()) {
        if (*it1++ != *it2++) {
            return false;
        }
    }
    return true;
}

template <typename T, typename Alloc>
bool operator!=(const deque<T, Alloc>& lhs, const deque<T, Alloc>& rhs) {
    return !(lhs == rhs);
}

template <typename T, typename Alloc>
bool operator<(const deque<T, Alloc>& lhs, const deque<T, Alloc>& rhs) {
    return std::lexicographical_compare(lhs.begin(), lhs.end(),
                                       rhs.begin(), rhs.end());
}

template <typename T, typename Alloc>
bool operator<=(const deque<T, Alloc>& lhs, const deque<T, Alloc>& rhs) {
    return !(rhs < lhs);
}

template <typename T, typename Alloc>
bool operator>(const deque<T, Alloc>& lhs, const deque<T, Alloc>& rhs) {
    return rhs < lhs;
}

template <typename T, typename Alloc>
bool operator>=(const deque<T, Alloc>& lhs, const deque<T, Alloc>& rhs) {
    return !(lhs < rhs);
}

template <typename T, typename Alloc>
void swap(deque<T, Alloc>& lhs, deque<T, Alloc>& rhs) {
    lhs.swap(rhs);
}

#endif