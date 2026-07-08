/*****************************************************************************
#
#    Module        :    premium.add.cppc
#    Version       :    1.00
#    Version date  :    2026/07/08
#    Version time  :    12:57:25
#
#    Description   :    This is just a simple X-Windows / MOTIF screen program
#                            that displays a screen/window to imput insurance 
#                            data.
#                       NOTE : this version has not yet been compiled
#
#******************************************************************************  */

# @(#)  uyemut.com.csh  1.00  2026/07/08  12:57:25

#include <Xm/Xm.h>
#include <Xm/PushB.h>
#include <Xm/TextF.h>
#include <Xm/RowColumn.h>
#include <iostream>
#include <fstream>
#include <ctime>
#include <cstring>

// Global Widgets
Widget idField, firstField, middleField, lastField, ageField, smokerField;

// Logger Function
void logMessage(const std::string& action, const std::string& message) {
    std::ofstream logFile("activity.log", std::ios::app);
    time_t now = time(0);
    char* dt = ctime(&now);
    dt[strlen(dt) - 1] = '\0'; // Remove newline
    logFile << "[" << dt << "] [" << action << "] " << message << std::endl;
    logFile.close();
}

void calculateCallback(Widget w, XtPointer client_data, XtPointer call_data) {
    Employee emp;
    
    // Extract strings
    char* idStr = XmTextFieldGetString(idField);
    char* fName = XmTextFieldGetString(firstField);
    char* mName = XmTextFieldGetString(middleField);
    char* lName = XmTextFieldGetString(lastField);
    char* ageStr = XmTextFieldGetString(ageField);
    char* smokerStr = XmTextFieldGetString(smokerField);

    // Populate Struct
    emp.id = std::stoi(idStr);
    strncpy(emp.firstName, fName, 31);
    strncpy(emp.middleName, mName, 31);
    strncpy(emp.lastName, lName, 31);
    emp.age = std::stoi(ageStr);
    emp.isSmoker = (std::string(smokerStr) == "y");
    emp.premium = 500.0 + (emp.age > 50 ? 100 : 0) + (emp.isSmoker ? 200 : 0);

    // Save to binary file
    std::ofstream outFile("premium.dat", std::ios::binary | std::ios::app);
    if (outFile.is_open()) {
        outFile.write(reinterpret_cast<char*>(&emp), sizeof(Employee));
        outFile.close();
        logMessage("WRITE", "Saved record for ID: " + std::to_string(emp.id));
    } else {
        logMessage("ERROR", "Failed to open premium.dat");
    }

    // Cleanup
    XtFree(idStr); XtFree(fName); XtFree(mName); XtFree(lName); XtFree(ageStr); XtFree(smokerStr);
}

int main(int argc, char *argv[]) {
    XtAppContext app;
    Widget toplevel, panel, button;
    toplevel = XtAppInitialize(&app, "PremiumCalc", NULL, 0, &argc, argv, NULL, NULL, 0);
    panel = XtVaCreateManagedWidget("panel", xmRowColumnWidgetClass, toplevel, NULL);

    idField = XtVaCreateManagedWidget("ID:", xmTextFieldWidgetClass, panel, NULL);
    firstField = XtVaCreateManagedWidget("First Name:", xmTextFieldWidgetClass, panel, NULL);
    middleField = XtVaCreateManagedWidget("Middle Name:", xmTextFieldWidgetClass, panel, NULL);
    lastField = XtVaCreateManagedWidget("Last Name:", xmTextFieldWidgetClass, panel, NULL);
    ageField = XtVaCreateManagedWidget("Age:", xmTextFieldWidgetClass, panel, NULL);
    smokerField = XtVaCreateManagedWidget("Smoker (y/n):", xmTextFieldWidgetClass, panel, NULL);

    button = XtVaCreateManagedWidget("Calculate & Save", xmPushButtonWidgetClass, panel, NULL);
    XtAddCallback(button, XmNactivateCallback, calculateCallback, NULL);

    XtRealizeWidget(toplevel);
    XtAppMainLoop(app);
    return 0;