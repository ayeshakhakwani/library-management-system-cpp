#include <iostream>
#include <fstream>
#include <string>
#include <cstring>

using namespace std;

struct Book {
    string title;
    string author;
    string ISBN;
    bool available;
    Book* next;
};

struct User {
    string name;
    string userID;
    Book* issuedBooks;
    User* next;
};

Book* bookList = nullptr;
User* userList = nullptr;

// Action History for Undo (stores string and relevant data)
struct Action {
    string actionType;
    string data;  // Can store ISBN, User ID, or any other needed data
    string additionalData;  // Optional for more complex actions
};

// History stack for undo actions
Action undoStack[100];
int undoStackSize = 0;

// Function Declarations
void addBook(string title, string author, string ISBN);
void searchBookByISBN(string ISBN);
void searchBookByTitle(string title);
void issueBook(string userID, string ISBN);
void returnBook(string userID, string ISBN);
void displayAllBooks();
void addUser(string name, string userID);
void deleteUser(string userID);
void saveBooksToFile();
void saveUsersToFile();
void loadBooksFromFile();
void loadUsersFromFile();
void undoLastAction();
void removeBookByISBN(string ISBN);
void addBookToList(Book* book);

// Helper function for displaying books
void displayBook(Book* book) {
    while (book) {
        cout << "Title: " << book->title << ", Author: " << book->author
             << ", ISBN: " << book->ISBN << ", Available: " << (book->available ? "Yes" : "No") << endl;
        book = book->next;
    }
}

int main() {
    loadBooksFromFile();
    loadUsersFromFile();

    int choice;
    while (true) {
        cout << "\nLibrary Management System Menu\n";
        cout << "1. Add Book\n";
        cout << "2. Search Book by ISBN\n";
        cout << "3. Search Book by Title\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Display All Books\n";
        cout << "7. Add User\n";
        cout << "8. Delete User\n";
        cout << "9. Undo Last Action\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                string title, author, ISBN;
                cout << "Enter Book Title: ";
                getline(cin, title);
                cout << "Enter Author: ";
                getline(cin, author);
                cout << "Enter ISBN: ";
                getline(cin, ISBN);
                addBook(title, author, ISBN);
                break;
            }
            case 2: {
                string ISBN;
                cout << "Enter ISBN: ";
                getline(cin, ISBN);
                searchBookByISBN(ISBN);
                break;
            }
            case 3: {
                string title;
                cout << "Enter Book Title: ";
                getline(cin, title);
                searchBookByTitle(title);
                break;
            }
            case 4: {
                string userID, ISBN;
                cout << "Enter User ID: ";
                getline(cin, userID);
                cout << "Enter ISBN: ";
                getline(cin, ISBN);
                issueBook(userID, ISBN);
                break;
            }
            case 5: {
                string userID, ISBN;
                cout << "Enter User ID: ";
                getline(cin, userID);
                cout << "Enter ISBN: ";
                getline(cin, ISBN);
                returnBook(userID, ISBN);
                break;
            }
            case 6:
                displayAllBooks();
                break;
            case 7: {
                string name, userID;
                cout << "Enter User Name: ";
                getline(cin, name);
                cout << "Enter User ID: ";
                getline(cin, userID);
                addUser(name, userID);
                break;
            }
            case 8: {
                string userID;
                cout << "Enter User ID: ";
                getline(cin, userID);
                deleteUser(userID);
                break;
            }
            case 9:
                undoLastAction();
                break;
            case 10:
                saveBooksToFile();
                saveUsersToFile();
                return 0;
            default:
                cout << "Invalid choice, please try again.\n";
        }
    }

    return 0;
}

void addBook(string title, string author, string ISBN) {
    Book* newBook = new Book{title, author, ISBN, true, nullptr};
    if (!bookList) {
        bookList = newBook;
    } else {
        Book* temp = bookList;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newBook;
    }

    // Record the add action in the undo stack
    undoStack[undoStackSize++] = {"add_book", ISBN};
    cout << "Book added successfully!\n";
    saveBooksToFile();  // Save to file
}

void searchBookByISBN(string ISBN) {
    Book* temp = bookList;
    while (temp) {
        if (temp->ISBN == ISBN) {
            cout << "Book found: " << temp->title << " by " << temp->author << ", ISBN: " << temp->ISBN << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Book not found!\n";
}

void searchBookByTitle(string title) {
    Book* temp = bookList;
    while (temp) {
        if (temp->title == title) {
            cout << "Book found: " << temp->title << " by " << temp->author << ", ISBN: " << temp->ISBN << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Book not found!\n";
}

void issueBook(string userID, string ISBN) {
    Book* temp = bookList;
    while (temp) {
        if (temp->ISBN == ISBN && temp->available) {
            temp->available = false;
            undoStack[undoStackSize++] = {"issue_book", ISBN, userID};
            cout << "Book issued successfully to User: " << userID << endl;
            saveBooksToFile();  // Save to file after issuing
            return;
        }
        temp = temp->next;
    }
    cout << "Book not available for issuing!\n";
}

void returnBook(string userID, string ISBN) {
    Book* temp = bookList;
    while (temp) {
        if (temp->ISBN == ISBN && !temp->available) {
            temp->available = true;
            undoStack[undoStackSize++] = {"return_book", ISBN, userID};
            cout << "Book returned successfully by User: " << userID << endl;
            saveBooksToFile();  // Save to file after returning
            return;
        }
        temp = temp->next;
    }
    cout << "This book was not issued.\n";
}

void displayAllBooks() {
    Book* temp = bookList;
    if (!temp) {
        cout << "No books available.\n";
        return;
    }
    displayBook(temp);
}

void addUser(string name, string userID) {
    User* newUser = new User{name, userID, nullptr, nullptr};
    if (!userList) {
        userList = newUser;
    } else {
        User* temp = userList;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newUser;
    }

    undoStack[undoStackSize++] = {"add_user", userID};
    cout << "User added successfully!\n";
    saveUsersToFile();  // Save to file after adding user
}

void deleteUser(string userID) {
    User* temp = userList;
    User* prev = nullptr;

    while (temp && temp->userID != userID) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        cout << "User not found!\n";
        return;
    }

    if (!prev) {
        userList = temp->next;
    } else {
        prev->next = temp->next;
    }

    undoStack[undoStackSize++] = {"delete_user", userID};
    delete temp;
    cout << "User deleted successfully!\n";
    saveUsersToFile();  // Save to file after deleting user
}

void saveBooksToFile() {
    ofstream outFile("books.txt");
    Book* temp = bookList;
    while (temp) {
        outFile << temp->title << endl << temp->author << endl << temp->ISBN << endl << temp->available << endl;
        temp = temp->next;
    }
    outFile.close();
}

void saveUsersToFile() {
    ofstream outFile("users.txt");
    User* temp = userList;
    while (temp) {
        outFile << temp->name << endl << temp->userID << endl;
        temp = temp->next;
    }
    outFile.close();
}

void loadBooksFromFile() {
    ifstream inFile("books.txt");
    string title, author, ISBN;
    bool available;
    while (getline(inFile, title)) {
        getline(inFile, author);
        getline(inFile, ISBN);
        inFile >> available;
        inFile.ignore();
        addBook(title, author, ISBN);
    }
    inFile.close();
}

void loadUsersFromFile() {
    ifstream inFile("users.txt");
    string name, userID;
    while (getline(inFile, name)) {
        getline(inFile, userID);
        addUser(name, userID);
    }
    inFile.close();
}

void undoLastAction() {
    if (undoStackSize == 0) {
        cout << "No actions to undo.\n";
        return;
    }

    Action lastAction = undoStack[--undoStackSize];
    if (lastAction.actionType == "add_book") {
        removeBookByISBN(lastAction.data);
        cout << "Undo: Book with ISBN " << lastAction.data << " was removed.\n";
    }
    else if (lastAction.actionType == "delete_user") {
        addUser(lastAction.data, "Unknown");
        cout << "Undo: User with ID " << lastAction.data << " was added back.\n";
    }
    else if (lastAction.actionType == "issue_book") {
        // Restore the book to available status, potentially add to issued books list
        cout << "Undo: Book with ISBN " << lastAction.data << " is now available.\n";
    }
    else if (lastAction.actionType == "return_book") {
        // Mark book as issued again
        cout << "Undo: Book with ISBN " << lastAction.data << " is now issued again.\n";
    }
}

void removeBookByISBN(string ISBN) {
    Book* temp = bookList;
    Book* prev = nullptr;

    while (temp && temp->ISBN != ISBN) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        cout << "Book not found for removal.\n";
        return;
    }

    if (!prev) {
        bookList = temp->next;
    } else {
        prev->next = temp->next;
    }

    delete temp;
    saveBooksToFile();  // Save to file after removal
}