#pragma once

#include <iostream>
#include <stdexcept>

#include "SortedList.h"

namespace mtm {
    template <typename T>
    class SortedList {
    private:
        struct Node {
            T value; // value in a generic type
            Node* next; //pointer to the next node in the list
            //Node constractor:
            Node(const T& value) : value(value), next(nullptr) {
            }
        };


        Node* head; //pointer to the head node of the list
        int size; //saves how many nodes in the list

    public:
        //declaration of a ConstIterator
        class ConstIterator;

        //constructors and destructor:
        SortedList() : head(nullptr), size(0) {
        } // - creates an empty list.
        SortedList(const SortedList& original) : head(nullptr), size(0) {
            //copy constractor of Node
            for (SortedList<T>::ConstIterator iterator = original.begin();
                 iterator != original.end(); ++iterator) {
                this->insert(*iterator);
            }
        }

        SortedList& operator=(const SortedList& original) {
            //- assignment operator
            if (this == &original) {
                //if it's the same list, no need to copy
                return *this;
            }

            Node* newHead = nullptr;
            Node* newTail = nullptr;
            int newSize = 0;

            try {
                for (ConstIterator iterator = original.begin(); iterator != original.end();
                     ++iterator) {
                    //copy all elements from the list we wish to change to a new list
                    Node* newNode = new Node(*iterator);
                    if (newHead == nullptr) {
                        newHead = newNode;
                        newTail = newNode;
                    }
                    else {
                        newTail->next = newNode;
                        newTail = newNode;
                    }
                    newSize++;
                }
            }
            catch () {
                while (newHead) {
                    //exception while copying - remove all values from the new list
                    Node* temp = newHead;
                    newHead = newHead->next;
                    delete temp;
                }
                throw;
            }
            while (head) { //if copy succeeded
                //remove all values from the list we wish to change
                Node* temp = head;
                head = head->next;
                delete temp;
            }
            head = newHead;
            size = newSize;

            return *this;
        }


                SortedList& insert(T element)
                {
                    Node* newNode = new Node(element);
                    //creates a new node for the element and next will be null[tr
                    if (head == nullptr) {
                        //if this list is empty,
                        head = newNode; // update head
                        ++(this->size);
                        return *this;
                        //or if element should go before the head node's value
                    }
                    else if (element > head->value) {
                        newNode->next = head; //new node points to the head
                        head = newNode; // update head
                        ++(this->size);
                        return *this;
                    }
                    Node* pointer = head; //need to insert node in the middle or the end of the list
                    while (pointer->next != nullptr && !(element > pointer->next->value)) {
                        pointer = pointer->next; //move pointer
                    }
                    //when loop done, current value of the list isn't bigger or equal to element anymore
                    newNode->next = pointer->next;
                    pointer->next = newNode;
                    size++;
                    return *this;
                }


                int length() const
                {
                    return size;
                }


                ~SortedList()
                {
                    // - destructor
                    Node* current = head;
                    while (current != nullptr) {
                        Node* temp = current;
                        current = current->next;
                        delete temp;
                    }
                }

                SortedList& remove(const T& element)
                {
                    // maybe void
                    if (head == nullptr) {
                        //if list is empty, nothing to remove
                        return *this;
                    }
                    if (!(head->value > element) && !(element > head->value)) {
                        //if element is the first
                        Node* toDelete = head;
                        head = head->next;
                        delete toDelete;
                        size--;
                        return *this;
                    }
                    Node* pointer = head; //pointer to run the list
                    while (pointer->next != nullptr && (pointer->next->value > element
                        || element > pointer->next->value)) {
                        pointer = pointer->next;
                    }
                    if (pointer->next != nullptr) {
                        //otherwise we didn't find element in the list
                        Node* toDelete = pointer->next;
                        pointer->next = pointer->next->next;
                        delete toDelete;
                        size--;
                    }
                    return *this;
                }

                SortedList& remove(const ConstIterator& iterator)
                {
                    if (!(iterator != end())) {
                        return *this; //nothing to remove
                    }
                    return remove(*iterator);
                    //return the remove function with the element of the iterator
                }

                template
                <
                typename Predicate >
                SortedList filter(Predicate predicate) const
                {
                    SortedList filteredList;
                    for (auto iterator = begin(); iterator != end(); ++iterator) {
                        if (predicate(*iterator)) {
                            //check the predicate
                            filteredList.insert(*iterator);
                            //add the filtered elements to filteredList
                        }
                    }
                    return filteredList;
                }

                template
                <
                typename Operation >
                SortedList apply(Operation operation) const
                {
                    SortedList appliedList;
                    for (auto iterator = begin(); iterator != end(); ++iterator) {
                        appliedList.insert(operation(*iterator));
                        //add the operation result to appliedList
                    }
                    return appliedList;
                }


                //these methods have sortedList as the invoking object and simply use
                //the ConstTtertor's construtor to return an Iterator to the begning of the linked list/SprtedList
                //and to the end of the sortedList
                //the begining of the sorted list is reprensted by the first node in the list
                //the end method is instructed to return a pointer to one after the last elemnt inside the sprtedlist which
                // is not a node in the list it is a pointer called nullptr
                // these methods call the constructor defined inside of the private part Iterator class
                //which is alright because SortLIst is a friend to the Iterator class
                ConstIterator begin() const
                {
                    return ConstIterator(head);
                }

                ConstIterator end() const
                {
                    return ConstIterator(nullptr);
                }


                /* functions:
                * 8. insert - inserts a new element to the list
                * 9. remove - removes an element from the list
                * 10. length - returns the number of elements in the list
                * 11. filter - returns a new list with elements that satisfy a given condition
                * 12. apply - returns a new list with elements that were modified by an operation
                */
            };

            // The definition of a ConstIterator for a SortedList
            //a ConstIterator is an object with one field and that field contains the node inside
            // the LinkedList that the iterator 'points' too
            // then iterator to the sortedLInkedList is const because we don't want the user to have the ability
            // to accesses/modify an element(Node) inside a SORTED list because they might ruin the order inside the list
            //if teh user wants to add an elemnt to teh list it has a method classed insert whcih was created for that purpose

            template
            <
            class T
            >

            class SortedList<T>::ConstIterator {
                /**
                 * the class should support the following public interface:
                 * if needed, use =defualt / =delete
                 *
                 * constructors and destructor:
                 * 1. a ctor(or ctors) your implementation needs
                 * 2. copy constructor
                 * 3. operator= - assignment operator
                 * 4. ~ConstIterator() - destructor
                 *
                 * operators:
                 * 5. operator* - returns the element the iterator points to
                 * 6. operator++ - advances the iterator to the next element
                 * 7. operator!= - returns true if the iterator points to a different element

                 */


                //this line of code allows me to use the NickName Node instead of the full
                // precise name of the Node variable (which is a subclass of the SortedList class)
                using Node = typename SortedList<T>::Node;
                const Node* current; //iterator has a field that points to the current node
                //constructor for a ConstIterator
                //we made teh constructor explicit so that teh compiler would not be able to
                // automatically convert a random Node* into an Iterator
                // NOT EVERY Node* is a valid Iterator


                explicit ConstIterator(const Node* node) : current(node) {
                }

                friend class SortedList<T>; //allows begin and end to call teh constructor
            public:
                //copy constructor is public cuz users want to be able to copy iterators

                ConstIterator(const ConstIterator&) = default;
                // the = opertator needs to be public so that users can run for loops and
                // iterate over the SortedList
                ConstIterator& operator=(const ConstIterator&) = default;
                ~ConstIterator() = default;
                //there is no point to having a default constructor for an iterator because it might point to null
                //which is the same as returning end()
                ConstIterator() = delete;
                //the ++ operator has an invoking object of an iterator (the iterator has a field that points to
                //the current element inside the linked list)
                //and will return a reference to a pointer to the next node
                //inside the linked list.
                ConstIterator& operator++() {
                    //if the iterator is currently pointing to the last node inside the linked list
                    //then there isn't a 'next node' so we will throw an error
                    if (current == nullptr) {
                        throw std::out_of_range("Iterator out of range");
                    }
                    current = current->next;
                    return *this; //will return a reference to an iterator after it was updated
                    //
                }

                //other and this point to the same place in memory meaning that they are the
                //same pointer then the function will return false and other it will return true
                bool operator!=(const ConstIterator& other) const {
                    //this is a comparision between two pointers which is defined
                    if (current == other.current) {
                        return false;
                    }
                    return true;
                }

                //this opertar will return the value that the iterator is pointing at. meaning it will derefrnce
                //the value of the iterator, not allowing us to change the value of the iterator only to read  that value.
                const T& operator*() const {
                    //if the current iterator is pointing to the element after the last element of the list then current is null
                    //and the current Node is not defined
                    if (current == nullptr) {
                        throw std::out_of_range("Iterator out of range");
                    }
                    return current->value;
                    //dereferencing the iterator to the current node which has an element
                    //of type typename
                }
            };
        }

    /**
             *
             * the class should support the following public interface:
             * if needed, use =defualt / =delete
             */

