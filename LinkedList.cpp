#include <cstdlib>
#include <new>
#include "splashkit.h"
using std::to_string;

/**
 * A node is a struct that contains a pointer to the next node,
 * and a data value.
 *
 * @tparam T The type of the data that will be stored in the node.
 * @field next A pointer to the next node in the list.
 * @field data The data that is stored in the node.
 */
template <typename T>
struct node
{
    node<T> *next;
    T data;
};

/**
 * A linked list is a struct that contains a pointer to the
 * first node, and the last node of the list.
 *
 * @tparam T The type of the data that will be stored in the list.
 * @field first A pointer to the first node in the list.
 * @field last A pointer to the last node in the list.
 */
template <typename T>
struct linked_list
{
    node<T> *first;
    node<T> *last;
};

/**
 * Create a new linked list.
 *
 * @tparam T The type of the data that will be stored in the list.
 * @return linked_list<T>* A pointer to the new linked list.
 */
template <typename T>
linked_list<T> *new_linked_list()
{
    linked_list<T> *list = (linked_list<T> *)malloc(sizeof(linked_list<T>));
    list->first = nullptr;
    list->last = nullptr;
    return list;
}  

/**
 * Add a new node to the end of the list.
 *
 * @tparam T The type of the data that will be stored in the list.
 * @param list A pointer to the linked list to add the node to.
 * @param data The data to store in the new node.
 */
template <typename T>
void linked_list_add(linked_list<T> *list, T data)
{
    node<T> *new_node = (node<T> *)malloc(sizeof(node<T>));
    // Placement construct the data
    new (&new_node->data) T();

    new_node->data = data;
    new_node->next = nullptr;

    if (list->first == nullptr)
    {
        list->first = new_node;
        list->last = new_node;
    }
    else
    {
        list->last->next = new_node;
        list->last = new_node;
    }
}

/**
 * @brief Inserts a new node at any index in the linked list.
 * 
 * @tparam T The type of the data that will be stored in the list.
 * @param list A pointer to the linked list to insert the node into.
 * @param index The index to insert the new node at.
 * @param data The data to store in the new node.
 */
template <typename T>
void linked_list_insert(linked_list<T> *list, unsigned int index, T data)
{
    node<T> *new_node = (node<T> *)malloc(sizeof(node<T>));
    // Placement construct the data
    new (&new_node->data) T();

    new_node->data = data;
    new_node->next = nullptr;

    if (index == 0)
    {
        new_node->next = list->first;
        list->first = new_node;
        if (list->last == nullptr)
        {
            list->last = new_node;
        }
        return;
    }

    node<T> *current = list->first;
    node<T> *previous = nullptr;
    unsigned int current_index = 0;

    while (current != nullptr && current_index < index)
    {
        previous = current;
        current = current->next;
        current_index++;
    }

    previous->next = new_node;
    new_node->next = current;

    if (new_node->next == nullptr)
    {
        list->last = new_node;
    }
}

/**
 * Free the linked list and all its nodes.
 *
 * @tparam T The type of the data that is stored in the list.
 * @param list A pointer to the linked list to free.
 */
template <typename T>
void free_linked_list(linked_list<T> *list)
{
    if (list != nullptr)
    {
        node<T> *current = list->first;
        while (current != nullptr)
        {
            node<T> *next = current->next;
            // Call destructor for the data
            current->data.~T();
            current->next = nullptr;
            free(current);
            current = next;
        }
        list->first = nullptr;
        list->last = nullptr;
        free(list);
    }
}

/**
 * Remove the indicated node from the list.
 *
 * @tparam T The type of the data that will be stored in the list.
 * @param list A pointer to the linked list to remove the node from.
 * @param node The node to remove from the list.
 */
template <typename T>
void remove_node(linked_list<T> *list, node<T> *node_to_remove)
{
    node<T> *previous = nullptr;
    // Check if we are removing the first node.
    if (list->first == node_to_remove)
    {
        // Set first to the 2nd node, if it exists
        list->first = node_to_remove->next;
    }

    // Find the previous node
    node<T> *current = list->first;
    while (current != node_to_remove && current != nullptr)
    {
        previous = current;
        current = current->next;
    }
    // If we found the node, remove it
    if (current == nullptr)
    {
        return; // Node not found
    }
    // Skip over the node to remove it
    previous->next = node_to_remove->next;

    // Check if we are removing the last node
    if (list->last == node_to_remove)
    {
        list->last = previous;
    }

    // Clear data from node
    node_to_remove->next = nullptr;
    node_to_remove->data.~T();
    // Free the node memory
    free(node_to_remove);
}


