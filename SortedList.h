#pragma once

#include <iostream>
#include <stdexcept>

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
        //constructors and destructor:
        SortedList() : head(nullptr), size(0) {
        } // - creates an empty list.
        SortedList(const SortedList& original) : head(nullptr), size(0) {
            //copy constractor
            Node* current = original.head;
            while (current != nullptr) {
                insert(current->value);
                current = current->next;
            }
        }

        SortedList& operator=(const SortedList& original) {
            //- assignment operator
            if (this != &original) {
                Node* current = head;
                while (current != nullptr) {
                    Node* temporary = current;
                    current = current->next;
                    delete temporary;
                }
                head = nullptr;
                size = 0;
                current = original.head;
                while (current != nullptr) {
                    insert(current->value);
                    current = current->next;
                }
            }

            return *this;
        }

        SortedList& insert(T element) {
            Node* newNode = new Node(element); //creates a new node for the element
            if (this->head == nullptr || element > this->head->value) {
                //if this list is empty,or if element should go to the head of the list
                newNode->next = head; //new node points to the head
                head = newNode; // update head
                ++this->size;
                return *this;
            }
            Node* pointer = this->head; //if it's not empty we need to check the right location
            while (pointer->next != nullptr && pointer->next->value >= element) {
                pointer = pointer->next; //move pointer
            }
            //when loop done, current value of the list isn't bigger than element anymore
            newNode->next = pointer->next;
            pointer->next = newNode;
            size++;
            return *this;
        }



        int length() const {
            return size;
        }


        ~SortedList() {
            // - destructor
            Node* current = head;
            while (current != nullptr) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }

        SortedList& remove(const T& element) {
            // maybe void
            if (head == nullptr) {
                //if list is empty, nothing to remove
                return *this;
            }
            if (head->value == element) {
                //if element is the first
                const Node* toDelete = head;
                head = head->next;
                delete toDelete;
                size--;
                return *this;
            }
            Node* pointer = head; //pointer to run the list
            while (pointer->next != nullptr && pointer->next->value != element) {
                pointer = pointer->next;
            }
            if (pointer->next != nullptr) {
                //otherwise we didn't find element in the list
                const Node* toDelete = pointer->next;
                pointer->next = pointer->next->next;
                delete toDelete;
                size--;
            }
            return *this;
        }


        ConstIterator begin() const {
            return ConstIterator(head);
        }
        ConstIterator end() const {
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

    template <class T>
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


        const Node* current; //iterator points to the current node
        explicit ConstIterator(const Node* node) : current(node){}
    public:

        ConstIterator& operator++() {
           if(current == nullptr) {//if the iterator is at the end of the list
               throw std::out_of_range("Iterator out of range");
           }
            current = current ->next;
            return +this; 
        }




/**
         *
         * the class should support the following public interface:
         * if needed, use =defualt / =delete
         */

