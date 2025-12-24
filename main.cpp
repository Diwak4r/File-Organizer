#include "organizer.h"

void showMenu() {
    cout << "\n===============================================" << endl;
    cout << "         FILE ORGANIZER" << endl;
    cout << "===============================================" << endl;
    cout << "1. Create Test Files" << endl;
    cout << "2. Show Categories" << endl;
    cout << "3. Organize Files" << endl;
    cout << "4. Show Statistics" << endl;
    cout << "5. Undo" << endl;
    cout << "6. Exit" << endl;
    cout << "===============================================" << endl;
    cout << "Choice: ";
}

int main() {
    string src = "test_files";
    string dst = "organized_files";
    
    cout << "Welcome to File Organizer!" << endl;
    cout << "This program helps you organize your files." << endl;
    
    FileOrganizer organizer(src, dst);
    
    int choice;
    bool running = true;
    
    while (running) {
        showMenu();
        cin >> choice;
        
        // Input validation - handle non-numeric input FIRST
        if (cin.fail()) {
            cin.clear();              // clear error state
            cin.ignore(1000, '\n');   // discard invalid input
            cout << "\nPlease enter a valid number!" << endl;
            cout << "Press Enter...";
            cin.get();
            system("cls");
            continue;
        }
        
        if (choice <= 0 || choice >= 7) {
            cout << "\nInvalid choice!" << endl;
            cout << "Press Enter...";
            cin.ignore();
            cin.get();
            system("cls");
            continue;
        }
        
        switch (choice) {
            case 1: {
                organizer.createTestFiles();
                cout << "\nPress Enter...";
                cin.ignore();
                cin.get();
                break;
            }
            
            case 2: {
                organizer.showCategories();
                cout << "\nPress Enter...";
                cin.ignore();
                cin.get();
                break;
            }
            
            case 3: {
                cout << "\nEnter source folder path: ";
                cin.ignore();
                getline(cin, src);
                cout << "Enter destination folder path: ";
                getline(cin, dst);
                organizer = FileOrganizer(src, dst);
                
                organizer.organizeFiles();
                cout << "\nPress Enter...";
                cin.get();
                break;
            }
            
            case 4: {
                organizer.displayStatistics();
                cout << "\nPress Enter...";
                cin.ignore();
                cin.get();
                break;
            }
            
            case 5: {
                char ans;
                cout << "\nThis will restore files to original location." << endl;
                cout << "Sure? (y/n): ";
                cin >> ans;
                
                if (ans == 'y' || ans == 'Y') {
                    organizer.undoLastOperation();
                }
                cout << "\nPress Enter...";
                cin.ignore();
                cin.get();
                break;
            }
            
            case 6: {
                cout << "\nThanks for using File Organizer!" << endl;
                running = false;
                break;
            }
            
            default: {
                cout << "\nInvalid choice!" << endl;
                cout << "Press Enter...";
                cin.ignore();
                cin.get();
            }
        }
        
        // clear screen
        if (running) {
            system("cls");
        }
    }
    
    return 0;
}