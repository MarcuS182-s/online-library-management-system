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
    Book() {
        bookID = 0;
        title = "";
        author = "";
        isAvailable = true;
        borrowDate = 0;
    }
     Book(int id,  string t,  string a)
    {
        bookID = id;
        title = t;
        author = a;
        isAvailable = true;
        borrowDate = 0;
    }
    string isbn;
    int yop;
      bool isBookAvailable()
    {
        return isAvailable;
    }

    void borrowBook()
    {
        if (isAvailable == true)
        {
            isAvailable = false;
            borrowDate = time(NULL);
        }
    }

    void returnBook()
    {
        isAvailable = true;
        borrowDate = 0;
    }
    int getOverdueDays()
    {
        time_t currentTime;
        double secondsPassed;
        double daysPassed;
	

        if (isAvailable == true)
        {
            return 0;
        }

        currentTime = time(NULL);
        secondsPassed = difftime(currentTime, borrowDate);
        daysPassed = secondsPassed / (24 * 60 * 60);

        if ((int)daysPassed > Loan_period_days)
        {
            return (int)daysPassed - Loan_period_days;
        }
	}

    void display(){
        cout << "--- Enter Book Details ---" << endl;
        cout << "Enter Title: ";
        cin >> title;
        cout << "Enter Author: ";
        cin >> author;
        cout << "Enter ISBN: ";
        cin >> isbn;
        cout << "Enter Year of Publication: ";
        cin >> yop;
    }
};

class User {
public:
    string name;
    int user_ID;
    int book_ID;
    vector<string> BorrowedBooks;
	float fine_payable;
    void add(string n, int id) {
        name = n;
        user_ID = id;
    }
    User() { 
	fine_payable = 0.0; 
	}

    void borrowBook(string bName, int bID) {
        book_ID = bID; 
        BorrowedBooks.push_back(bName);
        cout << "System: User " << name << " borrowed Book ID: " << book_ID << endl;
    }
    //fine that is supposed to be paid by the user//
    void addFine(float amount)
{
    fine_payable += amount;
}

float getFine()
{
    return fine_payable;
}

void clearFine()
{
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

        if (found) {
            cout << "Book '" << targetBook << "' found in " << name << "'s record." << endl;
        } else {
            cout << "Book '" << targetBook << "' NOT found." << endl;
        }
    }
};
class Loan{
	private:
		int book_ID;
		float fine_payable;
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
        	cout << "User ID: " << loan_user_ID << endl;
        	cout << "Book ISBN: " << loan_isbn << endl;
        	cout << "Date Borrowed: " << ctime(&borrowDate);
        	cout << "Date Due:      " << ctime(&dueDate);
        	cout << "--------------------" << endl;
    		}

};
class admin{
	private:
		vector<string>books;
		vector<string>users;
		public:
       	int employee_ID;

    
    void add(string item, bool isBook) {
        if (isBook) {
            books.push_back(item);
            cout << "Admin " << employee_ID << ": Added book '" << item << "' to system." << endl;
        } else {
            users.push_back(item);
            cout << "Admin " << employee_ID << ": Registered user '" << item << "'." << endl;
        }
    }

    void remove(string item, bool isBook) {
        if (isBook) {
            for (size_t i = 0; i < books.size(); i++) {
                if (books[i] == item) {
                    books.erase(books.begin() + i);
                    cout << "Book '" << item << "' removed." << endl;
                    return;
                }
            }
        } else {
            for (size_t i = 0; i < users.size(); i++) {
                if (users[i] == item) {
                    users.erase(users.begin() + i);
                    cout << "User '" << item << "' removed." << endl;
                    return;
                }
            }
        }
        cout << "Error: Item not found." << endl;
    }

    void search(string target) {
        cout << "Searching for: " << target << "..." << endl;
        
        for (size_t i = 0; i < books.size(); i++) {
            if (books[i] == target) {
                cout << "Result: Found in Books list." << endl;
                return;
            }
        }
        
        for ( size_t i = 0; i < users.size(); i++) {
            if (users[i] == target) {
                cout << "Result: Found in Users list." << endl;
                return;
            }
        }
        cout << "Result: Not found in system." << endl;
    }
    
   
    void updateStatus() {
        cout << "\n--- System Status (Admin ID: " << employee_ID << ") ---" << endl;
        cout << "Total Books Managed: " << books.size() << endl;
        cout << "Total Users Registered: " << users.size() << endl;
        cout << "------------------------------------------\n" << endl;
    }
};

int main() {
    Book item;
    item.display();

    User student;
    student.add("Bruce Kalonje", 1001);
    student.borrowBook("C++_Programming", 501); // Note: cin >> title stops at spaces
    student.borrowBook("Data_Structures", 502);

    cout << "\n--- Testing Search Feature ---" << endl;
    student.search("C++_Programming");
    student.search("chemistry_101");
    student.search("Fundamentals");
    student.search("How to program C++");
    student.search("Operating systems");
    student.search("Software architecture and designs");
    student.search("Learn C++ for Dummies");
    student.search("How to write your first code");
	cout << "\nDirect Access Check:" << endl;
    cout << "Current User ID: " << student.user_ID << endl;
    cout << "Last Book Borrowed ID: " << student.book_ID << endl;
    
	Loan transaction; 
    transaction.createLoan(student.user_ID, item.isbn);
   transaction.displayLoanDetails();
    
   	admin worker; 
    worker.employee_ID = 001;   
	worker.add("The C++ Bible", true); 
	worker.add("How to write your first code", true); 
	worker.add("Learn C++ for Dummies", true); 
	worker.add("Software architecture and designs", true); 
	worker.add("Operating systems", true); 
	worker.add("How to program C++", true); 
	worker.add("Fundamentals", true);  
    worker.add("Daniel Saundres", false);  
	worker.add("Tiffany Wambui", false);
	worker.add("Daniel Marjan", false);
	worker.add("Mohammed Hussein", false);
	worker.add("Marcus Amdany", false);
	worker.add("Purity Kibowen", false);
	worker.add("Justin Mukoko", false);  
    worker.add("Data Structures", true);
	
	worker.updateStatus();
    worker.search("The C++ Bible");
    worker.remove("John Smith", false);
    
    worker.updateStatus();

    
    return 0;

}
