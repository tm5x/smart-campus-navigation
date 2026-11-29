#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

#include "../include/Facility.h"
#include "../include/HashTable.h"
#include "../include/DepartmentTree.h"
#include "../include/CampusGraph.h"
#include "../include/FacilityDatabase.h"


using namespace std;

// will need a helper function here to deal with stray /r - trent
// Update: each loader trims whitespace and \r itself, so Windows line endings are handled there

int main(int argc, char* argv[]) {
    string dataDirectory = "data";

    // an optional first argument chooses a different data folder, e.g. a campus test file
    if (argc > 1) {
        dataDirectory = argv[1];
    }

    //member A - facilites
    FacilityDatabase facilities;
    
    //member C - department tree
    DepartmentTree departments;

    //member B - campus graph here
    CampusGraph campus;

    campus.LoadBuildings(dataDirectory + "/buildings.txt");
    campus.LoadConnections(dataDirectory + "/connections.txt");
    facilities.load(dataDirectory + "/facilities.txt", campus);
    departments.loadFromFile(dataDirectory + "/departments.txt");


    //member C loads departments.txt

    string input;
    int choice;

    //menu running till user exists
    while (true) {

        cout << "\n====================================\n";
        cout << "        SMART CAMPUS SYSTEM\n";
        cout << "====================================\n";

        cout << "1. View all facilities\n";
        cout << "2. Search facility by ID\n";
        cout << "3. View campus graph\n";
        cout << "4. Display graph counts and degrees\n";
        cout << "5. Find reachable buildings\n";
        cout << "6. Add department\n";
        cout << "7. Search department\n";
        cout << "8. Display department hierarchy\n";
        cout << "9. Preorder traversal\n";
        cout << "10. Find shortest path between buildings\n";
        cout << "11. Search facility by name\n";
        cout << "12. Search facility by category\n";
        cout << "13. Postorder traversal\n";
        cout << "14. Level-order traversal\n";
        cout << "15. Department statistics\n";
        cout << "16. Facility category report\n";
        cout << "17. Graph connectivity report\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";

        if (!getline(cin, input)) {
            break;
        }

        stringstream ss(input);
        char extra;

        //check for invalid menu input
        if (!(ss >> choice) || (ss >> extra)) {
            cout << "Invalid input. Enter a number from 0 to 17.\n";
            continue;
        }
        //menu choices
        switch (choice) {

            case 1: {
                //member A - view all facilities
                facilities.displayAll();
                break;
            }

            case 2: {
                //member A - search facility by ID
                string id;
                
                cout << "Enter facility ID: ";
                getline(cin, id);

                facilities.searchById(id);
                break;
            }

            case 3:
                //member B - view campus graph
                campus.DisplayGraph();
                break;

            case 4:
                //member B - graph counts and degrees
                campus.DisplayStats();
                break;

            case 5: {
                //member B - BFS reachability
                string buildingName;
                
                cout << "Starting from: ";
                getline(cin, buildingName);
                
                campus.bfs(buildingName);
                break;
            }

            case 6: {
                //member C - add a department
                string name;
                string parentName = "";

                cout << "Enter department name: ";
                getline(cin, name);

                if (name.find_first_not_of(" \t\r\n") == string::npos) {
                    cout << "Error: Department name cannot be empty.\n";
                    break;
                }

                //only ask for parent if tree is not empty
                if (!departments.isEmpty()) {
                    cout << "Enter parent department: ";
                    getline(cin, parentName);

                    if (parentName.find_first_not_of(" \t\r\n")
                        == string::npos) {
                        cout << "Error: Parent name cannot be empty.\n";
                        break;
                    }
                }

                if (departments.addDepartment(name, parentName)) {
                    cout << "Department added successfully.\n";
                }

                break;
            }

            case 7: {
                if (departments.isEmpty()) {
                    cout << "No departments loaded\n";
                    break;
                }
                //member C - search for a department
                string name;

                cout << "Enter department name: ";
                getline(cin, name);

                if (name.find_first_not_of(" \t\r") == string::npos) {
                    cout << "Error: Department name cannot be empty.\n";
                    break;
                }

                departments.searchDepartment(name);
                break;
            }

            case 8:
                //member C - display department hierarchy
                cout << "\nDepartment Hierarchy:\n";
                departments.displayHierarchy();
                break;

            case 9:
                //member C - preorder traversal
                cout << "\nPreorder Traversal:\n";
                departments.preorder();
                break;

            case 10: {
                //member B - shortest path (BFS with parents)
                string startName;
                string destName;

                cout << "Starting building: ";
                getline(cin, startName);
                cout << "Destination building: ";
                getline(cin, destName);

                campus.shortestPath(startName, destName);
                break;
            }

            case 11: {
                //member A - search facility by name
                string name;

                cout << "Enter facility name: ";
                getline(cin, name);

                facilities.searchByName(name);
                break;
            }

            case 12: {
                //member A search facility by category
                string category;

                cout << "Enter facility category: ";
                getline(cin, category);

                //check if user entered nothing
                if (category.find_first_not_of(" \t\r\n") == string::npos) {
                    cout << "Error: Category cannot be empty.\n";
                    break;
                }

                //search for facilities in that category
                facilities.searchByCategory(category);

                break;
            }

            case 13: {
                //member C postorder traversal
                cout << "\nPostorder Traversal:\n";
                departments.postorder();
                break;
            }

            case 14: {
                //member C level-order traversal
                cout << "\nLevel-Order Traversal:\n";
                departments.levelOrder();
                break;
            }

            case 15: {
                //member C Department statistics
                cout << "\nDepartment Statistics:\n";
                departments.displayStatistics();
                break;
            }

            case 16: {
                //member A - facility category report
                cout << "\nFacility Category Report:\n";
                facilities.categoryReport();
                break;
            }

            case 17: {
                //member B graph connectivity report
                cout << "\nGraph Connectivity Report:\n";

                campus.DisplayConnectivityReport();

                break;
            }
            case 0:
                cout << "Exit program. Goodbye!\n";
                return 0;

            default: {
                cout << "Invalid choice. Choose 0 through 17.\n";
                break;
            }
        }
    }

    return 0;
}
