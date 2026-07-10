#include <iostream>
#include <fstream>
#include <vector>
#include <string>
class Member{
public:
std::string memberName;
std::string memberID;
};
class Book{
    public:
std::string bookAuthor;
std::string bookTitle;
std::string bookID;
bool Availability;
};
class Transaction{
private:
std::string memberID;
std::string bookID;
bool Availability;
public:
Transaction(const std::string &mID, const std::string &bID, const bool &Avail){
memberID = mID;
bookID = bID;
Availability = Avail;
}
std::string getMemberID(){
    return memberID;
}
std::string getBookID(){
    return bookID;
}
bool getAvailability(){
    return Availability;
}
};
class Library{
    private:
std::vector<Member> Member1;
std::vector<Book> Book1;
std::vector<Transaction> Transaction1;
public:
void createMember(){
    std::string memberName, memberID;
    std::cout << "Enter Member Name: ";
    std::cin.clear();
    std::cin.ignore();
    std::getline(std::cin, memberName);
    std::cout << "Enter Member ID: ";
    std::cin >> memberID;
    Member MemberFunc;
    MemberFunc.memberName = memberName;
    MemberFunc.memberID = memberID;
    Member1.push_back(MemberFunc);
    saveMember(MemberFunc.memberID);
    std::cout << "Member has been created.";
}
void createBook(){
    
    std::string bookAuthor, bookTitle, bookID;
    std::cout << "Enter Book Author: ";
    std::getline(std::cin, bookAuthor);
    std::cout << "Enter book Title: ";
    std::getline(std::cin, bookTitle);
    std::cout << "Enter book ID: ";
    std::cin >> bookID;
    Book BookFunc;
    BookFunc.bookAuthor = bookAuthor;
    BookFunc.bookTitle = bookTitle;
    BookFunc.bookID = bookID;
    BookFunc.Availability = true;
    Book1.push_back(BookFunc);
    saveBook(BookFunc.bookID);
    std::cout << "Book has been created.";
}
void viewMembers(){
    int memNum;
    std::cout << "1. Total Members\n 2. Specific Member";
    std::cin >> memNum;
    if(std::cin.fail()){
        std::cin.clear();
        std::cin.ignore();
    }else{
    if(memNum == 1){
    for(int i = 0; i < Member1.size(); i++){
        std::cout << "Member name: " << Member1[i].memberName << '\n';
        std::cout << "Member ID: " << Member1[i].memberID << '\n';
    }
    std::cout << "Total Members: " << Member1.size();
}else if(memNum == 2){
    int bookCounter;
    std::string memID;
    std::cout << "Enter member ID: ";
    std::cin >> memID;
for(int i = 0; i < Member1.size(); i++){
    if(Member1[i].memberID == memID){
        std::cout << "Member name: " << Member1[i].memberName;
        std::cout << "Member ID: " << Member1[i].memberID;
        std::cout << "                                        BOOKS BORROWED                                     " << "\n";
        std::cout << "=========================================================================================" << '\n';
        for(int j = 0; j < Transaction1.size(); j++){
            if(Transaction1[j].getMemberID() == memID && !Transaction1[j].getAvailability()){
                for(int k = 0; k < Book1.size(); k++){
                    if(Book1[k].bookID == Transaction1[j].getBookID()){
                        std::cout << "    Book " << bookCounter;
                        std::cout << "The book author is: " << Book1[k].bookAuthor << '\n';
                        std::cout << "The book name is: " << Book1[k].bookTitle << '\n';
                        std::cout << "The book ID is: " << Transaction1[k].getBookID() << '\n';
                        bookCounter++;
                    }

                }   
            }
        }
    }
}
            std::cout << "Total Number of books borrowed: " << bookCounter;
}
}
}
void viewBooks(){
    for(int i = 0; i < Book1.size(); i++){
        std::cout << "Book Author: " << Book1[i].bookAuthor;
        std::cout << "Book Title: " << Book1[i].bookTitle;
        std::cout << "Book ID: " << Book1[i].bookID;
        std::cout << "Book Status: ";
        if(Book1[i].Availability){
            std::cout << "Available";
        }else if(Book1[i].Availability == false){
            std::cout << "Unavailable";
        }
    }
}
void editMember(){
    std::string memberID;
    std::cout << "Enter member ID: ";
    std::cin >> memberID;
    for(int i = 0; i < Member1.size(); i++){
        if(Member1[i].memberID == memberID){
            std::string newName;
            std::string newID;
            std::cout << "Enter new member name: ";
            std::getline(std::cin, newName);
            Member1[i].memberID = newName;
            std::cout << "Enter new member ID: ";
            std::cin >> newID;
            Member1[i].memberID = newID;
            std::cout << "Member " << memberID << " has been edited successfully.";
        }
    }
}
void deleteMember(){
    std::string memID;
    std::cout << "Enter the member ID of who you want to delete: ";
    std::cin >> memID;
    if(std::cin.fail()){
        std::cin.clear();
        std::cin.ignore();
    }else{
        for(int i = 0; i < Member1.size(); i++){
            if(Member1[i].memberID == memID){
                std::string delMem;
                std::cout << "Member Name: " << Member1[i].memberName << '\n';
                std::cout << "Member ID: " << Member1[i].memberID << '\n';
                std::cout << "WARNING: This action cannot be undone. Are you sure you want to delete this member? (Y/N): ";
                std::cin >> delMem;
                if(delMem == "Y"){
                    Member1.erase(Member1.begin() + i);
                }else if(delMem == "N"){
                    break;
                }
            }
        }
    }
}
void deleteBook(){
    std::string memID;
    std::cout << "Enter the member ID of who you want to delete: ";
    std::cin >> memID;
    if(std::cin.fail()){
        std::cin.clear();
        std::cin.ignore();
    }else{
        for(int i = 0; i < Member1.size(); i++){
            if(Member1[i].memberID == memID){
                std::string delMem;
                std::cout << "Member Name: " << Member1[i].memberName << '\n';
                std::cout << "Member ID: " << Member1[i].memberID << '\n';
                std::cout << "WARNING: This action cannot be undone. Are you sure you want to delete this member? (Y/N): ";
                std::cin >> delMem;
                if(delMem == "Y"){
                    Member1.erase(Member1.begin() + i);
                }else if(delMem == "N"){
                    break;
                }
            }
        }
    }
}
void saveMember(std::string &saveMemID){
std::ofstream memFile("Member.txt", std::ios::app);
if(memFile.is_open()){
    for(int i = 0; i < Member1.size(); i++){
        if(Member1[i].memberID == saveMemID){
            memFile << Member1[i].memberName << '\n';
            memFile << Member1[i].memberID << '\n';
        }
    }

}
}
void saveBook(std::string &saveBookID){
    std::ofstream bookFile("Book.txt", std::ios::app);
    if(bookFile.is_open()){
        for(int i = 0; i < Book1.size(); i++){
            if(Book1[i].bookID == saveBookID){
                bookFile << Book1[i].bookAuthor << '\n';
                bookFile << Book1[i].bookTitle << '\n';
                bookFile << Book1[i].bookID << '\n';
                bookFile << Book1[i].Availability << '\n';
            }
        }
    }
}
};
class Menu{
    public:
    Menu(){
std::cout << "1. Create Member\n2. Create Book\n3. View Members\n4. View Books\n5. Edit Members\n6. Edit Books\n7. Delete Members\n8. Delete Books";
std::ofstream memFile("Member.txt", std::ios::app);
std::ofstream bookFile("Book.txt", std::ios::out);
    }

};
int main(){

}