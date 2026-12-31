#include <iostream>
#include <string>
using namespace std;

class LibraryBook {
private:
    int bookId;
    string bookTitle;
    string authorName;
    int numberOfCopies;
    float price;
    static int totalBooks;

public:
    LibraryBook() {
        bookId = 0;
        bookTitle = "";
        authorName = "";
        numberOfCopies = 0;
        price = 0.0;
        totalBooks++;
    }

    LibraryBook(int id, string title, string author, int copies, float p) {
        bookId = id;
        bookTitle = title;
        authorName = author;
        numberOfCopies = copies;
        price = p;
        totalBooks++;
    }

    LibraryBook(const LibraryBook &b) {
        bookId = b.bookId;
        bookTitle = b.bookTitle;
        authorName = b.authorName;
        numberOfCopies = b.numberOfCopies;
        price = b.price;
        totalBooks++;
    }

    void inputDetails();
    void displayDetails();
    float calculateValue();
    void showTitleLength();

    float* getPricePtr() {
        return &price;
    }

    void setCopies(int c) {
        numberOfCopies = c;
    }

    static int getTotalBooks() {
        return totalBooks;
    }
};

int LibraryBook::totalBooks = 0;

void LibraryBook::inputDetails() {
    cout << "Enter Book ID: ";
    cin >> bookId;
    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, bookTitle);

    cout << "Enter Author Name: ";
    getline(cin, authorName);

    cout << "Enter Number of Copies: ";
    cin >> numberOfCopies;

    cout << "Enter Price: ";
    cin >> price;
}

void LibraryBook::displayDetails() {
    cout << "Book ID: " << bookId << endl;
    cout << "Title: " << bookTitle << endl;
    cout << "Author: " << authorName << endl;
    cout << "Copies: " << numberOfCopies << endl;
    cout << "Price: " << price << endl;
    cout << "Total Value: " << calculateValue() << endl;
    cout << "-------------------------" << endl;
}

float LibraryBook::calculateValue() {
    return numberOfCopies * price;
}

void LibraryBook::showTitleLength() {
    cout << "Length of title \"" << bookTitle << "\": " << bookTitle.length() << " characters" << endl;
}

void displayTotalLibraryValue(LibraryBook books[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++) {
        total += books[i].calculateValue();
    }
    cout << "\nTotal Value of All Books in Library: " << total << endl;
}

void updateCopies(LibraryBook &book, int newCopies) {
    book.setCopies(newCopies);
}

int main() {
    const int n = 3;
    LibraryBook books[n];

    cout << "--- Library Book Management System ---\n";

    for (int i = 0; i < n; i++) {
        cout << "\nEnter details for Book " << i + 1 << ":\n";
        books[i].inputDetails();
    }

    cout << "\n--- All Book Details ---\n";
    for (int i = 0; i < n; i++) {
        cout << "Book " << i + 1 << ":\n";
        books[i].displayDetails();
    }

    displayTotalLibraryValue(books, n);

    int choice;
    cout << "\nEnter book number (1-3) to view price using pointer: ";
    cin >> choice;
    if (choice >= 1 && choice <= n) {
        float *pricePtr = books[choice - 1].getPricePtr();
        cout << "Price of Book " << choice << " (using pointer): " << *pricePtr << endl;
    } else {
        cout << "Invalid book number!" << endl;
    }

    int updateChoice, newCopies;
    cout << "\nEnter book number (1-3) to update number of copies: ";
    cin >> updateChoice;
    if (updateChoice >= 1 && updateChoice <= n) {
        cout << "Enter new number of copies: ";
        cin >> newCopies;
        updateCopies(books[updateChoice - 1], newCopies);

        cout << "\nUpdated Book Details:\n";
        books[updateChoice - 1].displayDetails();
        displayTotalLibraryValue(books, n);
    } else {
        cout << "Invalid book number!" << endl;
    }

    int titleChoice;
    cout << "\nEnter book number (1-3) to display title length: ";
    cin >> titleChoice;
    if (titleChoice >= 1 && titleChoice <= n) {
        books[titleChoice - 1].showTitleLength();
    } else {
        cout << "Invalid book number!" << endl;
    }

    cout << "\n--- Copy Constructor Demo ---\n";
    LibraryBook copiedBook = books[0];
    cout << "Copied Book 1 Details:\n";
    copiedBook.displayDetails();

    cout << "--- Parameterized Constructor Demo ---\n";
    LibraryBook sampleBook(104, "C++ Programming", "Bjarne Stroustrup", 2, 550.0);
    sampleBook.displayDetails();

    cout << "Total number of book records: " << LibraryBook::getTotalBooks() << endl;

    return 0;
}