// Lab 11.2.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// Перелік спеціальностей
enum Speciality { COMPUTER_SCIENCE, INFORMATICS, MATH_ECON, PHYS_INF, LABOR_TRAINING };
string specStrings[] = { "Comp. Science", "Informatics", "Math & Econ", "Phys & Inf", "Labor Training" };

// Об'єднання для профільних оцінок (Рівень В)
union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

// Структура студента
struct Student {
    char surname[51];
    int course;
    Speciality speciality;
    int physicsGrade;
    int mathGrade;
    ThirdGrade thirdGrade;
};

// --- Прототипи функцій ---
void createFile(const string& filename);
void displayFile(const string& filename);
void printAverages(const string& filename);
double calculatePhysicsPercentage(const string& filename);
void printLine();

int main() {
    string filename;
    cout << "Enter binary filename (e.g., data.dat): ";
    cin >> filename;

    int choice;
    do {
        cout << "\n========== MENU ==========\n";
        cout << "1. Add students to file\n";
        cout << "2. Display table (Level B)\n";
        cout << "3. Task 1: Surname and Average\n";
        cout << "4. Task 2: % of Physics (4 or 5)\n";
        cout << "0. Exit\n";
        cout << "Selection: ";
        cin >> choice;

        switch (choice) {
        case 1: createFile(filename); break;
        case 2: displayFile(filename); break;
        case 3: printAverages(filename); break;
        case 4:
            cout << "\nPercentage of students with 4 or 5 in Physics: "
                << fixed << setprecision(2) << calculatePhysicsPercentage(filename) << "%" << endl;
            break;
        }
    } while (choice != 0);

    return 0;
}

void createFile(const string& filename) {
    ofstream f(filename, ios::binary | ios::app);
    if (!f) return;

    int count;
    cout << "Number of students: "; cin >> count;

    for (int i = 0; i < count; i++) {
        Student s;
        cout << "\nStudent #" << i + 1 << ":\n";
        cout << " Surname: "; cin >> s.surname;
        cout << " Course: "; cin >> s.course;
        cout << " Speciality (0-CS, 1-Inf, 2-MathEcon, 3-PhysInf, 4-Labor): ";
        int spec; cin >> spec; s.speciality = (Speciality)spec;
        cout << " Physics: "; cin >> s.physicsGrade;
        cout << " Math: "; cin >> s.mathGrade;

        if (s.speciality == COMPUTER_SCIENCE) {
            cout << " Programming: "; cin >> s.thirdGrade.programming;
        }
        else if (s.speciality == INFORMATICS) {
            cout << " Num. Methods: "; cin >> s.thirdGrade.numericalMethods;
        }
        else {
            cout << " Pedagogy: "; cin >> s.thirdGrade.pedagogy;
        }
        f.write((char*)&s, sizeof(Student));
    }
    f.close();
}

void printLine() {
    cout << "+" << string(3, '-') << "+" << string(15, '-') << "+" << string(8, '-')
        << "+" << string(16, '-') << "+" << string(6, '-') << "+" << string(6, '-')
        << "+" << string(6, '-') << "+" << string(6, '-') << "+" << string(7, '-') << "+" << endl;
}

void displayFile(const string& filename) {
    ifstream f(filename, ios::binary);
    if (!f) return;

    printLine();
    cout << "| # | Surname       | Course | Speciality     | Phys | Math | Prog | NumM | Pedag |" << endl;
    printLine();

    Student s;
    int i = 1;
    while (f.read((char*)&s, sizeof(Student))) {
        cout << "| " << setw(1) << left << i++ << " | "
            << setw(13) << left << s.surname << " | "
            << setw(6) << right << s.course << " | "
            << setw(14) << left << specStrings[s.speciality] << " | "
            << setw(4) << right << s.physicsGrade << " | "
            << setw(4) << right << s.mathGrade << " | ";

        // Вивід специфічної оцінки залежно від спеціальності
        if (s.speciality == COMPUTER_SCIENCE)
            cout << setw(4) << right << s.thirdGrade.programming << " |      |       |";
        else if (s.speciality == INFORMATICS)
            cout << "     | " << setw(4) << right << s.thirdGrade.numericalMethods << " |       |";
        else
            cout << "     |      | " << setw(5) << right << s.thirdGrade.pedagogy << " |";
        cout << endl;
    }
    printLine();
    f.close();
}

void printAverages(const string& filename) {
    ifstream f(filename, ios::binary);
    if (!f) return;

    Student s;
    cout << "\n" << string(30, '-') << "\n";
    cout << left << setw(15) << "Surname" << " | " << "Average" << endl;
    cout << string(30, '-') << endl;

    while (f.read((char*)&s, sizeof(Student))) {
        double third;
        if (s.speciality == COMPUTER_SCIENCE) third = s.thirdGrade.programming;
        else if (s.speciality == INFORMATICS) third = s.thirdGrade.numericalMethods;
        else third = s.thirdGrade.pedagogy;

        double avg = (s.physicsGrade + s.mathGrade + third) / 3.0;
        cout << left << setw(15) << s.surname << " | " << fixed << setprecision(2) << avg << endl;
    }
    cout << string(30, '-') << endl;
    f.close();
}

double calculatePhysicsPercentage(const string& filename) {
    ifstream f(filename, ios::binary);
    if (!f) return 0.0;

    Student s;
    int total = 0, countGood = 0;
    while (f.read((char*)&s, sizeof(Student))) {
        total++;
        if (s.physicsGrade == 4 || s.physicsGrade == 5) {
            countGood++;
        }
    }
    f.close();
    return (total == 0) ? 0.0 : (double)countGood / total * 100.0;
}