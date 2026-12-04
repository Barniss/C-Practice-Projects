#include <iostream>
#include <string>
#include <vector>

using namespace std;

// The book class stores information about each book in the library
class book {
private:
    // Book information that cannot be accessed directly outside the class
    string isbn;
    string title;
    string author;
    int copyright_date;
    bool checked_out;
       
public:
	
	// Enum defines the different categories of books
    enum genre {
        fiction,
        nonfiction,
        periodical,
        biography,
        children
    };
    // Stores the genre selected for this particular book
    genre book_genre;
    // Constructor initializes the book attributes with given values
    // Default values are used when no values are provided
    book(string i = "unknown", string t = "unknown",
         string a = "unknown", int c = 0,
         bool b = false, genre g = fiction) {

        isbn = i;
        title = t;
        author = a;
        copyright_date = c;
        checked_out = b;
        book_genre = g;
    }

    // Getter functions return the values of private attributes
    string get_isbn() {
        return isbn;
    }

    string get_title() {
        return title;
    }

    string get_author() {
        return author;
    }

    int get_copyright_date() {
        return copyright_date;
    }

    bool get_checked_out() {
        return checked_out;
    }

    // Returns the genre of the book
    genre get_genre() {
        return book_genre;
    }

    // Changes the book status to checked out
    void check_out() {
        checked_out = true;
    }

    // Changes the book status to available
    void check_in() {
        checked_out = false;
    }

    // Compares two books using their ISBN numbers
    // Returns true if both books have the same ISBN
    bool operator==(const book& b) {
        return isbn == b.isbn;
    }

    // Returns true if the two books have different ISBN numbers
    bool operator!=(const book& b) {
        return isbn != b.isbn;
    }
    // Friend function allows cout to access private book attributes
    // It overloads the << operator to display book information
    friend ostream& operator<<(ostream& os, const book& b) {

        os << "ISBN: " << b.isbn << endl;
        os << "Title: " << b.title << endl;
        os << "Author: " << b.author << endl;
        os << "Copyright Date: " << b.copyright_date << endl;

        // Displays the book status in understandable words
        os << "Checked Out: " << (b.checked_out ? "Yes" : "No") << endl;

        // Checks the genre and displays its name
        os << "Genre: ";

        switch (b.book_genre) {

            case fiction:
                os << "Fiction" << endl;
                break;

            case nonfiction:
                os << "Nonfiction" << endl;
                break;

            case periodical:
                os << "Periodical" << endl;
                break;

            case biography:
                os << "Biography" << endl;
                break;

            case children:
                os << "Children" << endl;
                break;
        }

        // Returns the output stream so more output can be displayed
        return os;
    }
};

// The patron class stores information about people who use the library
class patron {
private:
    // Personal information of the library user
    string user_name;
    string card_number;

    // Stores the amount of unpaid fees belonging to the patron
    int owned_fees;

public:

    // Constructor initializes patron information
    // Default values are used when no arguments are provided
    patron(string u = "unknown", string c = "unknown", int f = 0) {

        user_name = u;
        card_number = c;
        owned_fees = f;
    }

    // Returns the patron's username
    string getuser_name() {
        return user_name;
    }

    // Returns the patron's library card number
    string getcard_number() {
        return card_number;
    }

    // Returns the amount of unpaid fees
    int getowned_fees() {
        return owned_fees;
    }

    // Checks whether the patron has unpaid fees
    // Returns true if fees are greater than zero
    bool owns_fees() {

        if (owned_fees > 0) {
            return true;
        }
        else {
            return false;
        }
    }

    // Updates the amount of unpaid fees
    void setowned_fees(int f) {
        owned_fees = f;
    }
    friend ostream& operator<<(ostream& os, const patron& p) {
    os << "Name: " << p.user_name << endl;
    os << "Card Number: " << p.card_number << endl;
    os << "Unpaid Fees: " << p.owned_fees << endl;
    os << "Has Unpaid Fees: " << (p.owned_fees > 0 ? "Yes" : "No") << endl;
    return os;
}
};

class transaction {
    public:
    // Supporting types required by the transaction class.
struct Date {
    int day;
    int month;
    int year;
};

enum class Activity {
    CHECK_OUT,
    CHECK_IN
};

private:
    
// The transaction class records activities performed in the library

// Stores a copy of the book involved in the transaction
    book book_item;

    // Stores a copy of the patron involved in the transaction
    patron patron_item;

    // Stores the type of activity (CHECK_OUT or CHECK_IN)
    Activity activity;

    // Stores the date when the transaction happened
    Date transaction_date;

public:

    // Constructor receives the book, patron, activity and date
    transaction(book b, patron p, Activity a, Date d) {

        // Assigns the received information to class attributes
        book_item = b;
        patron_item = p;
        activity = a;
        transaction_date = d;

        // If the activity is borrowing, mark the book as checked out
        if (activity == Activity::CHECK_OUT) {
            book_item.check_out();
        }

        // If the activity is returning, mark the book as available
        else if (activity == Activity::CHECK_IN) {
            book_item.check_in();
        }
    }

    // Getter function returns the book involved in the transaction
    book get_book() {
        return book_item;
    }

    // Getter function returns the patron involved in the transaction
    patron get_patron() {
        return patron_item;
    }

    // Returns the type of activity performed
    Activity get_activity() {
        return activity;
    }

    // Returns the date of the transaction
    Date get_date() {
        return transaction_date;
    }

    // Displays all information about a particular transaction
    void display_transaction() {

        cout << "\n===== TRANSACTION DETAILS =====" << endl;

        // Displays the title of the book involved
        cout << "Book Title: " << book_item.get_title() << endl;

        // Displays the name of the patron
        cout << "Patron Name: " << patron_item.getuser_name() << endl;

        // Displays the activity performed
        cout << "Activity: ";

        if (activity == Activity::CHECK_OUT) {
            cout << "Check Out" << endl;
        }
        else {
            cout << "Check In" << endl;
        }

        // Displays the transaction date
        cout << "Date: "
             << transaction_date.day << "/"
             << transaction_date.month << "/"
             << transaction_date.year << endl;
    }
};

// The library class manages books, patrons and transactions
class library {

private:

    // Vector stores all books available in the library
    vector<book> books;

    // Vector stores all registered library users
    vector<patron> patrons;

    // Vector stores all borrowing and returning records
    vector<transaction> transactions;

public:
	struct Date {
    int day;
    int month;
    int year;
};

    // Adds a new book to the books vector
    void add_book(book b) {

        // push_back inserts the new book at the end of the vector
        books.push_back(b);

        cout << "Book added successfully!" << endl;
    }

    // Adds a new patron to the patrons vector
    void add_patron(patron p) {

        // Inserts the new patron at the end of the vector
        patrons.push_back(p);

        cout << "Patron added successfully!" << endl;
    }

    // Searches for a book using its ISBN number
    // Returns the address of the book if it is found
    // Returns nullptr if the book does not exist
    book* find_book(string isbn) {

        // Goes through all books stored in the vector
        for (int i = 0; i < books.size(); i++) {

            // Compares the ISBN of each book with the given ISBN
            if (books[i].get_isbn() == isbn) {

                // Returns the address of the matching book
                return &books[i];
            }
        }

        // Indicates that no matching book was found
        return nullptr;
    }

    // Searches for a patron using their library card number
    patron* find_patron(string card) {

        // Goes through all registered patrons
        for (int i = 0; i < patrons.size(); i++) {

            // Checks whether the card number matches
            if (patrons[i].getcard_number() == card) {

                // Returns the address of the matching patron
                return &patrons[i];
            }
        }

        // Indicates that the patron was not found
        return nullptr;
    }

    // Handles the process of borrowing a book
    void check_out_book(string isbn, string card, transaction::Date d) {

        // Searches for the requested book and patron
        book* b = find_book(isbn);
        patron* p = find_patron(card);

        // Checks whether the book or patron was not found
        if (b == nullptr || p == nullptr) {
            cout << "Book or patron not found!" << endl;
            return;
        }

        // Prevents a book from being borrowed when already borrowed
        if (b->get_checked_out()) {
            cout << "Book is already checked out!" << endl;
            return;
        }

        // Changes the original book status to checked out
        b->check_out();

        // Creates a transaction record for this borrowing activity
        transaction t(*b, *p, transaction::Activity::CHECK_OUT, d);

        // Saves the transaction in the transactions vector
        transactions.push_back(t);

        cout << "Book checked out successfully!" << endl;
    }

    // Handles the process of returning a borrowed book
    void check_in_book(string isbn, string card, transaction::Date d) {

        // Searches for the book and patron
        book* b = find_book(isbn);
        patron* p = find_patron(card);

        // Checks whether the book or patron does not exist
        if (b == nullptr || p == nullptr) {
            cout << "Book or patron not found!" << endl;
            return;
        }

        // A book cannot be returned if it is already available
        if (!b->get_checked_out()) {
            cout << "Book is not checked out!" << endl;
            return;
        }

        // Changes the original book status to available
        b->check_in();

        // Creates a transaction record for returning the book
        transaction t(*b, *p, transaction::Activity::CHECK_IN, d);

        // Saves the transaction in the transactions vector
        transactions.push_back(t);

        cout << "Book checked in successfully!" << endl;
    }

    // Displays information about all books in the library
    void display_books() {

        // Goes through every book in the books vector
        for (int i = 0; i < books.size(); i++) {

            // Uses the overloaded << operator to display book information
            cout << books[i] << endl;
        }
    }
    void display_patrons() {

        // Goes through every patron in the patrons vector
        for (int i = 0; i < patrons.size(); i++) {

            // Uses the overloaded << operator to display patron information
            cout << patrons[i] << endl;
        }
    }

    // Displays all borrowing and returning records
    void display_transactions() {

        // Goes through every transaction stored in the vector
        for (int i = 0; i < transactions.size(); i++) {

            // Calls the display function of each transaction
            transactions[i].display_transaction();
        }
    }

    // Displays all transactions belonging to a specific patron (by card number)
    void display_patron_transactions(string card) {
 
        // First verify the patron exists
        patron* p = find_patron(card);
        if (p == nullptr) {
            cout << "Patron not found!\n";
            return;
        }
    

     cout << "\n===== TRANSACTIONS FOR " << p->getuser_name()
         << " (Card: " << card << ") =====" << endl;

     bool found = false;

     // Go through every transaction and match the patron's card number
     for (int i = 0; i < transactions.size(); i++) {

        if (transactions[i].get_patron().getcard_number() == card) {
            transactions[i].display_transaction();
            found = true;
        }
     }

     if (!found) {
        cout << "No transactions found for this patron.\n";
      }
    }

    // Displays how much a specific patron owes the library
 void display_patron_fees(string card) {

    patron* p = find_patron(card);

    if (p == nullptr) {
        cout << "Patron not found!\n";
        return;
    }

    cout << "\n===== FEES FOR " << p->getuser_name()
         << " (Card: " << card << ") =====" << endl;
    cout << "Amount owed: " << p->getowned_fees() << endl;
    cout << "Status: " << (p->owns_fees() ? "OWES FEES" : "No unpaid fees") << endl;
 }

 // Displays the total amount owed to the library by all patrons
 void display_total_fees() {

    int total = 0;
    int debtors = 0;

    for (int i = 0; i < patrons.size(); i++) {
        total += patrons[i].getowned_fees();
        if (patrons[i].owns_fees()) {
            debtors++;
        }
    }

    cout << "\n===== TOTAL FEES OWED TO LIBRARY =====" << endl;
    cout << "Total patrons: " << patrons.size() << endl;
    cout << "Patrons owing fees: " << debtors << endl;
    cout << "Total amount owed: " << total << endl;
 }
};

int main() {

    library my_library;
    int choice;
    transaction::Date d;

    while (true) {

        cout << "\n";
        cout << "============================================\n";
        cout << "          LIBRARY MANAGEMENT SYSTEM         \n";
        cout << "============================================\n";
        cout << "  1. Add a new book\n";
        cout << "  2. Register a new patron\n";
        cout << "  3. Search for a book (ISBN)\n";
        cout << "  4. Search for a patron (card number)\n";
        cout << "  5. Check out a book\n";
        cout << "  6. Check in / return a book\n";
        cout << "  7. Display all books\n";
        cout << "  8. Display all patrons\n";
        cout << "  9. Display transaction history\n";
        cout << " 10. Display book information\n";
        cout << " 11. Display transactions for a specific patron\n";
        cout << " 12. Display fees for a specific patron\n";
        cout << " 13. Display total fees owed to the library\n";
        cout << "  0. Exit\n";
        cout << "============================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1: {
                string isbn, title, author;
                int year,genre_choice;

                cout << "\nEnter ISBN: ";
                cin >> ws;
                getline(cin, isbn);

                cout << "Enter book title: ";
                getline(cin, title);

                cout << "Enter author: ";
                getline(cin, author);

                cout << "Enter copyright year: ";
                cin >> year;

               cout << "Select genre:\n";
               cout<< "  1. Fiction\n";
               cout<< "  2. Nonfiction\n";
               cout<< "  3. Periodical\n";
               cout<< "  4. Biography\n";
               cout<< "  5. Children\n";
               cout<< "Enter choice (1-5): ";
               cin >> genre_choice;
             book::genre selected_genre;
                if (genre_choice == 1) {
                    selected_genre = book::fiction;
                } else if (genre_choice == 2) {
                    selected_genre = book::nonfiction;
                } else if (genre_choice == 3) {
                    selected_genre = book::periodical;
                } else if (genre_choice == 4) {
                    selected_genre = book::biography;
                } else if (genre_choice == 5) {
                    selected_genre = book::children;
                } else {
                    selected_genre = book::fiction;
                }

                book new_book(isbn, title, author, year, false, selected_genre);
                my_library.add_book(new_book);
                   break;
            }

            case 2: {
                string name, card_number;
                int fees;

                cout << "\nEnter patron name: ";
                cin >> ws;
                getline(cin, name);

                cout << "Enter library card number: ";
                getline(cin, card_number);

                cout << "Enter unpaid fees (enter 0 if none): ";
                cin >> fees;

                patron new_patron(name, card_number, fees);
                my_library.add_patron(new_patron);
                break;
            }

            case 3: {
                string isbn;

                cout << "\nEnter ISBN of the book: ";
                cin >> ws;
                getline(cin, isbn);

                book* found_book = my_library.find_book(isbn);

                if (found_book != nullptr) {
                    cout << "\nBook found:\n";
                    cout << *found_book << endl;
                }
                else {
                    cout << "Book not found!\n";
                }
                break;
            }

            case 4: {
                string card_number;

                cout << "\nEnter patron card number: ";
                cin >> ws;
                getline(cin, card_number);

                patron* found_patron = my_library.find_patron(card_number);

                if (found_patron != nullptr) {
                    cout << "\nPatron found:\n";
                    cout << "Name: " << found_patron->getuser_name() << endl;
                    cout << "Card number: " << found_patron->getcard_number() << endl;
                    cout << "Unpaid fees: " << found_patron->getowned_fees() << endl;
                    cout << "Has unpaid fees: "
                         << (found_patron->owns_fees() ? "Yes" : "No") << endl;
                }
                else {
                    cout << "Patron not found!\n";
                }
                break;
            }

            case 5: {
                string isbn, card_number;
                transaction::Date d;

                cout << "\nEnter book ISBN: ";
                cin >> ws;
                getline(cin, isbn);

                cout << "Enter patron card number: ";
                getline(cin, card_number);

                cout << "Enter date (day month year): ";
                cin >> d.day >> d.month >> d.year;

                my_library.check_out_book(isbn, card_number, d);
                break;
            }

            case 6: {
                string isbn, card_number;
                transaction::Date d;

                cout << "\nEnter book ISBN: ";
                cin >> ws;
                getline(cin, isbn);

                cout << "Enter patron card number: ";
                getline(cin, card_number);

                cout << "Enter date (day month year): ";
                cin >> d.day >> d.month >> d.year;

                my_library.check_in_book(isbn, card_number, d);
                break;
            }

            case 7:
                my_library.display_books();
                break;

            case 8:
                my_library.display_patrons();
                break;

            case 9:
                my_library.display_transactions();
                break;
            
            case 10: {
                string isbn;

                cout << "\nEnter ISBN of the book to display information: ";
                cin >> ws;
                getline(cin, isbn);

                book* found_book = my_library.find_book(isbn);

                if (found_book != nullptr) {
                    cout << "\nBook information:\n";
                    cout << *found_book << endl;
                }
                else {
                    cout << "Book not found!\n";
                }
                break;
            }

            case 11: {
                string card_number;

                cout << "\nEnter patron card number: ";
                cin >> ws;
                getline(cin, card_number);

                my_library.display_patron_transactions(card_number);
                break;
            }
            case 12: {
                string card_number;

                cout << "\nEnter patron card number: ";
                cin >> ws;
                getline(cin, card_number);

                my_library.display_patron_fees(card_number);
                break;
           }
            case 13:
                my_library.display_total_fees();
                break;
            case 0:
                cout << "\nThank you for using the Library Management System!\n";
                return 0;

            default:
                cout << "Invalid choice. Please select a number from the menu.\n";
                break;
        }

        
    }

    return 0;
}




