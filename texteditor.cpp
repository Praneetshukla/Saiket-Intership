#include <iostream>
#include <fstream>
#include <string>
using namespace std;

string text = "";

void newFile(){
    text = "";
    cout << "New File Created!\n";
}

void openFile(){
    ifstream inFile("text.txt");
    if(!inFile){
        cout << "File does not exist!\n";
        return;
    }
    text = "";
    string line;
    while(std::getline(inFile, line)){
        text += line + "\n";
    }
    inFile.close();
    cout << "File Opened Successfully!\n";
}

void editFile(){
    cout << "Enter text (Press # on new line to stop):\n";
    string line;
    while(true){
        std::getline(cin, line);
        if(line == "#")
            break;
        text += line + "\n";
    }
}

void saveFile(){
    ofstream outFile("text.txt");
    outFile << text;
    outFile.close();
    cout << "File Saved Successfully!\n";
}

int main(){
    int choice;
    while(true){
        cout << "\n----TEXT EDITOR----\n";
        cout << "1. New File\n2. Open File\n3. Edit File\n4. Save File\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch(choice){
            case 1: newFile(); break;
            case 2: openFile(); break;
            case 3: editFile(); break;
            case 4: saveFile(); break;
            case 5: return 0;
            default: cout << "Invalid Choice!\n";
        }
    }
}
