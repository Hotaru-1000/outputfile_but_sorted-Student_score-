#include<iostream>
#include<stdio.h>
#include<string>
#include<fstream>
#include<iomanip>
using namespace std;
#define outfile "Student.txt"
struct student{
    string id , name;
    float exam , assign , total;
    char grade;
};

float caltotal(float exam , float assign){
    return exam + assign;
}

char calgrade(float total){
    if(total >= 80){
        return 'A'; 
        
    }else if(total >= 70){
        return 'B';
    }else if (total >= 60){
        return 'C';
    }else if (total >= 50){
        return 'D';
    }else
        return 'F';
}

void input(student info[] , int n){
    int i;
    for (i = 0 ; i < n ; i++){
        cout<<"enter the info of student number "<< i + 1<< endl; //+1 here becuz array start with 0
        cout<<"ID: ";
        cin >> info[i].id;
        cout<<"Name: ";
        cin >> info[i].name;
        cout<<"Exam score(out of 80): ";
        cin >> info[i].exam;
        cout<<"Assignment score(out of 20): ";
        cin >> info[i].assign;
        info[i].total = caltotal(info[i].exam , info[i].assign);
        info[i].grade = calgrade(info[i].total);
    }
}

void sort(student info[] , int n){
    int j;
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            if (info[j].total < info[j+1].total) {   //conditions when bubblesort happens
                student temp = info[j];
                info[j] = info[j + 1];
                info[j + 1] = temp;       //bubblesort  
            }
        }
    }
}

void savefile(student info[] , int n){
    ofstream ods1;
    ods1.open(outfile);
    
    int i;
    if(ods1.fail()){
        cerr<< "Can't open " << outfile <<endl;
    }
    ods1<<"ID" 
    << setw(15) << "Name" 
    << setw(15) << "Exam" 
    << setw(20) << "Assignment"  
    << setw(10) << "Total" 
    << setw(10) << "Grade" << endl;
    ods1 << string(80,'-') << endl;

    for(i = 0 ; i < n ; i++){
        ods1<<info[i].id 
        << setw(15) << info[i].name 
        << setw(15) << fixed << setprecision(2) << info[i].exam
        << setw(20) << fixed << setprecision(2) << info[i].assign
        << setw(10) << fixed << setprecision(2) << info[i].total
        << setw(10) << info[i].grade << endl;
    }
    ods1.close();
}
int main() {
    int n;
    cout << "Enter number of student: ";
    cin >> n;

    student info[n]; //dont forget bro create array of struct plzzzzzzz ToT

    input(info , n); //this is how u send data from struct bruh you idiot.

    sort(info , n);

    savefile(info , n);
}