#include <iostream>
#include <fstream>
#include <iomanip>   
#include <cstring>   
using namespace std;
struct Employee {
    int id;
    char name[50];
    char position[30];
    float salary;
    char department[30];
};
Employee employees[100];
int employeeCount = 0;
void loadFromFile() {
    ifstream fin("employees.txt");
    if (fin.is_open()) {
        while (fin >> employees[employeeCount].id
                   >> employees[employeeCount].name
                   >> employees[employeeCount].position
                   >> employees[employeeCount].salary
                   >> employees[employeeCount].department) {
            employeeCount++;
        }
        fin.close();
    }
}
void saveToFile() {
    ofstream fout("employees.txt");
    for (int i = 0; i < employeeCount; i++) {
        fout << employees[i].id << " "
             << employees[i].name << " "
             << employees[i].position << " "
             << employees[i].salary << " "
             << employees[i].department << endl;
    }
    fout.close();
}
void addEmployee() {
    cout << "\n--- Add New Employee ---\n";
    cout << "Enter Employee ID: ";
    cin >> employees[employeeCount].id;
    cout << "Enter Name (one word, no spaces): ";
    cin >> employees[employeeCount].name;
    cout << "Enter Position (one word): ";
    cin >> employees[employeeCount].position;
    cout << "Enter Salary: ";
    cin >> employees[employeeCount].salary;
    cout << "Enter Department (one word): ";
    cin >> employees[employeeCount].department;
    
    employeeCount++;
    cout << "Employee added successfully!\n";
}
void viewEmployees() {
    if (employeeCount == 0) {
        cout << "No employees found.\n";
        return;
    }
    cout << "\n--- Employee List ---\n";
    cout << setw(5) << "ID" 
         << setw(15) << "Name" 
         << setw(15) << "Position" 
         << setw(10) << "Salary" 
         << setw(15) << "Department" << endl;
    cout << "-------------------------------------------------------\n";
    for (int i = 0; i < employeeCount; i++) {
        cout << setw(5) << employees[i].id
             << setw(15) << employees[i].name
             << setw(15) << employees[i].position
             << setw(10) << employees[i].salary
             << setw(15) << employees[i].department << endl;
    }
}
void searchEmployee() {
    int id;
    cout << "\nEnter Employee ID to search: ";
    cin >> id;
    bool found = false;
    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) {
            cout << "\nEmployee Found:\n";
            cout << "ID: " << employees[i].id << endl;
            cout << "Name: " << employees[i].name << endl;
            cout << "Position: " << employees[i].position << endl;
            cout << "Salary: " << employees[i].salary << endl;
            cout << "Department: " << employees[i].department << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Employee not found.\n";
    }
}
void updateEmployee() {
    int id;
    cout << "\nEnter Employee ID to update: ";
    cin >> id;
    bool found = false;
    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) {
            cout << "Enter New Name (one word): ";
            cin >> employees[i].name;
            cout << "Enter New Position (one word): ";
            cin >> employees[i].position;
            cout << "Enter New Salary: ";
            cin >> employees[i].salary;
            cout << "Enter New Department (one word): ";
            cin >> employees[i].department;
            cout << "Employee updated successfully!\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Employee not found.\n";
    }
}
void deleteEmployee() {
    int id;
    cout << "\nEnter Employee ID to delete: ";
    cin >> id;
    bool found = false;
    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) {
            for (int j = i; j < employeeCount - 1; j++) {
                employees[j] = employees[j + 1];
            }
            employeeCount--;
            cout << "Employee deleted successfully!\n";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Employee not found.\n";
    }
}
void countEmployees() {
    cout << "\nTotal Employees: " << employeeCount << endl;
}
void listByDepartment() {
    char dep[30];
    cout << "\nEnter Department to list employees: ";
    cin >> dep;
    bool found = false;
    cout << "\nEmployees in Department: " << dep << endl;
    for (int i = 0; i < employeeCount; i++) {
        if (strcmp(employees[i].department, dep) == 0) {
            cout << "ID: " << employees[i].id
                 << ", Name: " << employees[i].name
                 << ", Position: " << employees[i].position
                 << ", Salary: " << employees[i].salary << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "No employees found in this department.\n";
    }
}
void sortEmployeesBySalary() {
    for (int i = 0; i < employeeCount - 1; i++) {
        for (int j = i + 1; j < employeeCount; j++) {
            if (employees[i].salary > employees[j].salary) {
                Employee temp = employees[i];
                employees[i] = employees[j];
                employees[j] = temp;
            }
        }
    }
    cout << "Employees sorted by salary successfully!\n";
}
void menu() {
    int choice;
    do {
        cout << "\n========= Employee Management System =========\n";
        cout << "1. Add Employee\n";
        cout << "2. View All Employees\n";
        cout << "3. Search Employee\n";
        cout << "4. Update Employee\n";
        cout << "5. Delete Employee\n";
        cout << "6. Count Employees\n";
        cout << "7. List Employees by Department\n";
        cout << "8. Sort Employees by Salary\n";
        cout << "9. Save and Exit\n";
        cout << "===============================================\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: countEmployees(); break;
            case 7: listByDepartment(); break;
            case 8: sortEmployeesBySalary(); break;
            case 9: saveToFile(); cout << "Data saved. Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 9);
}
int main() {
    loadFromFile();
    menu();
    return 0;
}
