// doubly_linked_list.hpp

#include <cstddef>
#include <iostream>

/**
 * @brief Stores entries of type T on the heap
 */
template<typename T>
class DoublyLinkedList
{
    struct Node
    {
        Node();
        Node(T const& v, Node *p = nullptr, Node *n = nullptr);
        Node(T&& v, Node *p = nullptr, Node *n = nullptr);

        T value;
        Node *prev;
        Node *next;
    };

    Node *head_;
    Node *tail_;
    std::size_t size_;

public:

    /// @brief Iterator used to iterate over @c DoublyLinkedList
    class Iterator
    {
        DoublyLinkedList<T> *list_ptr_;
        Node *node_;

        // Private constructor
        Iterator(Node *node, DoublyLinkedList<T> *list_ptr);

        // Deleted default constructor
        Iterator() = delete;

    public:

        /// @brief Dereference operator
        T& operator *();

        /// @brief Equality operator
        bool operator ==(Iterator const& other);

        /// @brief Inequality operator
        bool operator !=(Iterator const& other);

        /// @brief Pre-increment operator
        Iterator& operator ++();

        /// @brief Post-increment operator
        Iterator& operator ++(int);

        friend class DoublyLinkedList<T>;
    };

    /// @brief Default constructor
    DoublyLinkedList();

    /// @brief Destructor
    ~DoublyLinkedList();

    /// @brief Push @p value to the back of the list by copying
    void push_back(T const& value);

    /// @brief Push @p value to the back of the list by moving
    void push_back(T&& value);

    /// @brief Push @p value to the front of the list by copying
    void push_front(T const& value);

    /// @brief Push @p value to the front of the list by moving
    void push_front(T&& value);

    /// @brief Insert a copy of @p value before @p pos
    Iterator insert(Iterator const& pos, T const& value);

    /// @brief Insert @p value by moving before @p pos
    Iterator insert(Iterator const& pos, T&& value);

    /// @brief Erase the entry stored at @p pos
    Iterator erase(Iterator const& pos);

    /// @brief Remove all entries
    void clear() noexcept;

    /// @brief Return the size of the list i.e., the number of values stored
    std::size_t size() const noexcept;

    /// @brief Return true if the list is empty, otherwise false
    bool empty() const noexcept;

    /// @brief Return an iterator pointing to the first entry
    Iterator begin() noexcept;

    /// @brief Return an iterator pointing to one past the last entry
    Iterator end() noexcept;

    /// @brief Return a non-const reference to the first entry
    T& front();

    /// @brief Return a const reference to the first entry
    const T& front() const;

    /// @brief Return a non-const reference to the last entry
    T& back();

    /// @brief Return a const reference to the last entry
    const T& back() const;

    /// @brief Removes the first entry
    void pop_front();

    /// @brief Removes the last entry
    void pop_back();
};

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Node::Node()
    : prev{nullptr}
    , next{nullptr}
{
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Node::Node(T const& v, Node *p, Node *n)
    : value{v}
    , prev{p}
    , next{n}
{
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Node::Node(T&& v, Node *p, Node *n)
    : value{std::move(v)}
    , prev{p}
    , next{n}
{
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Iterator::Iterator(Node *node, DoublyLinkedList<T> *list_ptr)
    : node_{node}
    , list_ptr_{list_ptr}
{
}

// ======================================================================================================================
template<typename T>
bool DoublyLinkedList<T>::Iterator::operator ==(Iterator const& other)
{
    return node_ == other.node_;
}

// ======================================================================================================================
template<typename T>
bool DoublyLinkedList<T>::Iterator::operator !=(Iterator const& other)
{
    return !(*this == other);
}

// ======================================================================================================================
template<typename T>
T& DoublyLinkedList<T>::Iterator::operator *()
{
    return node_->value;
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Iterator& DoublyLinkedList<T>::Iterator::operator ++()
{
    node_ = node_->next;
    return *this;
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Iterator& DoublyLinkedList<T>::Iterator::operator ++(int)
{
    Iterator* ret = this;
    node_ = node_->next;
    return *ret;
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::DoublyLinkedList()
{
    head_ = new Node();
    tail_ = new Node();
    head_->next = tail_;
    tail_->prev = head_;
    size_ = 0;
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::~DoublyLinkedList()
{
    for (Iterator it = begin(); it != end(); ++it) delete it.node_->prev;
    delete tail_;
}

// ======================================================================================================================
template<typename T>
void DoublyLinkedList<T>::push_back(T const& value)
{
    Node *node = new Node(value, tail_->prev, tail_);
    tail_->prev->next = node;
    tail_->prev = node;
    size_++;
}

// ======================================================================================================================
template<typename T>
void DoublyLinkedList<T>::push_back(T&& value)
{
    Node *node = new Node(std::move(value), tail_->prev, tail_);
    tail_->prev->next = node;
    tail_->prev = node;
    size_++;
}

// ======================================================================================================================
template<typename T>
void DoublyLinkedList<T>::push_front(T const& value)
{
    Node *node = new Node(value, head_, head_->next);
    head_->next->prev = node;
    head_->next = node;
    size_++;
}

// ======================================================================================================================
template<typename T>
void DoublyLinkedList<T>::push_front(T&& value)
{
    Node *node = new Node(std::move(value), head_, head_->next);
    head_->next->prev = node;
    head_->next = node;
    size_++;
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::insert(Iterator const& pos, T const& value)
{
    if (pos.list_ptr_ != this)
        throw std::exception("Iterator pos provided as argument is invalid");

    Node *node = new Node(value, pos.node_->prev, pos.node_);
    pos.node_->prev->next = node;
    pos.node_->prev = node;
    size_++;

    return Iterator(node, this);
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::insert(DoublyLinkedList<T>::Iterator const& pos, T&& value)
{
    if (pos.list_ptr_ != this)
        throw std::exception("Iterator pos provided as argument is invalid");

    Node *node = new Node(std::move(value), pos.node_->prev, pos.node_);
    pos.node_->prev->next = node;
    pos.node_->prev = node;
    size_++;

    return Iterator(node, this);
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::erase(DoublyLinkedList<T>::Iterator const& pos)
{
    if (pos.list_ptr_ != this)
        throw std::exception("Iterator pos provided as argument is invalid");

    Node *ret = pos.node_->prev;
    pos.node_->next->prev = pos.node_->prev;
    pos.node_->prev->next = pos.node_->next;
    delete pos.node_;
    return Iterator(ret, this);
}

// ======================================================================================================================
template<typename T>
void DoublyLinkedList<T>::clear() noexcept
{
    for (Iterator it = ++(begin()); it != end(); ++it) delete it.node_->prev;
    head_->next = tail_;
    tail_->prev = head_;
    size_ = 0;
}

// ======================================================================================================================
template<typename T>
std::size_t DoublyLinkedList<T>::size() const noexcept
{
    return size_;
}

// ======================================================================================================================
template<typename T>
bool DoublyLinkedList<T>::empty() const noexcept
{
    return size_ == 0;
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::begin() noexcept
{
    return Iterator(head_->next, this);
}

// ======================================================================================================================
template<typename T>
DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::end() noexcept
{
    return Iterator(tail_, this);
}

// ======================================================================================================================
template<typename T>
T& DoublyLinkedList<T>::front()
{
    if (size_ == 0)
        throw std::out_of_range{};

    return head_->value;
}

// ======================================================================================================================
template<typename T>
const T& DoublyLinkedList<T>::front() const
{
    if (size_ == 0)
        throw std::out_of_range{};

    return head_->value;
}

// ======================================================================================================================
template<typename T>
void DoublyLinkedList<T>::pop_front()
{
    head_->next->next->prev = head_;
    head_->next = head_->next->next;
    Node *to_delete = head_->next;
    delete to_delete;
}

// ======================================================================================================================
template<typename T>
void DoublyLinkedList<T>::pop_back()
{
    tail_->prev->prev->next = tail_;
    tail_->prev = tail_->prev->prev;
    Node *to_delete = tail_->prev;
    delete to_delete;
}
