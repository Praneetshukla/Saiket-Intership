#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Task{
    string description;
    bool completed;
    string priority;
    string dueDate;
};

Task tasks[100];
int taskCount = 0;

void loadTasks(){
    ifstream file("tasks.txt");
    if(!file) return;

    while(getline(file, tasks[taskCount].description, '|')){
        string status;
        getline(file, status, '|');
        tasks[taskCount].completed = (status == "1");

        getline(file, tasks[taskCount].priority, '|');
        getline(file, tasks[taskCount].dueDate);

        taskCount++;
    }
    file.close();
}

void saveTasks(){
    ofstream file("tasks.txt");

    for(int i=0;i<taskCount;i++){
        file<<tasks[i].description<<"|"
            <<tasks[i].completed<<"|"
            <<tasks[i].priority<<"|"
            <<tasks[i].dueDate<<"\n";
    }

    file.close();
}

void addTask(){
    cin.ignore();
    cout<<"Enter Task Description: ";
    getline(cin,tasks[taskCount].description);

    cout<<"Enter Priority (High/Medium/Low): ";
    getline(cin,tasks[taskCount].priority);

    cout<<"Enter Due Date (DD-MM-YYYY): ";
    getline(cin,tasks[taskCount].dueDate);

    tasks[taskCount].completed = false;
    taskCount++;

    cout<<"Task Added Successfully!\n";
}

void viewTasks(){
    if(taskCount==0){
        cout<<"No Tasks Available!\n";
        return;
    }

    cout<<"\n----- TO DO LIST -----\n";
    for(int i=0;i<taskCount;i++){
        cout<<i+1<<". "<<tasks[i].description
            <<" | Priority: "<<tasks[i].priority
            <<" | Due: "<<tasks[i].dueDate;

        if(tasks[i].completed)
            cout<<" [Done]\n";
        else
            cout<<" [Pending]\n";
    }
}

void markComplete(){
    int num;
    cout<<"Enter Task Number to Mark Complete: ";
    cin>>num;

    if(num>0 && num<=taskCount){
        tasks[num-1].completed = true;
        cout<<"Task Marked as Completed!\n";
    }
    else{
        cout<<"Invalid Task Number!\n";
    }
}

void removeTask(){
    int num;
    cout<<"Enter Task Number to Remove: ";
    cin>>num;

    if(num>0 && num<=taskCount){
        for(int i=num-1;i<taskCount-1;i++){
            tasks[i] = tasks[i+1];
        }
        taskCount--;
        cout<<"Task Removed Successfully!\n";
    }
    else{
        cout<<"Invalid Task Number!\n";
    }
}

void searchTask(){
    cin.ignore();
    string keyword;
    cout<<"Enter keyword to search: ";
    getline(cin,keyword);

    for(int i=0;i<taskCount;i++){
        if(tasks[i].description.find(keyword)!=string::npos){
            cout<<i+1<<". "<<tasks[i].description<<"\n";
        }
    }
}

int main(){

    loadTasks();

    int choice;

    cout<<"=============================\n";
    cout<<"   TO-DO LIST APPLICATION\n";
    cout<<"=============================\n";

    while(true){
        cout<<"\n1. Add Task";
        cout<<"\n2. View Tasks";
        cout<<"\n3. Mark Task Complete";
        cout<<"\n4. Remove Task";
        cout<<"\n5. Search Task";
        cout<<"\n6. Save Tasks";
        cout<<"\n7. Exit";
        cout<<"\nEnter Your Choice: ";
        cin>>choice;

        switch(choice){
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: markComplete(); break;
            case 4: removeTask(); break;
            case 5: searchTask(); break;
            case 6: saveTasks(); break;
            case 7: saveTasks();
                    cout<<"Tasks Saved! Exiting...\n";
                    return 0;
            default: cout<<"Invalid Choice!\n";
        }
    }
}
