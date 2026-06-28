#include <iostream>
using namespace std;
struct Contact{
    string name;
    string phone;
    string email;
};
Contact addressBook[100];
int totalContacts = 0;
void addContact(){
    cout << "Enter Name: ";
    cin >> addressBook[totalContacts].name;
    cout << "Enter Phone Number: ";
    cin >> addressBook[totalContacts].phone;
    cout << "Enter Email: ";
    cin >> addressBook[totalContacts].email; 
    totalContacts++;
    cout << "Contact Added Successfully!\n";
}
void viewContacts(){
    if(totalContacts==0){
        cout << "Address Book is Empty!\n";
        return;
    }
    cout << "\nName\tPhone\t\tEmail\n";
    for(int i=0;i<totalContacts;i++){
        cout << addressBook[i].name << "\t"
             << addressBook[i].phone << "\t"
             << addressBook[i].email << endl;
    }
}
void searchContact(){
    string name;
    cout << "Enter Name to Search: ";
    cin >> name;
    bool found = false;
    for(int i=0;i<totalContacts;i++){
        if(addressBook[i].name == name){
            cout << "\nContact Found!\n";
            cout << "Name: " << addressBook[i].name << endl;
            cout << "Phone: " << addressBook[i].phone << endl;
            cout << "Email: " << addressBook[i].email << endl;
            found = true;
            break;
        }
    }
    if(!found){
        cout << "Contact Not Found!\n";
    }
}
int main(){
    int choice;
    while(true){
        cout << "\n---Address Book---\n";
        cout << "1. Add Contact\n";
        cout << "2. View All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice){
            case 1: addContact(); break;
            case 2: viewContacts(); break;
            case 3: searchContact(); break;
            case 4: return 0;
            default: cout << "Invalid Choice!\n";
        }
    }
}
