#include "Inventory.h"
#include <iostream>
#include <algorithm>

// Constructor
Inventory::Inventory() {
    // Vector is automatically initialized as empty
}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
    // Delete all Book objects to prevent memory leaks
        // Vector is automatically initialized as empty
        Node* current = head;
        while (current != nullptr) {
            Node* newNode = current->next;
            delete current->data;
            delete current;
            current = newNode;
        }
        head = nullptr;


}

// Add a book to the inventory (sorted by title alphabetically)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) {
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }
    Node* newNode = new Node();
    newNode->data = bookPtr;
    newNode->next = nullptr;
    if (head == nullptr) {
        newNode->next = head;
        head = newNode;
    } else{
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }

    // Find the correct position to insert (alphabetical order by title)
    // books.insert(insertPos, bookPtr);
    std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
}

// Display all books in the inventory
void Inventory::displayAll() const {
    if (head == nullptr) {
        std::cout << "No books in inventory.\n";
        return;
    }

    std::cout << "\n=== INVENTORY CONTENTS ===\n";
    std::cout << "Total books: " << getBookCount() << "\n\n";

    Node* current = head;
    int count =1;
    while (current != nullptr) {
        current->data->displayInfo();
        current = current->next;
    }

    std::cout << "\n";
}

// Remove a book by title
void Inventory::removeBook(const std::string& title) {
if (head == nullptr) {
    std::cout << "No books in inventory.\n";
    return;
}
    if (head->data->getTitle() == title) {
        std::cout << "Book '" << title << "' removed from inventory.\n";
        head = head->next;
        delete head;
        std::cout << "Book '" << title << "' removed from inventory.\n";
        return;
    }
Node* previous = head;
    Node* current = head;
    while (current != nullptr) {
        if (current->data->getTitle() == title) {
            previous->next = current->next;
            delete current->data;
            delete current;
            std::cout << "Book '" << title << "' removed from inventory.\n";
            return;

        }
        previous = current;
        current = current->next;
    }

        std::cout << "Book '" << title << "' not found in inventory.\n";
}

// Get the number of books
size_t Inventory::getBookCount() const {
    size_t count = 0;
    Node* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }

    return count;
}

// Search for a book by title
Book* Inventory::findBook(const std::string& title) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data->getTitle() == title) {
            return current->data;
        }
        current = current->next;
    }

    
    return nullptr;
}

// Check if inventory is empty
bool Inventory::isEmpty() const {
    return head == nullptr;
}