/********************************************************************************
#
#    Module        :    premium.list.cpp
#    Version       :    1.00
#    Version date  :    2026/07/08
#    Version time  :    12:57:25
#
#    Description   :    This is just a simple cpp X-Windows / MOTIF screen program
#                            that displays a list screen/window to show insurance 
#                            data in a table format.
#                       NOTE : this version has not yet been compiled
#
#*****************************************************************************  */
#include <Xm/Xm.h>
#include <Xm/List.h>
#include <Xm/PushB.h>
#include <Xm/RowColumn.h>
#include <iostream>
#include <fstream>
#include <vector>

// Reusing our structure
struct Employee {
    int id;
    char firstName[32];
    char middleName[32];
    char lastName[32];
    int age;
    bool isSmoker;
    double premium;
};

Widget listWidget;
std::vector<Employee> loadedEmployees;

// Function to reload the list from the file
void loadData(Widget w) {
    XmListDeleteAllItems(listWidget);
    loadedEmployees.clear();
    
    std::ifstream inFile("premium.dat", std::ios::binary);
    Employee emp;
    while (inFile.read(reinterpret_cast<char*>(&emp), sizeof(Employee))) {
        loadedEmployees.push_back(emp);
        
        // Create a display string
        std::string display = std::to_string(emp.id) + ": " + emp.lastName + ", " + emp.firstName;
        XmString xmStr = XmStringCreateLocalized(const_cast<char*>(display.c_str()));
        XmListAddItem(listWidget, xmStr, 0);
        XmStringFree(xmStr);
    }
}

void deleteCallback(Widget w, XtPointer client_data, XtPointer call_data) {
    int* selectedPositions;
    int count;
    if (XmListGetSelectedPos(listWidget, &selectedPositions, &count)) {
        // Implementation note: You would need to rewrite the entire file
        // excluding the record at selectedPositions[0] - 1
        std::cout << "Deleting record at index: " << selectedPositions[0] << std::endl;
        XtFree((char*)selectedPositions);
    }
}

int main(int argc, char *argv[]) {
    XtAppContext app;
    Widget toplevel, panel, delButton;

    toplevel = XtAppInitialize(&app, "RecordManager", NULL, 0, &argc, argv, NULL, NULL, 0);
    panel = XtVaCreateManagedWidget("panel", xmRowColumnWidgetClass, toplevel, NULL);

    // Create the List Widget
    listWidget = XmCreateScrolledList(panel, "empList", NULL, 0);
    XtManageChild(listWidget);

    delButton = XtVaCreateManagedWidget("Delete Selected", xmPushButtonWidgetClass, panel, NULL);
    XtAddCallback(delButton, XmNactivateCallback, deleteCallback, NULL);

    loadData(listWidget);

    XtRealizeWidget(toplevel);
    XtAppMainLoop(app);
    return 0;
}
