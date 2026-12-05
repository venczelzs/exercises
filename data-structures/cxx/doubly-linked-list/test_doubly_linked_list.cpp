// test_doubly_linked_list.cpp

#include "doubly_linked_list.hpp"

#include <cassert>
#include <iostream>

class ResourceHandle
{
    int *resource_ptr_;

public:
    /// @brief Default constructor.
    ResourceHandle() : resource_ptr_{nullptr} {}

    ResourceHandle(int a)
    {
        resource_ptr_ = new int;
        *resource_ptr_ = a;
    }

    /// @brief Copy constructor.
    /// Creates a shallow copy i.e., a new resource handle that manages the same underlying resource as @p other.
    ResourceHandle(ResourceHandle const& other)
        : resource_ptr_{other.resource_ptr_}
    {}

    /// @brief Move constructor.
    /// Changes the owner of the resource to the newly created instance.
    ResourceHandle(ResourceHandle&& other)
        : resource_ptr_{other.resource_ptr_}
    { other.resource_ptr_ = nullptr; }

    /// @brief Destructor.
    /// Disposes of the underlying resource.
    ~ResourceHandle() { if (resource_ptr_) delete resource_ptr_; }

    int *get_resource() { return resource_ptr_; }

    void set_resource(int a)
    {
        if (resource_ptr_ == nullptr) resource_ptr_ = new int;
        *resource_ptr_ = a;
    }
};

int main()
{
    DoublyLinkedList<ResourceHandle> list;

    assert(list.size() == 0);

    ResourceHandle a;
    a.set_resource(42);

    list.push_back(a);

    assert(a.get_resource() != nullptr);

    list.push_back(std::move(a));

    assert(a.get_resource() == nullptr);

    assert(list.size() == 2);

    for (DoublyLinkedList<ResourceHandle>::Iterator it = list.begin(); it != list.end(); it++)
    {
        std::cout << "elem = " << *(*it).get_resource() << "\n";
    }

    return 0;
}
