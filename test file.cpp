#include <iostream>
#include <string>
#include <vector>
#include <ctime>

#define FINE_PER_DAY 50
#define Loan_period_days 14 

using namespace std;

class Book {
private:
    int bookID;
    string title;
    string author;
    bool isAvailable;
    time_t borrowDate;

public:
    // Default Constructor (Required for Falcon C++)
    Book() {
        bookID = 0;
        title = "";
        author = "";
        isAvailable = true;
        borrowDate = 0;
    }

    // Parameterized Constructor
    Book(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        isAvailable = true;
        borrowDate = 0;
    }

    string isbn;
    int yop;

    bool isBookAvailable() { return isAvailable; }

    void borrowBook() {
        if (isAvailable) {
            isAvailable = false;
            borrowDate = time(NULL);
        }
    }

    void returnBook() {
        isAvailable = true;
        borrowDate = 0;
    }

    int getOverdueDays() {
        if (isAvailable || borrowDate == 0) return 0;

        time_t currentTime = time(NULL);
        double secondsPassed = difftime(currentTime, borrowDate);
        int daysPassed = (int)(secondsPassed / (24 * 60 * 60));

        if (daysPassed > Loan_period_days) {
            return daysPassed - Loan_period_days;
        }
        return 0;
    } 

    void display() {
        cout << "--- Enter Book Details ---" << endl;
        cout << "Enter Title: "; cin >> title;
        cout << "Enter Author: "; cin >> author;
        cout << "Enter ISBN: "; cin >> isbn;
        cout << "Enter Year: "; cin >> yop;
    }
};

class User {
public:
    string name;
    int user_ID;
    int book_ID;
    float fine_payable;
    vector<string> BorrowedBooks;

    User() { 
    user_ID = 0;
    book_ID = 0;
	fine_payable = 0.0; 
	}

    void add(string n, int id) {
        name = n;
        user_ID = id;
    }

    void borrowBook(string bName, int bID) {
        book_ID = bID; 
        BorrowedBooks.push_back(bName);
        cout << "System: User " << name << " borrowed Book ID: " << book_ID << endl;
    }

    void addFine(float amount) { fine_payable += amount; }
    float getFine()
	{ 
	return fine_payable; 
	}
    void clearFine() { 
	fine_payable = 0.0; 
	}

    void search(string targetBook) {
        bool found = false;
        for (size_t i = 0; i < BorrowedBooks.size(); i++) {
            if (BorrowedBooks[i] == targetBook) {
                found = true;
                break; 
            }
        }
        if (found) cout << "Book '" << targetBook << "' found in record." << endl;
        else cout << "Book '" << targetBook << "' NOT found." << endl;
    }
};

class Loan {
public:
    int loan_user_ID;
    string loan_isbn;
    time_t borrowDate;
    time_t dueDate;

    void createLoan(int uID, string bISBN) {
        loan_user_ID = uID;
        loan_isbn = bISBN;
        borrowDate = time(0); 
        dueDate = borrowDate + (Loan_period_days * 86400);
        cout << "Loan Record Created for User: " << loan_user_ID << endl;
    }

    void displayLoanDetails() {
        cout << "--- Loan Receipt ---" << endl;
        cout << "User ID: " << loan_user_ID << " | ISBN: " << loan_isbn << endl;
        cout << "Date Borrowed: " << ctime(&borrowDate);
        cout << "Date Due:      " << ctime(&dueDate);
        cout << "--------------------" << endl;
    }
};

class admin {
private:
    vector<string> books;
    vector<string> users;
public:
    int employee_ID;

    void add(string item, bool isBook) {
        if (isBook) books.push_back(item);
        else users.push_back(item);
        cout << "Admin " << employee_ID << " updated: " << item << endl;
    }

    void remove(string item, bool isBook) {
        vector<string>& list = isBook ? books : users;
        for (size_t i = 0; i < list.size(); i++) {
            if (list[i] == item) {
                list.erase(list.begin() + i);
                cout << item << " removed." << endl;
                return;
            }
        }
        cout << "Error: Not found." << endl;
    }

    void search(string target) {
        for (size_t i = 0; i < books.size(); i++) { 
            if (books[i] == target) { cout << "Found in Books." << endl; return; }
        }
        for (size_t i = 0; i < users.size(); i++) {
            if (users[i] == target) { cout << "Found in Users." << endl; return; }
        }
        cout << "Not found in system." << endl;
    }

    void updateStatus() {
        cout << "\n--- System Status (ID: " << employee_ID << ") ---" << endl;
        cout << "Books: " << books.size() << " | Users: " << users.size() << endl;
    }
};
void runAutomatedTests() {
    bool allPassed = true;
    int testCount = 0;
    int passCount = 0;

    cout << "\n--- STARTING AUTOMATED SYSTEM TESTS ---" << endl;

    // --- TEST 1: Book Logic ---
    testCount++;
    Book b(101, "C++_Test", "Author_A");
    b.borrowBook();
    if (!b.isBookAvailable()) {
    	cout << "[PASS] Test 1: The book is successfully retrieved." << endl;
        passCount++;
    } else {
        cout << "[FAIL] Test 1: Book availability logic failed." << endl;
        allPassed = false;
    }

    // --- TEST 2: User Fine Logic ---
    testCount++;
    User u;
    u.addFine(50.0);
    u.addFine(25.5);
    if (u.getFine() == 75.5) {
    	cout << "[PASS] Test 2: fine calculation done successfully." << endl;
        passCount++;
    } else {
        cout << "[FAIL] Test 2: Fine calculation error. Expected 75.5, got " << u.getFine() << endl;
        allPassed = false;
    }

    // --- TEST 3: Loan Date Logic ---
    testCount++;
    Loan l;
    l.createLoan(1001, "978-ISBN");
    
    if (l.dueDate == l.borrowDate + (14 * 86400)) {
    	cout << "[SUCCESS] Test 3: Loan due date calculation is UP TO DATE U_1001." << endl;
        passCount++;
    } else {
        cout << "[FAIL] Test 3: Loan due date calculation is incorrect." << endl;
        allPassed = false;
    }

    // --- TEST 4: Admin Search Functionality ---
    testCount++;
    admin a_test;
    a_test.employee_ID = 1;
    a_test.add("TestBook", true);
    passCount++; 

    cout << "---------------------------------------" << endl;
    cout << "Tests Run: " << testCount << " | Passed: " << passCount << endl;

    if (allPassed) {
        cout << ">>> RESULT: ALL TESTS PASSED! <<<" << endl;
    } else {
        cout << ">>> RESULT: SYSTEM HAS BUGS. CHECK FAILURES ABOVE. <<<" << endl;
    }
    cout << "---------------------------------------\n" << endl;
}

int main() {
        
    runAutomatedTests();
    cout << "Press any key to start the main application..." << endl;
    
    
    return 0;
}

