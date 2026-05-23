#include <iostream>
#include <vector>
#include <string>
#include <windows.h>

using namespace std;

class LibraryBook {
private:
    string bookName;
    int bookID;
    string authorName;
    bool isIssued;

public:
    LibraryBook(string name, int id, string author) {
        bookName = name;
        bookID = id;
        authorName = author;
        isIssued = false;
    }

    void issueBook() {

        if (isIssued) {

            cout << "\nBook Already Issued!\n";
        }
        else {

            isIssued = true;
            cout << "\nBook Issued Successfully!\n";
        }
    }

    void returnBook() {

        if (!isIssued) {

            cout << "\nBook Was Not Issued!\n";
        }
        else {

            isIssued = false;
            cout << "\nBook Returned Successfully!\n";
        }
    }

    void displayBook() const {

        cout << "\n===================================";
        cout << "\n           BOOK DETAILS";
        cout << "\n===================================";
        cout << "\nBook Name     : " << bookName;
        cout << "\nBook ID       : " << bookID;
        cout << "\nAuthor Name   : " << authorName;
        cout << "\nStatus        : ";

        if (isIssued)
            cout << "Issued";
        else
            cout << "Available";

        cout << "\n===================================\n";
    }

    int getBookID() const {
        return bookID;
    }

    string getBookName() const {
        return bookName;
    }

    bool getIssueStatus() const {
        return isIssued;
    }
};

LibraryBook* findBook(vector<LibraryBook>& books, int id) {

    for (auto &book : books) {

        if (book.getBookID() == id) {
            return &book;
        }
    }

    return nullptr;
}

void displayAllBooks(vector<LibraryBook>& books) {

    cout << "\n========== LIBRARY BOOKS ==========\n";

    if (books.empty()) {

        cout << "\nNo Books Available!\n";
        return;
    }

    for (auto &book : books) {

        book.displayBook();
    }

    cout << "\nTotal Books: " << books.size() << endl;
}

void deleteBook(vector<LibraryBook>& books, int id) {

    for (auto it = books.begin(); it != books.end(); it++) {

        if (it->getBookID() == id) {

            cout << "\nBook Removed Successfully!\n";
            books.erase(it);
            return;
        }
    }

    cout << "\nBook Not Found!\n";
}

void totalBooks(vector<LibraryBook>& books) {

    cout << "\nTotal Number of Books : "
         << books.size() << endl;
}

void availableBooks(vector<LibraryBook>& books) {

    int count = 0;

    for (auto &book : books) {

        if (!book.getIssueStatus()) {
            count++;
        }
    }

    cout << "\nAvailable Books : " << count << endl;
}

void setTheme() {

    system("Color E0");
}

int main() {

    setTheme();

    vector<LibraryBook> books;

    books.push_back(LibraryBook("Harry Potter", 101, "J.K Rowling"));
    books.push_back(LibraryBook("Atomic Habits", 102, "James Clear"));
    books.push_back(LibraryBook("Wings of Fire", 103, "A.P.J Abdul Kalam"));
    books.push_back(LibraryBook("The Alchemist", 104, "Paulo Coelho"));
    books.push_back(LibraryBook("Rich Dad Poor Dad", 105, "Robert Kiyosaki"));

    int choice;

    cout << "========================================\n";
    cout << "       LIBRARY MANAGEMENT SYSTEM\n";
    cout << "========================================\n";

    do {

        cout << "\n============== MENU ==============";
        cout << "\n1. Add New Book";
        cout << "\n2. Issue Book";
        cout << "\n3. Return Book";
        cout << "\n4. Display Book Details";
        cout << "\n5. Display All Books";
        cout << "\n6. Remove Book";
        cout << "\n7. Search Book";
        cout << "\n8. Total Books";
        cout << "\n9. Available Books";
        cout << "\n10. Exit";
        cout << "\n==================================";
        cout << "\nEnter Your Choice: ";

        cin >> choice;

        switch(choice) {

        case 1: {

            string name;
            string author;
            int id;

            cin.ignore();

            cout << "\nEnter Book Name: ";
            getline(cin, name);

            cout << "Enter Author Name: ";
            getline(cin, author);

            cout << "Enter Book ID: ";
            cin >> id;

            if (findBook(books, id) != nullptr) {

                cout << "\nBook ID Already Exists!\n";
                break;
            }

            books.push_back(
                LibraryBook(name, id, author)
            );

            cout << "\nNew Book Added Successfully!\n";

            break;
        }

        case 2: {

            int id;

            cout << "\nEnter Book ID: ";
            cin >> id;

            LibraryBook* book =
                findBook(books, id);

            if (book != nullptr) {

                book->issueBook();
            }
            else {

                cout << "\nBook Not Found!\n";
            }

            break;
        }

        case 3: {

            int id;

            cout << "\nEnter Book ID: ";
            cin >> id;

            LibraryBook* book =
                findBook(books, id);

            if (book != nullptr) {

                book->returnBook();
            }
            else {

                cout << "\nBook Not Found!\n";
            }

            break;
        }

        case 4: {

            int id;

            cout << "\nEnter Book ID: ";
            cin >> id;

            LibraryBook* book =
                findBook(books, id);

            if (book != nullptr) {

                book->displayBook();
            }
            else {

                cout << "\nBook Not Found!\n";
            }

            break;
        }

        case 5:

            displayAllBooks(books);
            break;

        case 6: {

            int id;

            cout << "\nEnter Book ID to Remove: ";
            cin >> id;

            deleteBook(books, id);

            break;
        }

        case 7: {

            int id;

            cout << "\nEnter Book ID to Search: ";
            cin >> id;

            LibraryBook* book =
                findBook(books, id);

            if (book != nullptr) {

                cout << "\nBook Found!\n";
                book->displayBook();
            }
            else {

                cout << "\nBook Not Found!\n";
            }

            break;
        }

        case 8:

            totalBooks(books);
            break;

        case 9:

            availableBooks(books);
            break;

        case 10:

            cout << "\nThank You For Using Our Library System!\n";
            break;

        default:

            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while(choice != 10);

    return 0;
}
