#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;
struct Book
{
    int id;
    string title, author;
    bool isIssued;
    Book(int bookId, string bookTitle, string bookAuthor) 
	{
    id = bookId;           // Initialize the 'id' member with 'bookId'
    title = bookTitle;     // Initialize the 'title' member with 'bookTitle'
    author = bookAuthor;   // Initialize the 'author' member with 'bookAuthor'
    isIssued = false;      // Set 'isIssued' to 'false' by default
	}
    void displayBookDetails() const
	{
        cout << id << "\t\t\t\t" << title << "\t\t\t\t" << author << "\t\t\t\t" << (isIssued ? "Issued" : "Available") << endl;
    }
    void saveToFile(ofstream& outFile) const 
	{
        outFile << id << "\n" << title << "\n" << author << "\n" << isIssued << endl;
    }
    static Book loadFromFile(ifstream& inFile) 
	{
        int id;
        string title, author;
        bool isIssued;
        inFile >> id;
        inFile.ignore();  // To ignore the newline character after the integer
        getline(inFile, title);
        getline(inFile, author);
        inFile >> isIssued;
        inFile.ignore();  // Ignore the newline after the boolean value
        return Book(id, title, author);
    }
};
class Library
{
	private:
    	vector<Book> books;   //This declares a vector (a dynamic array) that can hold objects of type Book.
    	int findBookIndexById(int id) 
		{
        	for (size_t i = 0; i < books.size(); i++) 
			{
            	if (books[i].id == id) 
				{
                	return i;
            	}
        	}
        	return -1;
    	}
	public:
    	void addBook(int id, string title, string author)
		{
        	books.push_back(Book(id, title, author));
    	}
   		void searchBookById(int id)
		{
	        int index = findBookIndexById(id);
	        if (index != -1) 
			{
	            cout << "-----------------------------------------------------------------------------------------------------------" << endl;
	            cout << "ID\t\t\t\tTitle\t\t\t\tAuthor\t\t\t\tStatus\t\t\t\t" << endl;
	            cout << "-----------------------------------------------------------------------------------------------------------" << endl;
	            books[index].displayBookDetails();
	        } 
			else 
			{
	            cout << "Book not found." << endl;
	        }
    	}
    	void searchBookByTitle(string title) 
		{
	        for (size_t i = 0; i < books.size(); i++) 
			{
	            const Book& book = books[i];
	            if (book.title == title) 
				{
	                cout << "-------------------------------------------------------------------------------------------------------" << endl;
	                cout << "ID\t\t\t\tTitle\t\t\t\tAuthor\t\t\t\tStatus\t\t\t\t" << endl;
	                cout << "-------------------------------------------------------------------------------------------------------" << endl;
	                book.displayBookDetails();
	                return;
	            }
	        }
        	cout << "Book not found." << endl;
    	}
    	void issueBook(int id, string student) 
		{
        	int index = findBookIndexById(id);
        	if (index != -1 && !books[index].isIssued) 
			{
	            books[index].isIssued = true;
	            cout << "Book issued to " << student << "." << endl;
	        } 
			else 
			{
           		cout << "Book is either not found or already issued." << endl;
       		}
    	}
    	void returnBook(int id) 
		{
	        int index = findBookIndexById(id);
	        if (index != -1 && books[index].isIssued) 
			{
	            books[index].isIssued = false;
	            cout << "Book returned." << endl;
	        } 
			else 
			{
	            cout << "Book is either not found or wasn't issued." << endl;
	        }
    	}
    	void listAllBooks() 
		{
	        cout << "---------------------------------------------------------------------------------------------------------------" << endl;
	        cout << "ID\t\t\t\tTitle\t\t\t\tAuthor\t\t\t\tStatus\t\t\t\t" << endl;
	        cout << "---------------------------------------------------------------------------------------------------------------" << endl;
	        for (size_t i = 0; i < books.size(); i++) 
			{
	            books[i].displayBookDetails();
	        }
    	}
    	void deleteBook(int id) 
		{
	        int index = findBookIndexById(id);
	        if (index != -1) 
			{
	            books.erase(books.begin() + index);
	            cout << "Book deleted." << endl;
	        } 
			else 
			{
	            cout << "Book not found." << endl;
	        }
	    }
    	void saveBooksToFile(const string& filename) 
		{
	        ofstream outFile(filename);
	        if (outFile.is_open()) 
			{
	            for (const auto& book : books) 
				{
	                book.saveToFile(outFile);
	            }
	            cout << "Books data saved to " << filename << endl;
	        } 
			else 
			{
	            cout << "Error opening file for writing." << endl;
	        }
	    }
    	void loadBooksFromFile(const string& filename) 
		{
	        ifstream inFile(filename);
	        if (inFile.is_open()) 
			{
	            books.clear();
	            while (!inFile.eof()) 
				{
	                Book book = Book::loadFromFile(inFile);
	                if (inFile) 
					{
	                    books.push_back(book);
	                }
	            }
	            cout << "Books data loaded from " << filename << endl;
	        } 
			else 
			{
	            cout << "Error opening file for reading." << endl;
	        }
	    }
};
int main() 
{
    Library lib;
    int choice, id;
    string title, author, student;
    lib.loadBooksFromFile("library_data.txt");
    do {
        cout << "\nLibrary Management System\n";
        cout << "1. Add Book\n";
        cout << "2. Search Book by ID\n";
        cout << "3. Search Book by Title\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. List All Books\n";
        cout << "7. Delete Book\n";
        cout << "8. Save Books to File\n";
        cout << "9. Exit\n\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) 
		{
            case 1:
                cout << "Enter book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter book title: ";
                getline(cin, title);
                cout << "Enter book author: ";
                getline(cin, author);
                lib.addBook(id, title, author);
                break;
            case 2:
                cout << "Enter book ID: ";
                cin >> id;
                lib.searchBookById(id);
                break;
            case 3:
                cin.ignore();
                cout << "Enter book title: ";
                getline(cin, title);
                lib.searchBookByTitle(title);
                break;
            case 4:
                cout << "Enter book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter student name: ";
                getline(cin, student);
                lib.issueBook(id, student);
                break;
            case 5:
                cout << "Enter book ID: ";
                cin >> id;
                lib.returnBook(id);
                break;
            case 6:
                lib.listAllBooks();
                break;
            case 7:
                cout << "Enter book ID: ";
                cin >> id;
                lib.deleteBook(id);
                break;
            case 8:
                lib.saveBooksToFile("library_data.txt");
                break;
            case 9:
                cout << "Exiting system." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } 
	while (choice != 9);
    return 0;
}
